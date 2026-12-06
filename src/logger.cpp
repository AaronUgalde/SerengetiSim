#include "logger.hpp"

#include <cmath>
#include <set>

#include "world.hpp"

namespace {
FILE* open(const std::string& dir, const char* name) {
    std::string p = dir + "/" + name;
    FILE* f = std::fopen(p.c_str(), "w");
    if (f) std::setvbuf(f, nullptr, _IOFBF, 1 << 16);
    return f;
}
const char* KIND[2] = {"prey", "pred"};
}  // namespace

Logger::Logger(const std::string& dir, const World& w) : dir_(dir) {
    const Params& P = w.P;
    ev_ = open(dir, "events.csv");
    std::fprintf(ev_, "t,event,id,kind,parent,founder,gen,age,cause,x,y,energy,size,kills,children,region,"
                      "mean_kin,enemy_frac,intake_rate\n");
    if (P.log_genomes) {
        ge_ = open(dir, "genomes.csv");
        std::fprintf(ge_, "t,id,kind,parent,founder,gen,immigrant");
        for (int g = 0; g < NG; g++) std::fprintf(ge_, ",%s", GENES[g].name);
        std::fprintf(ge_, "\n");
    }

    ce_ = open(dir, "census.csv");
    std::fprintf(ce_, "t,season,n_prey,n_pred,juv_prey,juv_pred,maxgen_prey,maxgen_pred,founders_prey,founders_pred");
    for (int r = 0; r < NREG; r++) std::fprintf(ce_, ",grass_%s", REGION_NAMES[r]);
    for (int r = 0; r < NREG; r++) std::fprintf(ce_, ",prey_%s", REGION_NAMES[r]);
    for (int r = 0; r < NREG; r++) std::fprintf(ce_, ",pred_%s", REGION_NAMES[r]);
    std::fprintf(ce_, ",attacks,kills,fail_miss,fail_confused,fail_armor,births_prey,births_pred");
    std::fprintf(ce_, ",starve_prey,eaten_prey,old_prey,starve_pred,old_pred,reinj_prey,reinj_pred");
    for (int k = 0; k < 2; k++)
        for (int g = 0; g < NG; g++) std::fprintf(ce_, ",%s_%s,%s_%s_sd", KIND[k], GENES[g].name, KIND[k], GENES[g].name);
    for (int k = 0; k < 2; k++) std::fprintf(ce_, ",%s_nn_conn", KIND[k]);
    std::fprintf(ce_, "\n");

    if (P.snapshot_every > 0) {
        sn_ = open(dir, "snapshots.csv");
        std::fprintf(sn_, "t,id,kind,x,y,h,speed,energy,size,age,gen,founder");
        for (int g = 0; g < NG; g++) std::fprintf(sn_, ",%s", GENES[g].name);
        std::fprintf(sn_, "\n");
    }
    if (P.frames_every > 0) fr_ = open(dir, "frames.jsonl");
    if (P.neural_log_every > 0) {
        nn_ = open(dir, "neural.csv");
        std::fprintf(nn_, "t,id,kind,gen");
        for (int i = 0; i < nn::NI; i++) std::fprintf(nn_, ",in_%s", nn::INPUT_NAMES[i]);
        for (int i = 0; i < nn::NH; i++) std::fprintf(nn_, ",h%d", i);
        std::fprintf(nn_, ",out_turn,out_throttle,out_attack\n");
    }
}

Logger::~Logger() {
    for (FILE* f : {ge_, ev_, ce_, sn_, fr_, nn_})
        if (f) std::fclose(f);
}

void Logger::event(const World& w, const char* ev, const Agent& a, const char* cause) {
    double n = a.obs > 0 ? a.obs : 1;
    std::fprintf(ev_, "%ld,%s,%d,%s,%d,%d,%d,%d,%s,%.1f,%.1f,%.2f,%.3f,%d,%d,%s,%.3f,%.4f,%.5f\n", w.t, ev, a.id,
                 KIND[a.kind], a.parent, a.founder, a.gen, a.age, cause, a.x, a.y, a.E, a.size, a.kills, a.children,
                 REGION_NAMES[w.region_at(a.x, a.y)], a.sum_kin / n, a.sum_enemy / n, a.sum_intake / n);
}

void Logger::genome(const World& w, const Agent& a) {
    if (!ge_) return;
    std::fprintf(ge_, "%ld,%d,%s,%d,%d,%d,%d", w.t, a.id, KIND[a.kind], a.parent, a.founder, a.gen, (int)a.immigrant);
    for (int g = 0; g < NG; g++) std::fprintf(ge_, ",%.4f", a.g.b[g]);
    std::fprintf(ge_, "\n");
}

void Logger::neural(const World& w, const Agent& a, const float* tr, int n) {
    std::fprintf(nn_, "%ld,%d,%s,%d", w.t, a.id, KIND[a.kind], a.gen);
    for (int i = 0; i < n; i++) std::fprintf(nn_, ",%.4f", tr[i]);
    std::fprintf(nn_, "\n");
}

void Logger::tick(const World& w) {
    const Params& P = w.P;
    if (w.t % P.census_every == 0) census(w);
    if (sn_ && w.t % P.snapshot_every == 0) snapshot(w);
    if (fr_ && w.t % P.frames_every == 0) frame(w);
}

void Logger::census(const World& w) {
    int n[2] = {0, 0}, juv[2] = {0, 0}, maxgen[2] = {0, 0};
    std::set<int> founders[2];
    double grass_r[NREG] = {0}, sum[2][NG] = {{0}}, sq[2][NG] = {{0}}, conn[2] = {0, 0};
    int cnt_r[2][NREG] = {{0}};
    for (auto& a : w.agents) {
        int k = a.kind;
        n[k]++;
        juv[k] += a.size < 1.f;
        maxgen[k] = std::max(maxgen[k], a.gen);
        founders[k].insert(a.founder);
        cnt_r[k][w.region_at(a.x, a.y)]++;
        for (int g = 0; g < NG; g++) { sum[k][g] += a.g.b[g]; sq[k][g] += a.g.b[g] * a.g.b[g]; }
        int c = 0;
        for (auto o : a.g.on) c += o;
        conn[k] += c;
    }
    for (size_t c = 0; c < w.grass.size(); c++) grass_r[w.region[c]] += w.grass[c];
    const Counters& C = w.cnt;
    std::fprintf(ce_, "%ld,%d,%d,%d,%d,%d,%d,%d,%zu,%zu", w.t, w.season(), n[0], n[1], juv[0], juv[1], maxgen[0],
                 maxgen[1], founders[0].size(), founders[1].size());
    for (int r = 0; r < NREG; r++) std::fprintf(ce_, ",%.1f", grass_r[r]);
    for (int k = 0; k < 2; k++)
        for (int r = 0; r < NREG; r++) std::fprintf(ce_, ",%d", cnt_r[k][r]);
    std::fprintf(ce_, ",%ld,%ld,%ld,%ld,%ld,%ld,%ld", C.attacks, C.kills, C.fail_miss, C.fail_confused, C.fail_armor, C.births[0],
                 C.births[1]);
    std::fprintf(ce_, ",%ld,%ld,%ld,%ld,%ld,%ld,%ld", C.deaths[0][1], C.deaths[0][2], C.deaths[0][3], C.deaths[1][1],
                 C.deaths[1][3], C.reinjected[0], C.reinjected[1]);
    for (int k = 0; k < 2; k++)
        for (int g = 0; g < NG; g++) {
            double m = n[k] ? sum[k][g] / n[k] : NAN;
            double v = n[k] ? std::max(0.0, sq[k][g] / n[k] - m * m) : NAN;
            std::fprintf(ce_, ",%.4f,%.4f", m, std::sqrt(v));
        }
    for (int k = 0; k < 2; k++) std::fprintf(ce_, ",%.2f", n[k] ? conn[k] / n[k] : 0.0);
    std::fprintf(ce_, "\n");
    std::fflush(ce_);
    const_cast<World&>(w).cnt = Counters{};
}

void Logger::snapshot(const World& w) {
    for (auto& a : w.agents) {
        std::fprintf(sn_, "%ld,%d,%s,%.2f,%.2f,%.3f,%.3f,%.2f,%.3f,%d,%d,%d", w.t, a.id, KIND[a.kind], a.x, a.y, a.h,
                     a.speed, a.E, a.size, a.age, a.gen, a.founder);
        for (int g = 0; g < NG; g++) std::fprintf(sn_, ",%.4f", a.g.b[g]);
        std::fprintf(sn_, "\n");
    }
    std::fflush(sn_);
}

void Logger::frame(const World& w) {
    // pasto submuestreado a <=50x50, un dígito 0-9 por celda
    int step = std::max(1, w.gn / 50), m = w.gn / step;
    std::fprintf(fr_, "{\"t\":%ld,\"s\":%d,\"L\":%.0f,\"gm\":%d,\"g\":\"", w.t, w.season(), w.L, m);
    for (int y = 0; y < m; y++)
        for (int x = 0; x < m; x++) {
            int d = (int)(w.grass[(y * step) * w.gn + x * step] / w.P.grass_max * 9.99f);
            std::fputc('0' + std::min(9, std::max(0, d)), fr_);
        }
    std::fprintf(fr_, "\",\"a\":[");
    bool first = true;
    for (auto& a : w.agents) {
        std::fprintf(fr_, "%s%d,%d,%d,%d,%d", first ? "" : ",", (int)a.x, (int)a.y, (int)(a.h * 100), a.kind,
                     (int)(a.size * 10));
        first = false;
    }
    std::fprintf(fr_, "]}\n");
}
