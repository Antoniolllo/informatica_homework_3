import sympy as sp

p, lamda, mu = sp.symbols('p lambda mu', real=True, positive=True)

M = sp.Matrix([
    [0, 0, 0, -1/p, 0, 0, 0, 0, 0],
    [0, 0, 0, 0, -1/p, 0, 0, 0, 0],
    [0, 0, 0, 0, 0, -1/p, 0, 0, 0],
    [-(lamda + 2*mu), 0, 0, 0, 0, 0, 0, 0, 0],
    [0, -mu, 0, 0, 0, 0, 0, 0, 0],
    [0, 0, -mu, 0, 0, 0, 0, 0, 0],
    [-lamda, 0, 0, 0, 0, 0, 0, 0, 0],
    [0, 0, 0, 0, 0, 0, 0, 0, 0],
    [-lamda, 0, 0, 0, 0, 0, 0, 0, 0]
])

sp.pprint(M) # вывод матрицы

char_poly = M.charpoly() # находим полином

eigenvals = M.eigenvals() # находим собственные значения

print("Ответ")

for val, multiplicity in eigenvals.items():
    print(f"λ = {val}, кратность = {multiplicity}")
"

