#include <iostream>
#include <string>
using namespace std;

// 汽车信息类
class Car {
public:
    string id;  // 车牌号
    int arrivalTime;      // 到达时间
    
    Car(string id, int time) {
        this->id = id;
        arrivalTime = time;
    }
    
    Car() {
        id = "";
        arrivalTime = 0;
    }
    int getArrivalTime() {
        return arrivalTime;
    }
    string getId() {
        return id;
    }
};

// 停车场
class ParkingStack {
private:
    Car* spaces;     // 停车位数组
    int capacity;    // 停车场容量
    int top;         // 栈顶指针

public:
    ParkingStack(int n) {
        capacity = n;// 停车场容量
        spaces = new Car[capacity]; // 停车位数组
        top = -1;// 栈初始化为空
    }
    
    ~ParkingStack() {
        delete[] spaces;
    }
    
    // 判断栈是否已满   
    bool isFull() {
        return top == capacity - 1;
    }//
    
    // 判断栈是否为空
    bool isEmpty() {
        return top == -1;
    }
    
    // 添加车辆
       void push(Car car) {
        if (isFull()) {
             return;
        }
        spaces[++top] = car;// 添加车辆并更新栈顶指针
    }
    
    // 移除车辆并返回车辆信息
    Car pop() {
        if (isEmpty()) {
             return Car();// 返回空车对象
        }
        return spaces[top--];// 返回栈顶车辆并移除
    }
    
    // 获取栈顶元素
    Car peek() {
        if (isEmpty()) return Car();// 若为空，返回空车对象
        return spaces[top];
    }
    
    // 查找车辆在栈中的位置
    int findCar(string id) {
        for (int i = 0; i <= top; i++) {
            if (spaces[i].id == id) {
                return i + 1;  // 返回位置（从1开始）
            }
        }
        return -1;  // 未找到
    }
    
    // 移除指定车辆
    Car removeCar(string id) {
        ParkingStack tempStack(capacity);
        Car targetCar;
        bool found = false;// 标记是否找到目标车辆
        
        // 将车辆移到临时栈中查找
        while (!isEmpty()) {
            Car car = pop();
            if (car.id == id) {
                targetCar = car;// 找到目标车辆
                found = true;
                break;
            }
            tempStack.push(car);// 移动车辆到临时栈
        }
        
        while (!tempStack.isEmpty()) {
            push(tempStack.pop());
        }
        
        return found ? targetCar : Car();//返回目标车辆或空车
    }
    
    // 获取车辆数量
    int getSize() {
        return top + 1;
    }
};

class QueueNode {
public:
    Car car;
    QueueNode* next;
    
    QueueNode(Car car) {
        this->car = car;
        next = nullptr;
    }
};

// 便道
class WaitingQueue {
private:
    QueueNode* front;// 队头指针
    QueueNode* rear;// 队尾指针
    int count;// 队列中车辆数量

public:
    // 构造函数
    WaitingQueue() {
        front = rear = nullptr;
        count = 0;
    }
    
    // 析构函数
    ~WaitingQueue() {
        while (!isEmpty()) {
            dequeue();
        }
    }
    
    bool isEmpty() {
        return front == nullptr;
    }
    
    // 入队
    void enqueue(Car car) {
        QueueNode* newNode = new QueueNode(car);
        if (isEmpty()) {
            front = rear = newNode;// 队列为空时更新队头和队尾指针
        } else {
            rear->next = newNode;// 队尾指向新节点
            rear = newNode;// 更新队尾指针
        }
        count++;// 更新车辆数量
    }
    
    // 出队
    Car dequeue() {
        if (isEmpty()) return Car();
        
        QueueNode* temp = front;//存储队头节点
        Car car = front->car;// 获取队头车辆
        front = front->next;// 更新队头指针
        
        if (front == nullptr) {
            rear = nullptr;
        }// 队列为空时更新队尾指针，使得队列为空时返回nullptr
        
        delete temp;// 释放队头节点内存
        count--;// 更新车辆数量
        return car;// 返回出队车辆
    }
    
    Car peek() {
        if (isEmpty()) return Car();
        return front->car;// 返回队头车辆
    }
    
    int getCount() {
        return count;
    }
};

// 停车场管理类
class ParkingManager {
private:
    ParkingStack* parkingLot;   // 停车场
    WaitingQueue* waitingQueue; // 便道
    int parkingCapacity;        // 停车场容量
    double ratePerHour;         // 每小时费率

public:
    ParkingManager(int n, double rate = 5.0) {
        parkingCapacity = n;
        ratePerHour = rate;
        parkingLot = new ParkingStack(parkingCapacity);
        waitingQueue = new WaitingQueue();
    }
    
    ~ParkingManager() {
        delete parkingLot;
        delete waitingQueue;
    }
    
    // 处理车辆到达
    void carArrival(string id, int time) {
        Car newCar(id, time);
        
        if (!parkingLot->isFull()) {
            // 停车场未满，直接停车
            parkingLot->push(newCar);
            int position = parkingLot->findCar(id);// 车位位置
            cout << "车辆 " << id << " 停在停车场第 " << position << " 号车位" << endl;
        } else {
            // 停车场已满，进入便道等待
            waitingQueue->enqueue(newCar);
            int queuePosition = waitingQueue->getCount();// 便道位置
            cout << "车辆 " << id << " 在便道第 " << queuePosition << " 号位置等待" << endl;
        }
    }
    
    // 处理车辆离开
    void carDeparture(string id, int departureTime) {
        // 在停车场中查找车辆
        Car departedCar = parkingLot->removeCar(id);// 移除车辆并获取信息
        
        if (departedCar.id != "") {
            // 计算停车时间和费用
            int parkingTime = departureTime - departedCar.arrivalTime;
            double fee = parkingTime * ratePerHour;
            
            cout << "车辆 " << id << " 离开，停车时间: " << parkingTime 
                 << " 小时，费用: " << fee << " 元" << endl;
            
            // 如果便道有等待车辆，让第一辆进入停车场
            if (!waitingQueue->isEmpty()) {
                Car nextCar = waitingQueue->dequeue();// 获取等待车辆并出队
                nextCar.arrivalTime = departureTime;  // 更新进入停车场的时间
                parkingLot->push(nextCar);// 车辆进入停车场
                int position = parkingLot->findCar(nextCar.id);
                cout << "车辆 " << nextCar.id << " 从便道进入停车场第 " << position << " 号车位" << endl;
            }
        } else {
            // 在便道中查找并移除
            cout << "车辆 " << id << " 在便道中离开，不收费" << endl;
            removeFromWaitingQueue(id);
        }
    }
    
private:
    // 从便道中移除指定车辆
    void removeFromWaitingQueue(string id) {
        WaitingQueue tempQueue;// 临时队列
        bool found = false;
        
        // 将车辆转移到临时队列中查找
        while (!waitingQueue->isEmpty()) {
            Car car = waitingQueue->dequeue();
            if (car.id == id) {
                found = true;
                break;
            }
            tempQueue.enqueue(car);
        }
        
        // 将剩余车辆移回原队列
        while (!tempQueue.isEmpty()) {
            waitingQueue->enqueue(tempQueue.dequeue());
        }
    }
};

// 测试函数
int main () {
    ParkingManager manager(2);  // 停车场容量为2
    
    cout<<"请输入车辆信息：行为 车牌号 时间(用空格隔开)"<<endl;
    while (true) {
        string activity, id;
        int  time;
        cin >> activity >> id >> time;
        if (activity=="A")
        {
            manager.carArrival(id, time);
            cout<<"请输入车辆信息："<<endl;
            continue;
        }
        else if (activity=="D")
        {
            manager.carDeparture(id, time);
            cout<<"请输入车辆信息："<<endl;
            continue;
        }
        else if (activity=="E")
        {
            break;
        }
        else
        {
            cout<<"输入错误！请重新输入："<<endl;
            continue;

        }
    }
    return 0;  
 }
/*A 1 5
A 2 10
D 1 15
A 3 20
A 4 25
A 5 30
D 2 35
D 4 40
E 0 0*/