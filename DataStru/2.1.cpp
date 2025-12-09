 //进制转换
 #include<iostream>
 using namespace std;
 
 typedef struct 
 {
    int* base;//栈底指针
    int* top ;//栈顶指针
    int size;
 }stack;
 void Initstack(stack &s,int maxsize)
 {
    s.base=new int[maxsize];
    if(!s.base)
    {
        exit(1);
    }
    s.top=s.base;
    s.size=maxsize;
 }
 void Push(stack &s,int e)
 {
    if(s.top-s.base>=s.size)
    {
        cout<<"栈满"<<endl;
        return;
    }
    *s.top++=e;
 }
 int Pop(stack &s)
 {
    if(s.top==s.base)
    {
        cout<<"栈空"<<endl;
        return 0;
    }
    return *--s.top;
 }
 int Gettop(stack &s)
 {
    if(s.top==s.base)
    {
        cout<<"栈空"<<endl;
        return 0;
    }
    return *(s.top-1);
 }
 void Destroystack(stack &s)
 {
    delete[] s.base;
 }
 int Trans(int n)
 {
    
    stack s;
    Initstack(s,100);
    if(n<=0)
    {
        cout<<0;
        return 0;
    }
    else while (n>0)
    {
        Push(s,n%2);
        n/=2;
    }

    while ((s.base!=s.top))
    {
        cout<<Pop(s);
    }
    
 }
 int main()
 {
 int n;
 cin >> n;
    Trans(n);
    return 0;

 }