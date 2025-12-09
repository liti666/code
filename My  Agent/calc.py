def fibonacci(n):
    fib = [0, 1]
    for i in range(2, n):
        fib.append(fib[i - 1] + fib[i - 2])
    return fib

# 计算并打印斐波那契数列的前10项
print(fibonacci(10))