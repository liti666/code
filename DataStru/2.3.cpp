#include <iostream>
#include <cstring>
using namespace std;

// 定义汽车信息结构体
typedef struct {
    int license;    // 汽车牌照号码
    int time;       // 到达或离开的时刻
} Car;

// 栈结构定义（用于停车场）
const int MAX_SIZE = 100;  // 停车场最大容量

typedef struct {
    Car data[MAX_SIZE];
    int top;
} Stack;

// 栈的基本操作
void initStack(Stack &s) {
    s.top = -1;
}

bool isEmpty(Stack &s) {
    return s.top == -1;
}

bool isFull(Stack &s) {
    return s.top == MAX_SIZE - 1;
}

void push(Stack &s, Car value) {
    if (!isFull(s)) {
        s.data[++s.top] = value;
    }
}

Car pop(Stack &s) {
    Car emptyCar = {-1, -1};
    if (!isEmpty(s)) {
        return s.data[s.top--];
    }
    return emptyCar;
}

Car getTop(Stack &s) {
    Car emptyCar = {-1, -1};
    if (!isEmpty(s)) {
        return s.data[s.top];
    }
    return emptyCar;
}

// 队列节点定义
typedef struct QueueNode {
    Car car;
    struct QueueNode *next;
} QueueNode;

// 队列结构定义
typedef struct {
    QueueNode *front;
    QueueNode *rear;
} Queue;

// 队列的基本操作
void initQueue(Queue &q) {
    q.front = q.rear = new QueueNode;
    q.front->next = nullptr;
}

bool isEmpty(Queue &q) {
    return q.front == q.rear;
}

void enQueue(Queue &q, Car car) {
    QueueNode *newNode = new QueueNode;
    newNode->car = car;
    newNode->next = nullptr;
    q.rear->next = newNode;
    q.rear = newNode;
}

Car deQueue(Queue &q) {
    Car emptyCar = {-1, -1};
    if (!isEmpty(q)) {
        QueueNode *temp = q.front->next;
        Car car = temp->car;
        q.front->next = temp->next;
        if (q.rear == temp) {
            q.rear = q.front;
        }
        delete temp;
        return car;
    }
    return emptyCar;
}

// 停车场管理函数
void parkingManagement(int n) {
    Stack parkStack;    // 停车场栈
    Stack tempStack;    // 临时栈
    Queue waitQueue;    // 便道队列
    
    initStack(parkStack);
    initStack(tempStack);
    initQueue(waitQueue);
    
    char action;
    int license, time;
    
    cout << "停车场管理系统（容量：" << n << ")" << endl;
    cout << "请输入操作(A:到达, D:离去, E:结束）：" << endl;
    
    while (true) {
        cin >> action;
        if (action == 'E') {
            cin >> license >> time; // 读取结束标志的无关参数
            break;
        }
        
        cin >> license >> time;
        
        if (action == 'A') { // 车辆到达
            Car newCar = {license, time};
            
            if (!isFull(parkStack)) {
                // 停车场未满，直接停入
                push(parkStack, newCar);
                cout << "汽车" << license << "停入停车场，位置：" << (parkStack.top + 1) << endl;
            } else {
                // 停车场已满，停入便道
                enQueue(waitQueue, newCar);
                cout << "汽车" << license << "停入便道等待" << endl;
            }
        } 
        else if (action == 'D') { // 车辆离去
            bool found = false;
            int stayTime = 0;
            int fee = 0;
            
            // 在停车场中查找要离开的车辆
            while (!isEmpty(parkStack)) {
                Car currentCar = pop(parkStack);
                if (currentCar.license == license) {
                    found = true;
                    stayTime = time - currentCar.time;
                    fee = stayTime; // 假设每分钟费用为1元
                    cout << "汽车" << license << "离开停车场，停留时间：" << stayTime 
                         << "分钟，费用：" << fee << "元" << endl;
                    break;
                } else {
                    // 将其他车辆暂时移到临时栈
                    push(tempStack, currentCar);
                }
            }
            
            // 将临时栈中的车辆移回停车场
            while (!isEmpty(tempStack)) {
                push(parkStack, pop(tempStack));
            }
            
            if (!found) {
                cout << "汽车" << license << "不在停车场中" << endl;
            } else {
                // 如果便道有车，让第一辆车进入停车场
                if (!isEmpty(waitQueue)) {
                    Car waitCar = deQueue(waitQueue);
                    waitCar.time = time; // 更新进入停车场的时间
                    push(parkStack, waitCar);
                    cout << "汽车" << waitCar.license << "从便道进入停车场，位置：" 
                         << (parkStack.top + 1) << endl;
                }
            }
        }
    }
    
    // 释放队列内存
    while (!isEmpty(waitQueue)) {
        deQueue(waitQueue);
    }
    delete waitQueue.front;
}

int main() {
    int n = 2; // 停车场容量
    
    Stack parkStack, tempStack;
    Queue waitQueue;
    initStack(parkStack);
    initStack(tempStack);
    initQueue(waitQueue);
    
   // 测试数据
    Car cars[] = {{1,5}, {2,10}, {1,15}, {3,20}, {4,25}, {5,30}, {2,35}, {4,40}};
    char actions[] = {'A', 'A', 'D', 'A', 'A', 'A', 'D', 'D'};
    
    for (int i = 0; i < 8; i++) {
        cout << "\n操作: " << actions[i] << " " << cars[i].license << " " << cars[i].time << endl;
        
        if (actions[i] == 'A') {
            if (!isFull(parkStack)) {
                push(parkStack, cars[i]);
                cout << "汽车" << cars[i].license << "停入停车场，位置：" << (parkStack.top + 1) << endl;
            } else {
                enQueue(waitQueue, cars[i]);
                cout << "汽车" << cars[i].license << "停入便道等待" << endl;
            }
        } 
        else if (actions[i] == 'D') {
            bool found = false;
            
            while (!isEmpty(parkStack)) {
                Car currentCar = pop(parkStack);
                if (currentCar.license == cars[i].license) {
                    found = true;
                    int stayTime = cars[i].time - currentCar.time;
                    int fee = stayTime;
                    cout << "汽车" << cars[i].license << "离开停车场，停留时间：" << stayTime 
                         << "分钟，费用：" << fee << "元" << endl;
                    break;
                } else {
                    push(tempStack, currentCar);
                }
            }
            
            while (!isEmpty(tempStack)) {
                push(parkStack, pop(tempStack));
            }
            
            if (found && !isEmpty(waitQueue)) {
                Car waitCar = deQueue(waitQueue);
                waitCar.time = cars[i].time;
                push(parkStack, waitCar);
                cout << "汽车" << waitCar.license << "从便道进入停车场，位置：" 
                     << (parkStack.top + 1) << endl;
            }
        }
    }
    
    // 释放内存
    while (!isEmpty(waitQueue)) {
        deQueue(waitQueue);
    }
    delete waitQueue.front;
    
    return 0;
}