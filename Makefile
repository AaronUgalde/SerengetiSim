CXX      ?= clang++
CXXFLAGS ?= -std=c++17 -O3 -Wall -Wextra -Wno-unused-parameter
CORE     := src/params.cpp src/genome.cpp src/controller.cpp src/world.cpp
HDRS     := $(wildcard src/*.hpp)

all: build/olson build/eval

build/olson: $(CORE) src/olson_main.cpp $(HDRS)
	@mkdir -p build
	$(CXX) $(CXXFLAGS) $(CORE) src/olson_main.cpp -o $@

# Evaluación de genomas guardados en varias partidas
build/eval: $(CORE) src/eval_main.cpp $(HDRS)
	@mkdir -p build
	$(CXX) $(CXXFLAGS) $(CORE) src/eval_main.cpp -o $@

# Visor en vivo: el mismo motor compilado a WebAssembly (requiere emcc)
wasm: viewer/sim.js
viewer/sim.js: $(CORE) src/wasm_api.cpp $(HDRS)
	em++ -std=c++17 -O3 $(CORE) src/wasm_api.cpp -o $@ \
	  -sMODULARIZE -sEXPORT_NAME=SimModule -sALLOW_MEMORY_GROWTH -sENVIRONMENT=web -fexceptions \
	  -sEXPORTED_FUNCTIONS=_sim_init,_sim_reset_params,_sim_set,_sim_set_gene,_sim_load_genome,_sim_step,_sim_count,_sim_agents,_sim_stats,_sim_trace,_sim_trace_size,_sim_brain,_sim_extra,_malloc,_free \
	  -sEXPORTED_RUNTIME_METHODS=cwrap,HEAPF32

serve:
	cd viewer && python3 -m http.server 8790

test: build/olson
	./build/olson --config configs/olson.cfg --gens 5 --pop 10 --out runs/test

clean:
	rm -rf build viewer/sim.js viewer/sim.wasm

.PHONY: all wasm serve test clean
