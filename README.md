# High-Frequency Trading (HFT) Backtesting Engine

A blazingly fast, event-driven HFT backtesting engine built in modern C++20. 

This engine is capable of processing historical tick data (trades and quotes) with single-digit nanosecond latency. It achieves this by ruthlessly eliminating software abstractions that cause CPU overhead, utilizing zero-copy memory mapping, and enforcing static polymorphism.

## Core Features

- **Zero-Copy Ingestion**: Uses memory-mapped files (`mmap` / `MapViewOfFile`) to stream gigabytes of raw binary tick data directly from the OS page cache into the processor.
- **Cache-Line Aligned Data**: Data structures are strictly padded to exactly 64 bytes to prevent false sharing and perfectly utilize L1/L2 CPU caches.
- **Static Polymorphism**: Uses the Curiously Recurring Template Pattern (CRTP) for strategy implementation, completely eliminating `vtable` pointer lookups in the hot path.
- **Offline Data Pipeline**: Separates slow string parsing from execution. Converts standard CSV data into optimized binary blobs offline.
- **Real Binance Data**: Includes a Python script to fetch real-world tick data from Binance's public API.

## Requirements
- CMake 3.20+
- A modern C++20 compiler (GCC, Clang, or MSVC)
- Python 3+ (for fetching real data)

## Build Instructions

```bash
mkdir build
cd build
cmake ..
cmake --build . --config Release
```

## Quick Start Pipeline (Windows)

We provide a streamlined PowerShell script that automatically fetches real historical data, converts it to binary, and runs the engine.

```powershell
# Run the Momentum strategy on 5,000 real BTC trades
.\run_pipeline.ps1 -Trades 5000 -Strategy MOMENTUM

# Run the VWAP strategy on 50,000 real BTC trades
.\run_pipeline.ps1 -Trades 50000 -Strategy VWAP
```

## Manual Usage

**1. Convert CSV to Binary**
```bash
./build/Release/csv_to_bin data.csv data.bin
```

**2. Run the Engine**
```bash
./build/Release/backtest_engine --strategy VWAP data.bin
```

## Strategies Included
- **DUMMY**: A baseline strategy that does minimal math to measure pure engine overhead.
- **VWAP**: Calculates the Volume-Weighted Average Price on the fly.
- **MOMENTUM**: A fast/slow Exponential Moving Average crossover strategy with a simulated Profit and Loss (PnL) tracker.
