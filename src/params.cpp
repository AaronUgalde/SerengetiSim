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
        R(world), R(grass_cell), R(grass_max), R(regrow), R(patchy), R(fert_plain), R(fert_wet),
        R(fert_dry), R(fert_oasis), R(patch_dist), R(patch_radius), R(oasis_radius), R(season_len),
        R(ticks), R(seed), R(census_every), R(snapshot_every), R(frames_every), R(neural_log_every),
        R(neural_log_sample), R(olson), R(log_genomes), R(quiet), R(controller), R(pred_controller), R(boids_mode), R(prio_hunger), R(confusion), R(confusion_k),
        R(confusion_radius), R(armor_scale), R(bite_steepness), R(attack_cooldown), R(capture_prob), R(pred_lock), R(pred_retina), R(digest_time), R(attack_cost),
        R(pred_efficiency), R(init_prey), R(init_pred), R(prey_init_coh), R(prey_init_align), R(min_prey), R(min_pred), R(reinject),
        R(archive_size), R(max_agents), R(prey_emax), R(prey_basal), R(prey_body), R(prey_graze),
        R(prey_maturity), R(prey_maxage), R(prey_radius), R(pred_emax), R(pred_basal),
        R(pred_maturity), R(pred_maxage), R(pred_radius), R(move_cost), R(vision_cost),
        R(armor_cost), R(repro_reserve), R(brood_time), R(pred_brood_time), R(max_turn), R(pred_max_turn), R(mut_rate), R(mut_scale),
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
