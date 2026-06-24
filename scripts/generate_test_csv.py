import csv
import random

with open('test.csv', 'w', newline='') as f:
    writer = csv.writer(f)
    writer.writerow(['Symbol', 'Timestamp', 'Price', 'Volume', 'Side'])
    ts = 1672531200000000000
    price = 150.0
    for _ in range(1000000): # 1 million ticks
        ts += random.randint(1000, 50000)
        price += random.uniform(-0.05, 0.05)
        vol = random.randint(10, 500)
        side = random.choice([1, 2])
        writer.writerow(['AAPL', ts, f"{price:.2f}", vol, side])

print("Generated test.csv with 1,000,000 ticks.")
