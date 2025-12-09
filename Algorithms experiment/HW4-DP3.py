X = [1, 0, 0, 1, 0, 1, 0, 1]
Y = [0, 1, 0, 1, 1, 0, 1, 1, 0]
def lcs_length(X, Y):
    
    m = len(X)
    n = len(Y)
    c = [[0] * (n + 1) for _ in range(m + 1)]
    b = [[''] * (n + 1) for _ in range(m + 1)]

    for i in range(1, m + 1):
        for j in range(1, n + 1):
            if X[i-1] == Y[j-1]:
                c[i][j] = c[i-1][j-1] + 1
                b[i][j] = "↖"
            elif c[i-1][j] >= c[i][j-1]:
                c[i][j] = c[i-1][j]
                b[i][j] = "↑"
            else:
                c[i][j] = c[i][j-1]
                b[i][j] = "←"

    return c, b

def print_lcs(b, X, i, j):
    if i == 0 or j == 0: 
        return
    if b[i][j] == "↖": 
        print_lcs(b, X, i-1, j-1) 
        print(X[i-1], end=" ") 
    elif b[i][j] == "↑": 
        print_lcs(b, X, i-1, j) 
    else: 
        print_lcs(b, X, i, j-1) 
c_table, b_table = lcs_length(X, Y)  
print(" LCS 是: ", end="")
print_lcs(b_table, X, len(X), len(Y)) 
