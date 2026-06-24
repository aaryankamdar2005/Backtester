param(
    [int]$Trades = 5000,
    [string]$Strategy = "MOMENTUM"
)

Write-Host "=========================================="
Write-Host "1. Fetching Data"
Write-Host "=========================================="
python scripts/fetch_binance_ticks.py --trades $Trades

Write-Host "`n=========================================="
Write-Host "2. Converting CSV to Binary"
Write-Host "=========================================="
.\build\csv_to_bin.exe real_data.csv real_data.bin
# Fallback if using MSVC release folder
if (-Not $?) { .\build\Release\csv_to_bin.exe real_data.csv real_data.bin }

Write-Host "`n=========================================="
Write-Host "3. Running Engine"
Write-Host "=========================================="
.\build\backtest_engine.exe --strategy $Strategy real_data.bin
if (-Not $?) { .\build\Release\backtest_engine.exe --strategy $Strategy real_data.bin }
