#include "controller.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <vector>

namespace {
constexpr float PI = 3.14159265358979f;

inline float wrap_angle(float a) {
    while (a > PI) a -= 2 * PI;
    while (a < -PI) a += 2 * PI;
    return a;
}
inline float rel_angle(float vx, float vy, float h) { return wrap_angle(std::atan2(vy, vx) - h); }
inline void add_unit(float& vx, float& vy, float x, float y, float w) {
    float n = std::sqrt(x * x + y * y);
    if (n > 1e-6f) { vx += w * x / n; vy += w * y / n; }
}

// ---------------------------------------------------------------------------------------------
// Reglas tipo Couzin/boids con pesos genéticos.
class BoidsController : public Controller {
public:
    const char* name() const override { return "boids"; }

    Action decide(const Perception& p, Agent& a, const Params& P, Rng& rng, float*) const override {
        const auto& b = a.g.b;
        float vx = 0, vy = 0;
        bool urgent = false;
        Action act;
        if (p.n_kin > 0) {
            add_unit(vx, vy, p.kin_cx, p.kin_cy, b[G_COH]);
            add_unit(vx, vy, p.kin_hx, p.kin_hy, b[G_ALIGN]);
        }
        vx += b[G_SEP] * p.sep_x;
        vy += b[G_SEP] * p.sep_y;
        if (a.kind == PREY) {
            if (p.n_enemy > 0 && p.enemy_d < b[G_FLEEDIST]) {
                add_unit(vx, vy, -p.enemy_x, -p.enemy_y, b[G_FLEE] * (1.5f - p.enemy_d / b[G_FLEEDIST]));
                urgent = true;
            }
        } else if (p.n_enemy > 0) {
            add_unit(vx, vy, p.enemy_x, p.enemy_y, b[G_CHASE]);
            urgent = b[G_CHASE] > 0.05f;
            act.attack = true;
        }
        // deriva suave hacia adelante para que nadie quede inmóvil sin estímulos
        vx += 0.15f * a.hx;
        vy += 0.15f * a.hy;
        float desired = std::atan2(vy, vx);
        float diff = wrap_angle(desired - a.h);
        act.turn = std::clamp(diff / (float)P.max_turn + (float)rng.normal() * 0.3f, -1.f, 1.f);
        act.throttle = urgent ? 1.f : b[G_CRUISE];
        return act;
    }
};

// ---------------------------------------------------------------------------------------------
// Red recurrente pequeña con pesos evolutivos y conexiones que se encienden/apagan.
class NeuralController : public Controller {
public:
    const char* name() const override { return "neural"; }
    int trace_size() const override { return nn::NI + nn::NH + nn::NO; }

    void init_brain(Genome& g, int kind, Rng& rng, bool seeded = true) const override {
        using namespace nn;
        g.w.assign(NW, 0.f);
        g.on.assign(NW, 0);
        for (int k = 0; k < NW; k++) {
            g.w[k] = (float)(rng.normal() * 0.5);
            g.on[k] = rng.uni() < 0.05 ? 1 : 0;  // pocas conexiones aleatorias de partida
        }
        if (!seeded) return;  // cerebro al azar, como los de Olson et al.
        // Semilla mínima viable sin reglas de manada: huir (presa) o perseguir (depredador).
        auto io = [&](int in, int out, float w) { g.w[W_IO + in * NO + out] = w; g.on[W_IO + in * NO + out] = 1; };
        if (kind == PREY) {
            io(9, 0, -3.f);   // enemy_sin -> girar lejos del depredador
            io(0, 1, -0.5f);  // bias -> crucero lento
            io(8, 1, 3.f);    // enemigo visto -> acelerar
            io(0, 2, -2.f);   // no atacar
        } else {
            io(9, 0, 3.f);    // girar hacia la presa
            io(0, 1, 0.f);
            io(8, 1, 3.f);
            io(0, 2, 2.f);    // atacar
        }
    }

    void reset(Agent& a) const override { a.hstate.assign(nn::NH, 0.f); }

    Action decide(const Perception& p, Agent& a, const Params& P, Rng&, float* trace) const override {
        using namespace nn;
        float in[NI];
        float R = a.g.b[G_VRANGE];
        in[0] = 1;
        const bool retina = P.pred_retina && a.kind == PRED;
        if (retina) {
            // retina tipo Olson: solo sabe en qué sectores hay presas, no cuál está más cerca ni a qué distancia
            for (int k = 0; k < 12; k++) in[1 + k] = (p.retina >> k) & 1u;
            in[13] = in[14] = in[15] = 0;
        } else {
        in[1] = std::min(1.f, p.n_kin / 5.f);
        if (p.n_kin > 0) {
            float ang = rel_angle(p.kin_cx, p.kin_cy, a.h);
            in[2] = std::sin(ang);
            in[3] = std::cos(ang);
            in[4] = std::min(1.f, std::sqrt(p.kin_cx * p.kin_cx + p.kin_cy * p.kin_cy) / R);
            in[5] = std::sin(rel_angle(p.kin_hx, p.kin_hy, a.h));
            in[6] = std::min(1.f, p.near_kin_d / R);
            in[7] = std::sin(rel_angle(p.near_kin_x, p.near_kin_y, a.h));
        } else {
            in[2] = in[3] = in[5] = in[7] = 0;
            in[4] = in[6] = 1;
        }
        if (p.n_enemy > 0) {
            float ang = rel_angle(p.enemy_x, p.enemy_y, a.h);
            in[8] = 1;
            in[9] = std::sin(ang);
            in[10] = std::cos(ang);
            in[11] = std::min(1.f, p.enemy_d / R);
        } else {
            in[8] = in[9] = in[10] = 0;
            in[11] = 1;
        }
        in[12] = in[13] = 0;  // sin uso (conservan el formato de 16 entradas y 264 pesos)
        in[14] = 0.6f;        // entrada constante (segundo sesgo)
        in[15] = std::min(1.f, p.n_enemy / 5.f);
        }

        const auto& w = a.g.w;
        const auto& on = a.g.on;
        if (a.hstate.size() != (size_t)NH) a.hstate.assign(NH, 0.f);
        float hid[NH], out[NO] = {0, 0, 0};
        for (int k = 0; k < NH; k++) {
            float s = 0;
            for (int i = 0; i < NI; i++) { int ix = W_IH + i * NH + k; if (on[ix]) s += in[i] * w[ix]; }
            for (int j = 0; j < NH; j++) { int ix = W_HH + j * NH + k; if (on[ix]) s += a.hstate[j] * w[ix]; }
            hid[k] = std::tanh(s);
        }
        for (int o = 0; o < NO; o++) {
            for (int k = 0; k < NH; k++) { int ix = W_HO + k * NO + o; if (on[ix]) out[o] += hid[k] * w[ix]; }
            for (int i = 0; i < NI; i++) { int ix = W_IO + i * NO + o; if (on[ix]) out[o] += in[i] * w[ix]; }
        }
        std::copy(hid, hid + NH, a.hstate.begin());
        Action act;
        act.turn = std::tanh(out[0]);
        act.throttle = 1.f / (1.f + std::exp(-out[1]));
        act.attack = out[2] > 0;
        if (retina) { act.throttle = 1.f; act.attack = true; }  // Olson: velocidad constante, captura al contacto
        if (trace) {
            std::copy(in, in + NI, trace);
            std::copy(hid, hid + NH, trace + NI);
            trace[NI + NH] = act.turn;
            trace[NI + NH + 1] = act.throttle;
            trace[NI + NH + 2] = out[2];
        }
        return act;
    }
};
// ---------------------------------------------------------------------------------------------
// Réplica fiel de los agentes de Olson et al. 2013: retina binaria de 12 sectores con dos capas
// (congéneres y enemigos), velocidad constante y una sola decisión: cuánto girar. El depredador
// ataca siempre que toca a una presa. Red recurrente con conexiones que se encienden/apagan.
class RetinaController : public Controller {
public:
    RetinaController(bool prey_stop, float prey_accel) : stop(prey_stop), accel(prey_accel), ext(stop || accel > 0) {}
    const char* name() const override { return "retina"; }
    // con prey_stop o prey_accel la traza tiene 2 salidas (girar, moverse/acelerar); el depredador deja la 2.ª en 0
    int trace_size() const override { return rn::NI + rn::NH + rn::NO + (ext ? 1 : 0); }

    void init_brain(Genome& g, int kind, Rng& rng, bool) const override {
        int nw = ext && kind == PREY ? rn::NW_STOP : rn::NW;
        g.w.assign(nw, 0.f);
        g.on.assign(nw, 0);
        for (int k = 0; k < nw; k++) {
            g.w[k] = (float)(rng.normal() * 0.5);
            g.on[k] = rng.uni() < 0.05 ? 1 : 0;  // cerebro al azar, sin reflejos sembrados
        }
    }

    void reset(Agent& a) const override { a.hstate.assign(rn::NH, 0.f); }

    Action decide(const Perception& p, Agent& a, const Params&, Rng&, float* trace) const override {
        using namespace rn;
        float in[NI];
        in[0] = 1;
        for (int k = 0; k < NS; k++) {
            in[1 + k] = (p.retina_kin >> k) & 1u;
            in[1 + NS + k] = (p.retina >> k) & 1u;
        }
        const auto& w = a.g.w;
        const auto& on = a.g.on;
        if (a.hstate.size() != (size_t)NH) a.hstate.assign(NH, 0.f);
        float hid[NH], out = 0;
        for (int k = 0; k < NH; k++) {
            float s = 0;
            for (int i = 0; i < NI; i++) { int ix = W_IH + i * NH + k; if (on[ix]) s += in[i] * w[ix]; }
            for (int j = 0; j < NH; j++) { int ix = W_HH + j * NH + k; if (on[ix]) s += a.hstate[j] * w[ix]; }
            hid[k] = std::tanh(s);
        }
        for (int k = 0; k < NH; k++) { int ix = W_HO + k; if (on[ix]) out += hid[k] * w[ix]; }
        for (int i = 0; i < NI; i++) { int ix = W_IO + i; if (on[ix]) out += in[i] * w[ix]; }
        // 2.ª salida (solo presa con prey_stop o prey_accel): sin conexiones vale 0, así que la presa se mueve
        // (prey_stop) o mantiene la velocidad (prey_accel)
        float go = 0;
        const bool has_stop = ext && a.kind == PREY && w.size() == (size_t)NW_STOP;
        if (has_stop) {
            for (int k = 0; k < NH; k++) { int ix = W_STOP_H + k; if (on[ix]) go += hid[k] * w[ix]; }
            for (int i = 0; i < NI; i++) { int ix = W_STOP_I + i; if (on[ix]) go += in[i] * w[ix]; }
        }
        std::copy(hid, hid + NH, a.hstate.begin());
        Action act;
        act.turn = std::tanh(out);
        act.throttle = 1.f;
        act.attack = a.kind == PRED;
        if (has_stop && accel > 0) {
            // aceleración: la velocidad cambia poco a poco, como mucho accel × máxima por paso; gira a cualquier velocidad
            a.vfrac = std::clamp(a.vfrac + std::tanh(go) * accel, 0.f, 1.f);
            act.throttle = a.vfrac;
        } else if (go < 0) {
            act.turn = 0; act.throttle = 0;  // quieta: ni avanza ni gira (acción "quedarse" de Olson)
        }
        if (trace) {
            std::copy(in, in + NI, trace);
            std::copy(hid, hid + NH, trace + NI);
            trace[NI + NH] = act.turn;
            if (ext) trace[NI + NH + 1] = has_stop ? std::tanh(go) : 0.f;
        }
        return act;
    }

    bool stop;
    float accel;
    bool ext;
};
// ---------------------------------------------------------------------------------------------
// Presa "rays" (paper 2): ray_n sectores sobre el campo visual con la cercanía (1 − d/alcance) del congénere y del
// depredador más próximos de cada sector, con o sin oclusión (la decide la percepción). Red recurrente con dos salidas:
// girar y, con prey_accel > 0, acelerar o frenar; si no, velocidad constante. Sin reflejos sembrados.
class RaysController : public Controller {
public:
    explicit RaysController(const Params& P)
        : N(std::clamp(P.ray_n, 1, Perception::RAYMAX)), NH(std::max(1, P.ray_nh)), DL(P.ray_delta != 0),
          HD(P.ray_heading != 0), SP(P.ray_heading >= 2), HO(1 + (DL ? 4 : 2) * N), NI(HO + (HD ? (SP ? 3 : 2) * N : 0)), NO(P.prey_burst > 0 ? 3 : 2),
          W_IH(0), W_HH(W_IH + NI * NH), W_HO(W_HH + NH * NH), W_IO(W_HO + NH * NO), NW(W_IO + NI * NO),
          accel((float)P.prey_accel) {}
    const char* name() const override { return "rays"; }
    int trace_size() const override { return NI + NH + NO; }

    void init_brain(Genome& g, int, Rng& rng, bool) const override {
        g.w.assign(NW, 0.f);
        g.on.assign(NW, 0);
        for (int k = 0; k < NW; k++) {
            g.w[k] = (float)(rng.normal() * 0.5);
            g.on[k] = rng.uni() < 0.05 ? 1 : 0;
        }
    }
    void reset(Agent& a) const override {
        a.hstate.assign(NH, 0.f);
        if (DL) a.rprev.assign(2 * N, 0.f);
        a.burst_t = a.burst_cd = 0;
    }

    // entradas: [1 | cercanía congéneres (N) | cercanía depredador (N) | con ray_delta: cambio congéneres (N) | cambio depredador (N)
    //           | con ray_heading: cercanía·cos (N) | cercanía·sin (N) del rumbo relativo del congénere]
    Action decide(const Perception& p, Agent& a, const Params& P, Rng& rng, float* trace) const override {
        std::vector<float> in(NI), hid(NH);
        const float R = a.g.b[G_VRANGE], RP = P.ray_pred_range > 0 ? (float)P.ray_pred_range : R;
        in[0] = 1;
        for (int s = 0; s < N; s++) {
            in[1 + s] = p.ray_kin[s] < R ? 1.f - p.ray_kin[s] / R : 0.f;
            in[1 + N + s] = p.ray_pred[s] < RP ? 1.f - p.ray_pred[s] / RP : 0.f;
        }
        // ruido en la detección propia del depredador (antes del canal de cambio: es percepción, no lesión)
        if (P.ray_pred_miss > 0 && rng.uni() < P.ray_pred_miss)
            for (int s = 0; s < N; s++) in[1 + N + s] = 0;
        if (P.ray_pred_false > 0 && rng.uni() < P.ray_pred_false) {
            int s = (int)rng.below(N);
            in[1 + N + s] = std::max(in[1 + N + s], (float)rng.uni());
        }
        if (HD)
            for (int s = 0; s < N; s++) {
                in[HO + s] = in[1 + s] * p.ray_kin_hc[s];
                in[HO + N + s] = in[1 + s] * p.ray_kin_hs[s];
                if (SP) in[HO + 2 * N + s] = in[1 + s] * p.ray_kin_sp[s];
            }
        if (DL) {
            if (a.rprev.size() != (size_t)(2 * N)) a.rprev.assign(2 * N, 0.f);
            for (int k = 0; k < 2 * N; k++) {
                in[1 + 2 * N + k] = in[1 + k] - a.rprev[k];
                a.rprev[k] = in[1 + k];
            }
        }
        // lesiones (al evaluar): después de guardar el paso anterior, para que el canal de cambio no las note al quitarlas
        for (int s = 0; s < N; s++) {
            if (P.ray_lesion & 1) { in[1 + s] = 0; if (DL) in[1 + 2 * N + s] = 0; }
            if (HD && (P.ray_lesion & 17)) { in[HO + s] = in[HO + N + s] = 0; if (SP) in[HO + 2 * N + s] = 0; }  // 16 = solo rumbo y velocidad
            if (P.ray_lesion & 2) { in[1 + N + s] = 0; if (DL) in[1 + 3 * N + s] = 0; }
            if (DL && (P.ray_lesion & 4)) in[1 + 2 * N + s] = 0;
            if (DL && (P.ray_lesion & 8)) in[1 + 3 * N + s] = 0;
        }
        if (P.ray_lesion_near && p.pred_true_d < P.ray_lesion_dist) {
            const bool seen = p.retina != 0;  // algún sector con depredador (tras la oclusión y el alcance)
            if ((P.ray_lesion_near == 1 && !seen) || (P.ray_lesion_near == 2 && seen))
                for (int s = 0; s < N; s++) {
                    in[1 + s] = 0;
                    if (DL) in[1 + 2 * N + s] = 0;
                    if (HD) { in[HO + s] = in[HO + N + s] = 0; if (SP) in[HO + 2 * N + s] = 0; }
                }
        }
        const auto& w = a.g.w;
        const auto& on = a.g.on;
        if (a.hstate.size() != (size_t)NH) a.hstate.assign(NH, 0.f);
        float out[3] = {0, 0, 0};
        for (int k = 0; k < NH; k++) {
            float sum = 0;
            for (int i = 0; i < NI; i++) { int ix = W_IH + i * NH + k; if (on[ix]) sum += in[i] * w[ix]; }
            for (int j = 0; j < NH; j++) { int ix = W_HH + j * NH + k; if (on[ix]) sum += a.hstate[j] * w[ix]; }
            hid[k] = std::tanh(sum);
        }
        for (int o = 0; o < NO; o++) {
            for (int k = 0; k < NH; k++) { int ix = W_HO + k * NO + o; if (on[ix]) out[o] += hid[k] * w[ix]; }
            for (int i = 0; i < NI; i++) { int ix = W_IO + i * NO + o; if (on[ix]) out[o] += in[i] * w[ix]; }
        }
        std::copy(hid.begin(), hid.end(), a.hstate.begin());
        Action act;
        act.turn = std::tanh(out[0]);
        act.throttle = 1.f;
        if (accel > 0) {
            a.vfrac = std::clamp(a.vfrac + std::tanh(out[1]) * accel, 0.f, 1.f);
            act.throttle = a.vfrac;
        }
        if (NO > 2) act.burst = out[2] > 0;
        if (trace) {
            std::copy(in.begin(), in.end(), trace);
            std::copy(hid.begin(), hid.end(), trace + NI);
            trace[NI + NH] = act.turn;
            trace[NI + NH + 1] = std::tanh(out[1]);
            if (NO > 2) trace[NI + NH + 2] = std::tanh(out[2]);
        }
        return act;
    }

    const int N, NH;
    const bool DL, HD, SP;
    const int HO, NI, NO, W_IH, W_HH, W_HO, W_IO, NW;
    const float accel;
};
}  // namespace

std::unique_ptr<Controller> make_controller(const std::string& name, const Params& P) {
    if (name == "boids") return std::make_unique<BoidsController>();
    if (name == "neural") return std::make_unique<NeuralController>();
    if (name == "rays") return std::make_unique<RaysController>(P);
    if (name == "retina") {
        if (P.prey_stop && P.prey_accel > 0) throw std::runtime_error("prey_stop y prey_accel no se combinan");
        return std::make_unique<RetinaController>(P.prey_stop != 0, (float)P.prey_accel);
    }
    throw std::runtime_error("controlador desconocido: " + name);
}
