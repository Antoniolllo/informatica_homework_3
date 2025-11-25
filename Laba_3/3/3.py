import numpy as np
import matplotlib.pyplot as plt
from matplotlib.animation import FuncAnimation

u = np.array([
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0, 10.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0
])

N = len(u)

# Циклическая матрица A
A = np.eye(N)
for i in range(N):
    A[i, (i-1) % N] = -1

# Вычисляем все шаги
steps = 255
results = [u.copy()]
u_current = u.copy()

for n in range(steps):
    u_next = u_current - 0.5 * (A @ u_current)
    u_current = u_next
    results.append(u_current.copy())


fig, ax = plt.subplots(figsize=(12, 6))
line, = ax.plot(results[0], 'b-', linewidth=2)
ax.set_xlim(0, N-1)
ax.set_ylim(-1, 11)
ax.set_xlabel('Позиция x')
ax.set_ylabel('u(x)')
ax.grid(True)
title = ax.set_title('Эволюция системы: n=0')

def animate(frame):
    line.set_ydata(results[frame])
    title.set_text(f'Эволюция системы: n={frame}')
    return line, title


ani = FuncAnimation(fig, animate, frames=256, interval=50, blit=True)


ani.save('evolution.gif', writer='pillow', fps=20)

plt.show()
