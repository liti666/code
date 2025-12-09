def container_loading(container_weights, capacity):

    n = len(container_weights)
    # 包含索引和重量的列表
    indexed_weights = list(enumerate(container_weights))

    # 按照重量升序排序集装箱 (贪心策略：优先装载轻的集装箱)
    indexed_weights.sort(key=lambda item: item[1]) # item[1] 是重量

    loading_plan = [False] * n  # 初始化装载方案，默认都不装载
    current_weight = 0
    loaded_containers_count = 0

    for index, weight in indexed_weights:
        if current_weight + weight <= capacity:
            loading_plan[index] = True  # 装载该集装箱 (使用原始索引)
            current_weight += weight
            loaded_containers_count += 1
        else:
            # 如果当前集装箱装不下，由于已经按重量排序，后面的集装箱更重或一样重，也不可能装下
            break 

    return loading_plan, loaded_containers_count

# 示例数据
container_weights_example = [5, 2, 6, 4, 3] # 假设有5个集装箱，重量分别为 5, 2, 6, 4, 3
ship_capacity_example = 20 # 假设轮船载重限制为 20

# 执行装载算法
plan, count = container_loading(container_weights_example, ship_capacity_example)
print("装载的集装箱数量:", count)

# 为了更清晰地展示哪些集装箱被装载，可以输出原始索引和重量：
print("\n装载的集装箱详情:")
for i in range(len(plan)):
    if plan[i]:
        print(f"  集装箱 {i+1}: 重量 {container_weights_example[i]}") # 集装箱编号从1开始
print(f"\n总装载重量: {sum(container_weights_example[i] for i in range(len(plan)) if plan[i])}")