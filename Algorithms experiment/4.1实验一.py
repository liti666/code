profits = [
        [0, 21, 22, 23, 24, 25],  # 项目A
        [0, 12, 20, 40, 42, 50],  # 项目B
        [0, 10, 15, 20, 25, 30],  # 项目C
        [0, 30, 32, 33, 34, 36]   # 项目D
    ]
n = len(profits)  # 项目数量
r = 5             # 总投资额（万元）

# 初始化动态规划表，dp[i][j]表示前i个项目投资j万元的最大收益
dp = [[-float('inf')] * (r + 1) for _ in range(n + 1)]
dp[0][0] = 0  # 初始状态：0个项目投资0万元的收益为0

# 填充动态规划表
for i in range(1, n + 1):
    for j in range(r + 1):
        max_k = min(j, 5)  # 每个项目最多投资5万元
        for k in range(max_k + 1):
            if dp[i-1][j - k] + profits[i-1][k] > dp[i][j]:
                dp[i][j] = dp[i-1][j - k] + profits[i-1][k]

    # 回溯找到具体分配方案
allocation = [0] * n  # 记录每个项目的投资额
remaining = r
for i in range(n, 0, -1):
    # 遍历所有可能的k，找到使得当前收益最大的分配
    for k in range(0, min(remaining, 5) + 1):
        if dp[i][remaining] == dp[i-1][remaining - k] + profits[i-1][k]:
            allocation[i-1] = k
            remaining -= k
            break

    # 计算总收益
    total_return = sum(profits[i][allocation[i]] for i in range(n))
    
    # 输出结果
print(f"最大总收益：{total_return}万元")
print("分配方案：")
for i in range(n):
    print(f"项目{chr(65 + i)}：{allocation[i]}万元")
