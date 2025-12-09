bicycles=['trek','cannnodale','redine','specialiazed'] 
message=f"My first bicycle was a {bicycles[0].title()} " 
bicycles[0]='bike'
bicycles.insert(-1,'bus')
bicycles.insert(-1,'bus')
bicycles.append('car')
del bicycles[1]
print(bicycles) 
popped_bicycles=bicycles.pop(0)
too_expensive='bus'
bicycles.remove(too_expensive)
print(popped_bicycles)
print(bicycles) 