#pragma once
// Generador xoshiro256** con semilla vía splitmix64: rápido y reproducible en nativo y WASM.
#include <cmath>
#include <cstdint>

struct Rng {
    uint64_t s[4];
    bool has_spare = false;
    double spare = 0;

    explicit Rng(uint64_t seed = 1) { reseed(seed); }

    void reseed(uint64_t seed) {
        uint64_t z = seed;
        for (int i = 0; i < 4; i++) {
            z += 0x9E3779B97F4A7C15ULL;
            uint64_t x = z;
            x = (x ^ (x >> 30)) * 0xBF58476D1CE4E5B9ULL;
            x = (x ^ (x >> 27)) * 0x94D049BB133111EBULL;
            s[i] = x ^ (x >> 31);
        }
        has_spare = false;
    }
    static uint64_t rotl(uint64_t x, int k) { return (x << k) | (x >> (64 - k)); }
    uint64_t next() {
        uint64_t r = rotl(s[1] * 5, 7) * 9;
        uint64_t t = s[1] << 17;
        s[2] ^= s[0]; s[3] ^= s[1]; s[1] ^= s[2]; s[0] ^= s[3];
        s[2] ^= t; s[3] = rotl(s[3], 45);
        return r;
    }
    double uni() { return (next() >> 11) * 0x1.0p-53; }
    double uni(double a, double b) { return a + (b - a) * uni(); }
    int below(int n) { return n <= 0 ? 0 : (int)(uni() * n); }
    double normal() {
        if (has_spare) { has_spare = false; return spare; }
        double u, v, q;
        do { u = uni() * 2 - 1; v = uni() * 2 - 1; q = u * u + v * v; } while (q >= 1 || q == 0);
        double m = std::sqrt(-2 * std::log(q) / q);
        spare = v * m; has_spare = true;
        return u * m;
    }
};
