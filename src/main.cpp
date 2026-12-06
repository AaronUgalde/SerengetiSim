// CLI: ./build/sim --config configs/base.cfg --out runs/prueba --seed 3 --set confusion=0 --set ticks=50000
#include <chrono>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <memory>
#include <string>

#include "logger.hpp"
#include "params.hpp"
#include "world.hpp"

static void usage() {
    std::puts(
        "uso: sim [--config archivo.cfg] [--set clave=valor]... [--seed N] [--ticks N] [--out carpeta]\n"
        "     sim --params   (imprime todos los parámetros con sus valores por defecto)");
}

int main(int argc, char** argv) {
    Params P;
    std::string out = "runs/default";
    std::string err;
    for (int i = 1; i < argc; i++) {
        std::string a = argv[i];
        auto need = [&]() -> std::string {
            if (i + 1 >= argc) { usage(); std::exit(2); }
            return argv[++i];
        };
        if (a == "--config") {
            if (!load_params(P, need(), &err)) { std::fprintf(stderr, "%s\n", err.c_str()); return 2; }
        } else if (a == "--set") {
            std::string kv = need();
            auto eq = kv.find('=');
            if (eq == std::string::npos || !set_param(P, kv.substr(0, eq), kv.substr(eq + 1))) {
                std::fprintf(stderr, "parámetro inválido: %s\n", kv.c_str());
                return 2;
            }
        } else if (a == "--seed") P.seed = std::stol(need());
        else if (a == "--ticks") P.ticks = std::stol(need());
        else if (a == "--out") out = need();
        else if (a == "--params") { std::fputs(dump_params(P).c_str(), stdout); return 0; }
        else { usage(); return a == "-h" || a == "--help" ? 0 : 2; }
    }

    std::filesystem::create_directories(out);
    std::ofstream(out + "/params.cfg") << dump_params(P);

    World w(P);
    auto log = std::make_unique<Logger>(out, w);
    w.log = log.get();
    log->census(w);

    auto t0 = std::chrono::steady_clock::now();
    long report = std::max(1L, P.ticks / 20);
    for (long k = 0; k < P.ticks; k++) {
        w.step();
        if (!P.quiet && (k + 1) % report == 0) {
            double secs = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
            std::fprintf(stderr, "[%s] t=%ld presas=%d depredadores=%d reinyectados(dep)=%ld  %.0fs\n", out.c_str(), w.t,
                         w.count(PREY), w.count(PRED), w.total_reinjected[PRED], secs);
        }
    }
    log.reset();
    std::ofstream(out + "/done") << "ok\n";
    return 0;
}
