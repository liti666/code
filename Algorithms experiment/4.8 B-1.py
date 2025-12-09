def is_safe(board, row, col, n):

    # 检查同一列
    for i in range(row):
        if board [i] [col] == 1:
            return False

    # 检查左上对角线
    for i, j in zip(range(row, -1, -1), range(col, -1, -1)):
        if board [i] [j] == 1:
            return False

    # 检查右上对角线
    for i, j in zip(range(row, -1, -1), range(col, n)):
        if board [i] [j] == 1:
            return False

    return True

def solve_nqueens_util(board, row, n, solutions):
   
    if row == n:
    
        solution = ["".join(["Q" if cell == 1 else "." for cell in row]) for row in board]
        solutions.append(solution)
        return

    for col in range(n):
        if is_safe(board, row, col, n):        
            board [row] [col] = 1
            solve_nqueens_util(board, row + 1, n, solutions)
            board [row] [col] = 0

def solve_nqueens(n):

    board = [[0 for _ in range(n)] for _ in range(n)]
    solutions = []
    solve_nqueens_util(board, 0, n, solutions)
    return solutions

# 解决 4 皇后问题
n = 4
all_solutions = solve_nqueens(n)

# 测试打印所有可行解
print(f"找到 {len(all_solutions)} 个 {n} 皇后问题的可行解:")
for i, solution in enumerate(all_solutions):
    print(f"\n解法 {i + 1}:")

    for row in solution:
        print(row)
    sol=i+1
print(f"\n共{sol}种解法")
if sol==2:
    print("测试通过")
else:
    print("测试失败")