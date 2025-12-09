def find_max(arr,low,high):
    if low==high:
        return arr[low]
    else: mid=(low+high)//2
    low_max=find_max(arr,low,mid)
    high_max=find_max(arr,mid+1,high)
    return max(low_max,high_max)

#测试代码 
if __name__ == '__main__':
       array = [3, 1, 4, 1, 5, 9, 2, 6]
       max=find_max(array,0,len(array)-1)
       print(max)



