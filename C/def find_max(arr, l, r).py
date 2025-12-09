def find_max(arr, l, r):
    if l == r:
        return arr[l]
    mid = (l + r) // 2
    max_left = find_max(arr, l, mid)
    max_right = find_max(arr, mid + 1, r)
    return max(max_left, max_right)

# 测试
arr = [3, 5, 2, 9, 1, 7]
print("最大值:", find_max(arr, 0, len(arr)-1))  # 输出9