k=0
for i in range(1,251):
    if i==250:
        print("yes")

    if i%2==0 or i%3==0 or i%7==0:
        k+=1

    
print (k)