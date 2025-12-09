import random
import time

# 归并排序
def merge_sort(arr):
    if len(arr) <= 1:
        return arr
    mid = len(arr) // 2
    left = merge_sort(arr[:mid])
    right = merge_sort(arr[mid:])
    return merge(left, right)

def merge(left, right):
    merged = []
    i = j = 0
    while i < len(left) and j < len(right):
        if left[i] <= right[j]:
            merged.append(left[i])
            i += 1
        else:
            merged.append(right[j])
            j += 1
    merged.extend(left[i:])
    merged.extend(right[j:])
    return merged

# 快速排序
def quick_sort(arr):
    if len(arr) <= 1:
        return arr
    pivot = arr[random.randint(0, len(arr) - 1)]
    less = [x for x in arr if x < pivot]
    equal = [x for x in arr if x == pivot]
    greater = [x for x in arr if x > pivot]
    return quick_sort(less) + equal + quick_sort(greater)

# 测试
if __name__ == '__main__':
    n = 100000  
    test_data = [random.randint(0, 1000000) for _ in range(n)]
    
    # 测试归并排序
    data_for_merge = test_data.copy()
    start_time = time.time()
    sorted_merge = merge_sort(data_for_merge)
    merge_time = time.time() - start_time
    print(f"归并排序耗时：{merge_time:.6f}秒")
    
    # 测试快速排序
    data_for_quick = test_data.copy()
    start_time = time.time()
    sorted_quick = quick_sort(data_for_quick)
    quick_time = time.time() - start_time
    print(f"快速排序耗时：{quick_time:.6f}秒")
