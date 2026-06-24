#include <iostream>
#include <chrono>
#include <vector>
#include <cstring>
#include <string>
#include <type_traits>

#ifdef _WIN32
#include <intrin.h>
#else
#include <x86intrin.h>
#endif

#include "../include/types.h"
#include "../include/mmap_reader.h"
#include "../include/dummy_strategy.h"
#include "../include/vwap_strategy.h"
#include "../include/momentum_strategy.h"
#include "../include/matching_engine.h"
#include "../include/engine.h"

// Templated run function so we compile highly-optimized versions of the engine for each strategy
template <typename StrategyType>
void run_backtest(const Tick* ticks, size_t num_ticks) {
    StrategyType strategy;
    MatchingEngine matcher;
    BacktestEngine<StrategyType> engine(strategy, matcher);

    // --- Cache Warm-up Phase ---
    constexpr size_t WARMUP_TICKS = 1000;
    Tick warmup_data[WARMUP_TICKS];
    std::memset(warmup_data, 0, sizeof(warmup_data));
    engine.run(warmup_data, WARMUP_TICKS);

    // Wait a tiny bit for the processor to settle
    volatile int temp = 0;
    for(int i = 0; i < 10000; ++i) temp += i;

    // --- Hot Path Profiling ---
    uint64_t start_cycles = __rdtsc();
    auto start_time = std::chrono::high_resolution_clock::now();

    engine.run(ticks, num_ticks);

    auto end_time = std::chrono::high_resolution_clock::now();
    uint64_t end_cycles = __rdtsc();

    uint64_t total_cycles = end_cycles - start_cycles;
    auto total_ns = std::chrono::duration_cast<std::chrono::nanoseconds>(end_time - start_time).count();

    std::cout << "\n--- Performance Results ---\n";
    std::cout << "Total Time (ns)       : " << total_ns << "\n";
    std::cout << "Average Latency/Tick  : " << (double)total_ns / num_ticks << " ns\n";
    std::cout << "Average Cycles/Tick   : " << (double)total_cycles / num_ticks << " cycles\n";
    
    // Output specific metrics to prevent optimizer from stripping everything
    if constexpr (std::is_same_v<StrategyType, DummyStrategy>) {
        std::cout << "Strategy Final Vol    : " << strategy.get_total_volume() << "\n";
    } else if constexpr (std::is_same_v<StrategyType, VWAPStrategy>) {
        std::cout << "Strategy Final VWAP   : " << strategy.get_vwap() << "\n";
    } else if constexpr (std::is_same_v<StrategyType, MomentumStrategy>) {
        std::cout << "Strategy Crossovers   : " << strategy.get_crossovers() << "\n";
        std::cout << "Strategy Net PnL      : $" << strategy.get_pnl() << "\n";
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " [--strategy <DUMMY|VWAP|MOMENTUM>] <tick_data.bin>\n";
        return 1;
    }

    std::string strategy_name = "DUMMY";
    std::string filename = "";

    for (int i = 1; i < argc; ++i) {
        if (std::strcmp(argv[i], "--strategy") == 0 && i + 1 < argc) {
            strategy_name = argv[i + 1];
            // Convert to uppercase for robust matching
            for (auto & c: strategy_name) c = toupper(c);
            ++i;
        } else {
            filename = argv[i];
        }
    }

    if (filename.empty()) {
        std::cerr << "Error: No tick data file provided.\n";
        return 1;
    }

    MmapReader reader(filename);
    const Tick* ticks = reinterpret_cast<const Tick*>(reader.data());
    size_t num_ticks = reader.size() / sizeof(Tick);

    if (num_ticks == 0) {
        std::cerr << "No ticks found in file.\n";
        return 1;
    }

    std::cout << "Loaded " << num_ticks << " ticks from " << filename << ".\n";
    std::cout << "Running Strategy: " << strategy_name << "\n";

    // Static Dispatch Router
    if (strategy_name == "VWAP") {
        run_backtest<VWAPStrategy>(ticks, num_ticks);
    } else if (strategy_name == "MOMENTUM") {
        run_backtest<MomentumStrategy>(ticks, num_ticks);
    } else {
        run_backtest<DummyStrategy>(ticks, num_ticks);
    }

    return 0;
}
