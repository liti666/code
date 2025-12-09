import random

def greedy_matrix_chain(p):
 
    n = len(p) - 1  # 矩阵个数
    total_cost = 0
    matrices = list(range(n))
    
    while len(matrices) > 1:
        max_cost = 0
        split_index = 0
        for i in range(len(matrices) - 1):
            current_cost = p[matrices[i]] * p[matrices[i] + 1] * p[matrices[i + 1] + 1]
            if current_cost > max_cost:
                max_cost = current_cost
                split_index = i
        total_cost += max_cost
        matrices[split_index] = matrices[split_index + 1]
        del matrices[split_index + 1]
    return total_cost


def dynamic_matrix_chain(p):

    n = len(p) - 1  # 矩阵个数
    m = [[0 if i == j else float('inf') for j in range(n + 1)] for i in range(n + 1)]
    s = [[0] * (n + 1) for _ in range(n + 1)]

    for chain_len in range(2, n + 1):
        for i in range(1, n - chain_len + 2):
            j = i + chain_len - 1
            for k in range(i, j):
                cost = m[i][k] + m[k + 1][j] + p[i - 1] * p[k] * p[j]
                if cost < m[i][j]:
                    m[i][j] = cost
                    s[i][j] = k
    return m[1][n]


if __name__ == '__main__':
    p = [random.randint(1, 100) for _ in range(5)]
    print("随机生成的矩阵维度序列 p:", p)

    # 使用贪心算法计算总运算量
    greedy_cost = greedy_matrix_chain(p)
    print("贪心算法计算量:", greedy_cost)

    # 使用动态规划算法计算最优运算量
    dynamic_cost = dynamic_matrix_chain(p)
    print("动态规划算法计算量:", dynamic_cost)

    # 验证：贪心算法得到的解不一定最优
    if greedy_cost != dynamic_cost:
        print("验证成功：贪心算法得到的解不是最优解。")
