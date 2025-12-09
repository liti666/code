def min_distance(word1: str, word2: str) -> int:
    n = len(word1)
    m = len(word2)

    # 初始化 DP 表格，dp[i][j] 表示 word1 的前 i 个字符转换为 word2 的前 j 个字符的最小操作次数
    dp = [[0] * (m + 1) for _ in range(n + 1)]

    # 初始化第一列：word2 为空字符串时，word1 的前 i 个字符需要删除 i 次才能变成空字符串
    for i in range(n + 1):
        dp[i][0] = i

    # 初始化第一行：word1 为空字符串时，word2 的前 j 个字符需要插入 j 次才能从空字符串变成 word2 的前 j 个字符
    for j in range(m + 1):
        dp[0][j] = j

    # 填充 DP 表格
    for i in range(1, n + 1):
        for j in range(1, m + 1):
            if word1[i - 1] == word2[j - 1]:
                # 如果当前字符相同，则不需要操作，操作次数与 dp[i-1][j-1] 相同
                dp[i][j] = dp[i - 1][j - 1]
            else:
                # 如果当前字符不同，则需要选择插入、删除或替换操作中操作次数最小的
                dp[i][j] = 1 + min(
                    dp[i - 1][j],      # 删除 word1[i-1]
                    dp[i][j - 1],      # 插入 word2[j-1]
                    dp[i - 1][j - 1]   # 替换 word1[i-1] 为 word2[j-1]
                )

    return dp[n][m]

# 示例
word1 = "horse"
word2 = "ros"
distance = min_distance(word1, word2)
print(f"单词 '{word1}' 到单词 '{word2}' 的编辑距离为: {distance}")  # 输出: 单词 'horse' 到单词 'ros' 的编辑距离为: 3
