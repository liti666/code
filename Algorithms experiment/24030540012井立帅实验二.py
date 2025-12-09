def heapify(arr,n ,i):
    largest = i 
    l = 2 * i 
    r = 2 * i+1  
    if l <= n and arr[l] > arr[largest]:
        largest = l
    if r <= n and arr[r] > arr[largest]:
        largest = r
    if largest != i:
        arr[i], arr[largest] = arr[largest], arr[i] 
        heapify(arr, n, largest) 
def build_max_heap(arr):
    n = len(arr) - 1 
    for i in range(n // 2, 0, -1): 
        heapify(arr, n, i)
#测试代码
if __name__ == '__main__':
    test_array = [4, 1, 3, 2, 16, 9, 10, 14, 8, 7]
    print("原始数组 :", test_array[1:]) 
    build_max_heap(test_array)
    print("构造大顶堆后 :", test_array[1:])



