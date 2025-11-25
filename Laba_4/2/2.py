import numpy as np
import matplotlib.pyplot as plt

filename = 'system.txt'


with open(filename, 'r') as f:
    N = int(f.readline())

    A = []

    for _ in range(N):
        row = f.readline().split()  # получаем список строк
        row = [float(x) for x in row]  # преобразуем строки в числа
        A.append(row)

    # читаем последний вектор b
    b = list(map(float, f.readline().split()))

A = np.array(A)
b = np.array(b)
x = np.linalg.solve(A, b)


plt.bar(range(N), x)
plt.xlabel('Индексы переменных')
plt.ylabel('Значения x[i]')
plt.title('Решение системы линейных уравнений')
plt.show()
