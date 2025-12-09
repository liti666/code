class Station:
    def __init__(self, number, left=None, right=None):
        self.number = number
        self.left = left
        self.right = right

def PRINT_STATIONS(root):
    if root is not None:
        PRINT_STATIONS(root.left)  # 先递归打印左子树（较小的站号）
        print(root.number)          # 打印当前站号
        PRINT_STATIONS(root.right) # 递归打印右子树（较大的站号）

# 示例二叉搜索树（BST）
root = Station(10, Station(5), Station(15))
PRINT_STATIONS(root)
