import requests
import csv
import time
import sys
import os

import argparse

def fetch_trades(symbol, limit=1000):
    url = f"https://api.binance.com/api/v3/aggTrades?symbol={symbol}&limit={limit}"
    response = requests.get(url)
    if response.status_code != 200:
        print(f"Error fetching data: {response.status_code}")
        sys.exit(1)
    return response.json()

def main():
    parser = argparse.ArgumentParser(description='Fetch Binance Ticks')
    parser.add_argument('--trades', type=int, default=50000, help='Number of trades to fetch')
    args = parser.parse_args()

    symbol = "BTCUSDT"
    limit = 1000
    total_to_fetch = args.trades
    
    print(f"Fetching {total_to_fetch} recent trades for {symbol} from Binance API...")
    
    initial_data = fetch_trades(symbol, 1)
    if not initial_data:
        print("Failed to get initial trade.")
        return
        
    last_id = initial_data[0]['a']
    start_id = last_id - total_to_fetch
    current_id = start_id
    
    all_trades = []
    
    while current_id < last_id:
        try:
            url = f"https://api.binance.com/api/v3/aggTrades?symbol={symbol}&fromId={current_id}&limit={limit}"
            response = requests.get(url)
            data = response.json()
            if not data or 'code' in data:
                print(f"Error or rate limit hit: {data}")
                break
            
            all_trades.extend(data)
            current_id = data[-1]['a'] + 1
            print(f"Fetched {len(all_trades)} trades...")
            
            # Simple rate limiting protection
            time.sleep(0.05)
            
            if len(all_trades) >= total_to_fetch:
                break
        except Exception as e:
            print(f"Exception: {e}")
            break

    # Save to the root directory
    filename = os.path.join(os.path.dirname(os.path.dirname(__file__)), 'real_data.csv')
    with open(filename, 'w', newline='') as f:
        writer = csv.writer(f)
        writer.writerow(['Symbol', 'Timestamp', 'Price', 'Volume', 'Side'])
        for t in all_trades:
            # t['m'] = True if buyer is maker (Sell), False if buyer is taker (Buy)
            side = 2 if t['m'] else 1
            # Volume in BTC is a small float. Multiply to make it an integer for our uint32_t schema.
            vol_scaled = int(float(t['q']) * 1000000)
            writer.writerow([symbol, t['T'] * 1000000, t['p'], vol_scaled, side])
            
    print(f"Saved {len(all_trades)} real trades to {filename}.")

if __name__ == "__main__":
    main()
