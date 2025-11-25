import numpy as np
import matplotlib.pyplot as plt
from scipy.integrate import solve_ivp
import sympy as sp

# Символьное решение с помощью SymPy


# Определяем символы
x = sp.Symbol('x')
y = sp.Function('y')

diff_eq = sp.Eq(y(x).diff(x), -2 * y(x)) # задаем дифференциальное уравнение

# Начальное условие
initial_condition = {y(0): sp.sqrt(2)}

solution_sym = sp.dsolve(diff_eq, y(x), ics=initial_condition) # решаем дифференциальное уравнение


solution_simplified = sp.simplify(solution_sym) # упрощение

# Преобразуем символьное решение в числовую функцию
y_sym = sp.lambdify(x, solution_simplified.rhs, 'numpy')


# Численное решение с помощью SciPy

# Определяем функцию для правой части ОДУ
def ode_func(x, y):
    return -2 * y

# Задаем отрезок интегрирования
x_span = (0, 10)
x_eval = np.linspace(0, 10, 1000)

# Начальное условие
y0 = [np.sqrt(2)]

# Решаем дифференциальное уравнение численно
solution_num = solve_ivp(ode_func, x_span, y0, t_eval=x_eval, method='RK45', rtol=1e-8)

# Извлекаем результаты
x_num = solution_num.t
y_num = solution_num.y[0]



y_sym_vals = y_sym(x_eval)

difference = y_sym_vals - y_num

fig, (ax1, ax2) = plt.subplots(2, 1, figsize=(12, 10))

# График 1: Оба решения
ax1.plot(x_eval, y_sym_vals, 'b-', linewidth=2, label='SymPy (аналитическое)')
ax1.plot(x_num, y_num, 'r--', linewidth=2, label='SciPy (численное)')
ax1.set_xlabel('x')
ax1.set_ylabel('y(x)')
ax1.set_title('Решения дифференциального уравнения: dy/dx = -2y, y(0) = √2')
ax1.legend()
ax1.grid(True, alpha=0.3)
ax1.set_xlim(0, 10)

# График 2: Разность решений
ax2.plot(x_eval, difference, 'g-', linewidth=2)
ax2.set_xlabel('x')
ax2.set_ylabel('Разность')
ax2.set_title('Разность аналитического и численного решений')
ax2.grid(True, alpha=0.3)
ax2.set_xlim(0, 10)

plt.tight_layout()
plt.show()

# Анализ точности
max_error = np.max(np.abs(difference))
mean_error = np.mean(np.abs(difference))

print("\n" + "=" * 40)
print("АНАЛИЗ ТОЧНОСТИ:")
print(f"Максимальная разность: {max_error:.2e}")
print(f"Средняя разность: {mean_error:.2e}")

# Дополнительный анализ: значения в нескольких точках
print("\nСРАВНЕНИЕ В ТОЧКАХ:")
test_points = [0, 1, 2, 5, 10]
print("x\tSymPy\t\tSciPy\t\tРазность")
print("-" * 45)
for point in test_points:
    sym_val = y_sym(point)
    # Находим ближайшую точку в численном решении
    idx = np.argmin(np.abs(x_num - point))
    num_val = y_num[idx]
    diff = abs(sym_val - num_val)
    print(f"{point}\t{sym_val:.6f}\t{num_val:.6f}\t{diff:.2e}")
