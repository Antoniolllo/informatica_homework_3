import numpy as np
import matplotlib.pyplot as plt


with open('system.txt', 'r') as f:
    data = [float(line.strip()) for line in f]

# Скользящее среднее
result = []
for i in range(len(data)):
    start = max(0, i - 9)
    window = data[start:i+1]
    result.append(np.mean(window))


plt.figure(figsize=(12, 6))
plt.plot(data, alpha=0.5, label='Исходные')
plt.plot(result, linewidth=2, label='После фильтра')
plt.legend()
plt.title('Фильтрация данных')
plt.xlabel('Время')
plt.ylabel('Значение')
plt.grid(True)
plt.show()


print("Первые 20 отфильтрованных значений:")
for i, val in enumerate(result[:20]):
    print(val)
