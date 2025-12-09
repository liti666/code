#include <iostream>
using namespace std;

typedef struct {
    int i;  // 行号
    int j;  // 列号
    int d;  // 方向
} Position;

// 链栈节点
typedef struct StackNode {
    Position data;
    struct StackNode *next;
} StackNode, *LinkStack;

void initStack(LinkStack &S) {
    S = nullptr;
}

bool isEmpty(LinkStack S) {
    return S == nullptr;
}

void push(LinkStack &S, Position pos) {
    StackNode *newNode = new StackNode;
    newNode->data = pos;
    newNode->next = S;
    S = newNode;
}

bool pop(LinkStack &S, Position &pos) {
    if (isEmpty(S)) {
        return false;
    }
    StackNode *temp = S;
    pos = temp->data;
    S = S->next;
    delete temp;
    return true;
}

bool getTop(LinkStack S, Position &pos) {
    if (isEmpty(S)) {
        return false;
    }
    pos = S->data;
    return true;
}

// 迷宫求解函数
bool solveMaze(int maze[][10], int n, LinkStack &path) {
    // 方向数组：下、右、上、左
    int directions[4][2] = {{1,0}, {0,1}, {-1,0}, {0,-1}};
    
    // 创建访问标记数组
    int visited[10][10] = {0};
    
    // 起点位置
    Position start = {1, 1, 0};
    push(path, start);
    visited[1][1] = 1;
    
    while (!isEmpty(path)) {
        Position current;
        getTop(path, current);
        
        // 如果到达终点
        if (current.i == n && current.j == n) {
            return true;
        }
        
        // 尝试四个方向
        bool found = false;
        for (int dir = current.d; dir < 4; dir++) {
            int next_i = current.i + directions[dir][0];
            int next_j = current.j + directions[dir][1];
            
            // 检查下一个位置
            if (next_i >= 1 && next_i <= n && next_j >= 1 && next_j <= n &&
                maze[next_i][next_j] == 0 && visited[next_i][next_j] == 0) {
                
                // 更新栈顶元素
                path->data.d = dir + 1;
                
                Position nextPos = {next_i, next_j, 0};
                push(path, nextPos);
                visited[next_i][next_j] = 1;
                
                found = true;
                break;
            }
        }
        
        // 如果没有找到可行的方向，回溯
        if (!found) {
            Position temp;
            pop(path, temp);
        }
    }
    
    return false;
}

// 打印路径函数
void printPath(LinkStack path) {
    // 创建临时栈
    LinkStack tempStack;
    initStack(tempStack);
    
    Position pos;
    while (pop(path, pos)) {
        push(tempStack, pos);
    }
    
    cout << "迷宫通路为：" << endl;
    while (pop(tempStack, pos)) {
        cout << "(" << pos.i << "," << pos.j << "," << pos.d + 1 << ") ";
    }
    cout << endl;
}

int main() {
    const int n = 8;  // 迷宫大小
    int maze[10][10]; // 迷宫数组（包含围墙）
    
    // 初始化迷宫，四周加围墙（值为1）
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            maze[i][j] = 1;
        }
    }
    
    // 第一行
    maze[1][1] = 0; maze[1][2] = 0; maze[1][3] = 1; maze[1][4] = 0; 
    maze[1][5] = 0; maze[1][6] = 0; maze[1][7] = 1; maze[1][8] = 0;
    
    // 第二行
    maze[2][1] = 0; maze[2][2] = 0; maze[2][3] = 1; maze[2][4] = 0;
    maze[2][5] = 0; maze[2][6] = 0; maze[2][7] = 1; maze[2][8] = 0;
    
    // 第三行
    maze[3][1] = 0; maze[3][2] = 0; maze[3][3] = 0; maze[3][4] = 0;
    maze[3][5] = 1; maze[3][6] = 1; maze[3][7] = 0; maze[3][8] = 1;
    
    // 第四行
    maze[4][1] = 0; maze[4][2] = 1; maze[4][3] = 1; maze[4][4] = 1;
    maze[4][5] = 0; maze[4][6] = 0; maze[4][7] = 1; maze[4][8] = 0;
    
    // 第五行
    maze[5][1] = 0; maze[5][2] = 0; maze[5][3] = 0; maze[5][4] = 1;
    maze[5][5] = 0; maze[5][6] = 0; maze[5][7] = 0; maze[5][8] = 0;
    
    // 第六行
    maze[6][1] = 0; maze[6][2] = 1; maze[6][3] = 0; maze[6][4] = 0;
    maze[6][5] = 0; maze[6][6] = 1; maze[6][7] = 0; maze[6][8] = 1;
    
    // 第七行
    maze[7][1] = 0; maze[7][2] = 1; maze[7][3] = 1; maze[7][4] = 1;
    maze[7][5] = 1; maze[7][6] = 0; maze[7][7] = 0; maze[7][8] = 1;
    
    // 第八行
    maze[8][1] = 1; maze[8][2] = 1; maze[8][3] = 0; maze[8][4] = 0;
    maze[8][5] = 0; maze[8][6] = 0; maze[8][7] = 0; maze[8][8] = 0;
    
    // 打印迷宫
    cout << "迷宫：" << endl;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cout << maze[i][j] << " ";
        }
        cout << endl;
    }
    cout << endl;
    
    // 求解迷宫
    LinkStack path;
    initStack(path);
    
    if (solveMaze(maze, n, path)) {
        cout << "找到通路" << endl;
        printPath(path);
    } else {
        cout << "未找到通路" << endl;
    }
    
    return 0;
}