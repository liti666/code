item=[[0 for _ in range(5)] for _ in range(5)]
#输入5行5列的二维列表item
i=0
item[0][0]=1
while i<5:
    j=0
    while j<5:
        if j==0 and i!=0:
            item[i][0]=item[i-1][4]+1
        else:
            item[i][j]=item[i][j-1]+1
        j+=1
    i+=1
print(item[0])
#打印二维列表item
# i=0
# while i<5:
#     j=0
#     while j<5:
#         print(item[i][j],end=" ")
#         j+=1
#     print()
#     i+=1
#找出最小值并打印
i=0
minvalue=100000000
while i<5:
    j=0
    while j<5:
        if item[i][j]<minvalue:
            minvalue=item[i][j]
        j+=1
    i+=1

print("minvalue=",minvalue)