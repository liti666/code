import time
import random

# 二分分治算法
def dac_helper(a, t, e, start, end):

    if start == end:
        return e[0] + a[0][start], e[1] + a[1][start]
    
    mid = (start + end) // 2
    # 左半部分：从 start 到 mid
    left_cost0, left_cost1 = dac_helper(a, t, e, start, mid)
    # 右半部分：从 mid+1 到 end
    right_cost0, right_cost1 = dac_helper(a, t, [0, 0], mid + 1, end)
    
    combined0 = min(left_cost0 + right_cost0, left_cost1 + t[1][mid] + right_cost0)
    combined1 = min(left_cost1 + right_cost1, left_cost0 + t[0][mid] + right_cost1)
    return combined0, combined1

def divide_and_conquer(a, t, e, x, n):
    """
      a: 2 x n 加工时间
      t: 2 x (n-1) 转换时间
      e: 进入时间列表 [e0, e1]
      x: 离开时间列表 [x0, x1]
      n: 站点个数
    """
    if n == 0:
        return 0
    if n == 1:
        return min(e[0] + a[0][0] + x[0], e[1] + a[1][0] + x[1])
    cost0, cost1 = dac_helper(a, t, e, 0, n - 1)
    return min(cost0 + x[0], cost1 + x[1])

# 动态规划算法
def dynamic_programming(a, t, e, x, n):
    f0 = e[0] + a[0][0]
    f1 = e[1] + a[1][0]
    for j in range(1, n):
        new_f0 = min(f0 + a[0][j], f1 + t[1][j - 1] + a[0][j])
        new_f1 = min(f1 + a[1][j], f0 + t[0][j - 1] + a[1][j])
        f0, f1 = new_f0, new_f1
    return min(f0 + x[0], f1 + x[1])

# 生成测试数据
def generate_test_data(n):
    a = [[random.randint(1, 10) for _ in range(n)] for _ in range(2)]
    t = [[random.randint(1, 5) for _ in range(n - 1)] for _ in range(2)]
    e = [random.randint(1, 5), random.randint(1, 5)]
    x = [random.randint(1, 5), random.randint(1, 5)]
    return a, t, e, x

# 对比两种算法的计算时间
def compare_algorithms(n, repeat=1000):
    a, t, e, x = generate_test_data(n)
       
    # 计时二分分治算法
    start = time.time()
    for _ in range(repeat):
        divide_and_conquer(a, t, e, x, n)
    time_dac = time.time() - start

    # 计时动态规划算法
    start = time.time()
    for _ in range(repeat):
        dynamic_programming(a, t, e, x, n)
    time_dp = time.time() - start

    print(f"二分分治算法耗时: {time_dac:.6f} 秒")
    print(f"动态规划算法耗时: {time_dp:.6f} 秒\n")

if __name__ == '__main__':
    for n in [10, 100, 1000]:
        compare_algorithms(n, repeat=1000)
