count =1
j=2

def judement(n):
    juge=True
    i=2
    while i<n :
         if n%i==0:
             juge=False
             break
         i+=1
    if juge==True:
            return n
    
while j<=100:
    if judement(j)!=None:
        print(judement(j))
    j+=1
#while count<5:

