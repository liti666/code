item1=[1,33,55,-64,75,0]
item1.append(9)
item1.sort(key=lambda list_1:list_1)
item2=sorted(item1,reverse=True)
item2.pop(5)
item2.insert(2,99)
del item2[0]
item2.remove(33)
minvalue=0
i=0
while i<len(item2):
    if item2[i]<minvalue:
        minvalue=item2[i]
    i+=1
print(minvalue)
print(item1)
print(item2)