import pandas as pd
import matplotlib.pyplot as plt

# Загрузка данных
df = pd.read_csv('flights.csv')

stats = df.groupby('CARGO').agg(
    flights_count=('PRICE', 'count'),      # количество рейсов
    total_price=('PRICE', 'sum'),          # общая стоимость
    total_weight=('WEIGHT', 'sum')         # общий вес
).reset_index()

print(stats)

fig, (ax1, ax2, ax3) = plt.subplots(1, 3, figsize=(15, 5))

# График 1: Количество рейсов
ax1.bar(stats['CARGO'], stats['flights_count'], color='skyblue')
ax1.set_title('Количество рейсов по авиакомпаниям')
ax1.set_ylabel('Количество рейсов')
ax1.grid(True, alpha=0.3)

# График 2: Общая стоимость
ax2.bar(stats['CARGO'], stats['total_price'], color='lightgreen')
ax2.set_title('Общая стоимость грузов по авиакомпаниям')
ax2.set_ylabel('Общая стоимость')
ax2.grid(True, alpha=0.3)

# График 3: Общий вес
ax3.bar(stats['CARGO'], stats['total_weight'], color='lightcoral')
ax3.set_title('Общий вес грузов по авиакомпаниям')
ax3.set_ylabel('Общий вес')
ax3.grid(True, alpha=0.3)

plt.tight_layout()
plt.show()
