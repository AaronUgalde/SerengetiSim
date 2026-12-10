#include "params.hpp"

#include <fstream>
#include <sstream>
#include <utility>
#include <variant>
#include <vector>

namespace {
using Ptr = std::variant<double*, int*, long*, std::string*>;
using Reg = std::vector<std::pair<const char*, Ptr>>;

#define R(x) {#x, &p.x}
Reg registry(Params& p) {
    return {
        R(world), R(walls), R(spawn_frac), R(seed), R(init_prey), R(init_pred), R(prey_radius), R(pred_radius), R(max_turn),
        R(pred_max_turn), R(controller), R(pred_controller), R(pred_retina), R(pred_const), R(pred_seed_brain), R(pred_speed), R(pred_lock), R(prey_stop), R(prey_accel), R(ray_n), R(ray_nh), R(ray_occlusion), R(ray_pred_range), R(ray_lesion), R(ray_lesion_near), R(ray_lesion_dist), R(ray_fov), R(ray_body), R(ray_delta), R(ray_heading), R(inv_frac), R(inv_rule), R(inv_thresh), R(inv_speed), R(prey_reflex), R(prey_speed_cost), R(ray_pred_miss), R(ray_pred_false), R(ray_pred_d50), R(ray_pred_dexp), R(pred_occlusion), R(prey_burst), R(prey_burst_len), R(prey_burst_cd), R(pred_spawn_out), R(prey_mass), R(pred_mass), R(confusion),
        R(confusion_k), R(confusion_radius), R(attack_cooldown), R(capture_prob), R(mut_rate), R(mut_scale),
        R(nn_seed_brain), R(nn_mut_rate), R(nn_mut_sigma), R(nn_toggle_rate),
    };
}
#undef R

std::string trim(const std::string& s) {
    size_t a = s.find_first_not_of(" \t\r\n"), b = s.find_last_not_of(" \t\r\n");
    return a == std::string::npos ? "" : s.substr(a, b - a + 1);
}
}  // namespace

bool set_param(Params& p, const std::string& key, const std::string& val) {
    for (auto& [name, ptr] : registry(p)) {
        if (key != name) continue;
        try {
            if (auto d = std::get_if<double*>(&ptr)) **d = std::stod(val);
            else if (auto i = std::get_if<int*>(&ptr)) **i = (int)std::stod(val);
            else if (auto l = std::get_if<long*>(&ptr)) **l = (long)std::stod(val);
            else **std::get_if<std::string*>(&ptr) = val;
        } catch (...) {
            return false;
        }
        return true;
    }
    return false;
}

bool load_params(Params& p, const std::string& path, std::string* err) {
    std::ifstream f(path);
    if (!f) { if (err) *err = "no se pudo abrir " + path; return false; }
    std::string line;
    int n = 0;
    while (std::getline(f, line)) {
        n++;
        auto h = line.find('#');
        if (h != std::string::npos) line = line.substr(0, h);
        line = trim(line);
        if (line.empty()) continue;
        auto eq = line.find('=');
        if (eq == std::string::npos || !set_param(p, trim(line.substr(0, eq)), trim(line.substr(eq + 1)))) {
            if (err) *err = path + ":" + std::to_string(n) + ": línea inválida o clave desconocida: " + line;
            return false;
        }
    }
    return true;
}

std::string dump_params(const Params& pc) {
    Params p = pc;  // registry necesita punteros no-const
    std::ostringstream o;
    o.precision(10);
    for (auto& [name, ptr] : registry(p)) {
        o << name << " = ";
        std::visit([&](auto* v) { o << *v; }, ptr);
        o << "\n";
    }
    return o.str();
}
