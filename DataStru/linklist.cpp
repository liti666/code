#include <iostream>
#include <cstdlib>
using namespace std;

typedef int ElemType;

// 单链表结点定义
typedef struct Node {
    ElemType data;
    struct Node *next;
} Node, *LinkList;

// 初始化单链表（建立仅有头结点的空表）
void InitList(LinkList &L) {
    L = (LinkList)malloc(sizeof(Node));
    if (!L) {
        cout << "Memory allocation failed!" << endl;
        exit(1);
    }
    L->next = NULL;
}

// 在第 i 个位置插入元素 e
bool ListInsert(LinkList &L, int i, ElemType e) {
    LinkList p = L;
    int j = 0;
    // 找到第 i-1 个结点
    while (p && j < i - 1) {
        p = p->next;
        j++;
    }
    if (!p || j > i - 1) {
        cout << "Insert position invalid!" << endl;
        return false;
    }

    LinkList s = (LinkList)malloc(sizeof(Node));
    if (!s) return false;
    s->data = e;
    s->next = p->next;
    p->next = s;
    return true;
}

// 删除第 i 个元素，并返回其值
bool ListDelete(LinkList &L, int i, ElemType &e) {
    LinkList p = L;
    int j = 0;
    // 找到第 i-1 个结点
    while (p->next && j < i - 1) {
        p = p->next;
        j++;
    }
    if (!(p->next) || j > i - 1) {
        cout << "Delete position invalid!" << endl;
        return false;
    }

    LinkList q = p->next;
    p->next = q->next;
    e = q->data;
    free(q);
    return true;
}

// 遍历单链表
void TraverseList(LinkList L) {
    LinkList p = L->next;
    if (!p) {
        cout << "empty list!" << endl;
        return;
    }
    while (p) {
        cout << p->data << " ";
        p = p->next;
    }
    cout << endl;
}

// 主函数：测试程序
int main() {
    LinkList L;
    InitList(L);

    cout << "请输入一组整数（以0结束，0不存入链表）：" << endl;
    int x;
    while (cin >> x && x != 0) {
        // 每次插入到第1个位置
        ListInsert(L, 1, x);
    }

    // 第一次输出：显示插入后的表
    TraverseList(L);

    // 依次删除第1个元素，并每次输出剩余表
    ElemType e;
    while (ListDelete(L, 1, e)) {
        TraverseList(L);
    }

    return 0;
}
