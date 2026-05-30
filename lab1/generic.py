import random

def generate_bucket_friendly_data(n):
    data = []
    step = 200.0 / n
    current = -100.0
    for i in range(n):
        number = current + random.uniform(0, step)
        number = min(100.0, max(-100.0, number))
        data.append((number, f"test{i+1}")) # random.radint(100,120)
        current += step
    random.shuffle(data)
    for number, name in data:
        print(f"{number:.6f}\t{name}")
generate_bucket_friendly_data(10000)


# равномерное распределение 

with open("5000000.txt", "w", encoding="utf-8") as f:
    for _ in range(500000):
        number = random.uniform(-100.00, 100.00)
        name = "test_data"
        print(f"{number:.6f}\t{name}", file=f)