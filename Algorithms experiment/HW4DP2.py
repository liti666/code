import math

def matrix_chain_order(p):

    n = len(p) - 1
    m = [[0] * (n + 1) for _ in range(n + 1)]
    s = [[0] * (n + 1) for _ in range(n + 1)]

    for i in range(1, n + 1):
        m[i][i] = 0

    for l in range(2, n + 1):
        for i in range(1, n - l + 2):
            j = i + l - 1
            m[i][j] = math.inf
            for k in range(i, j):
                q = m[i][k] + m[k+1][j] + p[i-1] * p[k] * p[j]
                if q < m[i][j]:
                    m[i][j] = q
                    s[i][j] = k

    return m, s

def print_optimal_parens(s, i, j):

    if i == j:
        print(f"M{i}", end="")
    else:
        print("(", end="")
        k = s[i][j]
        print_optimal_parens(s, i, k)
        print_optimal_parens(s, k + 1, j)
        print(")", end="")

p = [5, 10, 3, 12, 5, 50, 6]
m_table, s_table = matrix_chain_order(p)

n_matrices = len(p) - 1
print("最优括号化方案: ", end="")
print_optimal_parens(s_table, 1, n_matrices)
