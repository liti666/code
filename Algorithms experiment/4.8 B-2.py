def find_subsets_that_sum_to(nums, target):
    
    solutions = []
    n = len(nums)

    def backtrack(index, current_subset, current_sum):
       
        if index == n:
            if current_sum == target:
                solutions.append(list(current_subset))  
            return

        # 包含当前数字
        current_subset.append(nums [index])
        backtrack(index + 1, current_subset, current_sum + nums [index])
        current_subset.pop()  

        # 不包含当前数字
        backtrack(index + 1, current_subset, current_sum)

    backtrack(0, [], 0)
    return solutions

# --- 测试 ---
def test_find_subsets_that_sum_to():
    def check_result(actual, expected):
        """辅助函数：检查实际结果是否符合预期"""
        # 将实际结果和预期结果转换为排序后的集合进行比较
        actual_sorted = {tuple(sorted(subset)) for subset in actual}
        expected_sorted = {tuple(sorted(subset)) for subset in expected}
        return actual_sorted == expected_sorted

    test_cases = [
        ([2, 3, 6, 7], 7, [[7], [2, 2, 3]]),
        ([10, 1, 2, 7, 6, 1, 5], 8, [[1, 2, 5], [1, 7], [2, 6], [1, 1, 6]]),
        ([1, 2, 3], 7, []),
        ([-1, 0, 1], 0, [[0], [-1, 1], [-1, 0, 1]]),
        ([], 5, []),
        ([1, 2, 3], -1, []),
    ]

    for i, (nums, target, expected) in enumerate(test_cases, start=1):
        try:
            actual = find_subsets_that_sum_to(nums, target)
            print(f"测试用例 {i}: nums={nums}, target={target}, 找到的子集={actual}")
            if check_result(actual, expected):
                print(f"测试用例 {i}: 测试通过")
            else:
                print(f"测试用例 {i}: 测试失败")
        except Exception as e:
            print(f"测试用例 {i}: 测试失败，错误信息: {e}")

if __name__ == "__main__":
    test_find_subsets_that_sum_to()
