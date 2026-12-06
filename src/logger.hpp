#pragma once
// Registro de eventos y series. Todo en CSV/JSONL para analizar con Python sin dependencias.
//   events.csv     nacimientos, muertes (causa, edad), primera comida, reinyecciones
//   census.csv     cada census_every: poblaciones, medias de genes, pasto y presas por región, ataques
//   snapshots.csv  cada snapshot_every: posición y genes de todos (tamaño de grupo vs modelo nulo)
//   frames.jsonl   cada frames_every: para el visor
//   neural.csv     cada neural_log_every: entradas/ocultas/salidas de una muestra
#include <cstdio>
#include <string>

struct Agent;
class World;

class Logger {
public:
    Logger(const std::string& dir, const World& w);
    ~Logger();
    void event(const World& w, const char* ev, const Agent& a, const char* cause);
    void genome(const World& w, const Agent& a);
    void neural(const World& w, const Agent& a, const float* trace, int n);
    void tick(const World& w);  // llamado al final de cada step
    void census(const World& w);
    void snapshot(const World& w);
    void frame(const World& w);

private:
    FILE *ge_ = nullptr, *ev_ = nullptr, *ce_ = nullptr, *sn_ = nullptr, *fr_ = nullptr, *nn_ = nullptr;
    std::string dir_;
};
