import math

def shortest_path():
    
    graph = {
        0: [(1, 5), (2, 3)],
        1: [(3, 1), (4, 3), (5, 6)],
        2: [(4, 8), (5, 7), (6, 6)],
        3: [(7, 6), (8, 8)],
        4: [(7, 3), (8, 5)],
        5: [(8, 3), (9, 3)],
        6: [(9, 4), (8, 8)],
        7: [(10, 2), (11, 2)],
        8: [(11, 1), (12, 2)],
        9: [(12, 3)],
        10: [(13, 3),(14,5)],
        11: [(13, 5), (14, 2)],
        12: [(13, 6),(14, 6)],
        13: [(15, 4)],
        14: [(15, 3)],
        15: []
    }
    pre = {
        1: [0], 2: [0], 3: [1], 4: [1, 2], 5: [1, 2], 6: [2], 7: [3, 4], 8: [3, 4, 5, 6], 9: [5, 6],
        10: [7], 11: [7, 8, 9], 12: [8, 9], 13: [10, 11,12], 14: [11, 12], 15: [13, 14]
    }

# 初始化距离数组
    dist = {node: math.inf for node in range(16)}
    dist[0] = 0
    nodes_order = list(range(1, 16))

# 动态规划计算
    for u in nodes_order:
        if u in pre:
            for v in pre[u]:
                if v in graph and any(neighbor == u for neighbor, weight in graph[v]):
                    for neighbor, weight in graph[v]:
                        if neighbor == u:
                            dist[u] = min(dist[u], dist[v] + weight)

    return dist[15] 

shortest_path_distance = shortest_path()
print(f"从节点 0 到节点 15 的最短路径距离是: {shortest_path_distance}")