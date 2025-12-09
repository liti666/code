import random
import time

# 分治算法
def max_crossing_subarray(arr, left, mid, right):
    left_sum = float('-inf')
    sum_val = 0
    max_left = mid
    for i in range(mid, left - 1, -1):
        sum_val += arr[i]
        if sum_val > left_sum:
            left_sum = sum_val
            max_left = i
    right_sum = float('-inf')
    sum_val = 0
    max_right = mid + 1
    for j in range(mid + 1, right + 1):
        sum_val += arr[j]
        if sum_val > right_sum:
            right_sum = sum_val
            max_right = j
    return left_sum + right_sum, max_left, max_right
def max_subarray_dc(arr, left, right):
    if left == right:
        return arr[left], left, right
    mid = (left + right) // 2
    left_sum, left_start, left_end = max_subarray_dc(arr, left, mid)
    right_sum, right_start, right_end = max_subarray_dc(arr, mid + 1, right)
    cross_sum, cross_start, cross_end = max_crossing_subarray(arr, left, mid, right)
    if left_sum >= right_sum and left_sum >= cross_sum:
        return left_sum, left_start, left_end
    elif right_sum >= left_sum and right_sum >= cross_sum:
        return right_sum, right_start, right_end
    else:
        return cross_sum, cross_start, cross_end

# 改进后的蛮力算法
def max_subarray_bruteforce(arr):
    max_sum = float('-inf')
    start_index = 0
    end_index = 0
    n = len(arr)
    for i in range(n):
        current_sum = 0
        for j in range(i, n):
            current_sum += arr[j]
            if current_sum > max_sum:
                max_sum = current_sum
                start_index = i
                end_index = j
    return max_sum, start_index, end_index

if __name__ == '__main__':
    n = 1000  
    test_data = [random.randint(-1000, 1000) for _ in range(n)]
    
    # 分治算法测试
    start_time = time.time()
    result_dc = max_subarray_dc(test_data, 0, len(test_data) - 1)
    time_dc = time.time() - start_time
    print(f"分治算法： {result_dc[0]}, 耗时：{time_dc:.6f}秒")
    
    # 改进后的蛮力算法测试
    start_time = time.time()
    result_brute = max_subarray_bruteforce(test_data)
    time_brute = time.time() - start_time
    print(f"蛮力算法： {result_brute[0]}, 耗时：{time_brute:.6f}秒")