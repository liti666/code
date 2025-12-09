#include <stdio.h>
#include <stdlib.h> // malloc, exit
#define OVERFLOW -1
// 定义节点结构
typedef struct bitNode
{
    char data;
    struct bitNode* lchild;
    struct bitNode* rchild;
} bitNode, *bitree;


void CreateTree(bitree &T)
{
    char ch;
    scanf("%c", &ch);
    if (ch == '.') {
        T = NULL;
    }
    else {
        if (!(T = (bitree)malloc(sizeof(bitNode))))// 申请失败
            exit(OVERFLOW);// 退出程序
        
        T->data = ch;           // 生成根节点
        CreateTree(T->lchild);  // 递归构造左子树
        CreateTree(T->rchild);  // 递归构造右子树
    }
}

// 2. 先序遍历 (Pre-order): 根 -> 左 -> 右
void PreOrder(bitNode *root) {
    if (root != NULL) { 
        printf("%c ", root->data); // 【根】先访问
        PreOrder(root->lchild);    // 【左】
        PreOrder(root->rchild);    // 【右】
    }
}

// 3. 中序遍历 (In-order): 左 -> 根 -> 右
void InOrder(bitNode *root) {
    if (root != NULL) {
        InOrder(root->lchild);     // 【左】先递归到底
        printf("%c ", root->data); // 【根】中间访问
        InOrder(root->rchild);     // 【右】最后递归
    }
}

// 4. 后序遍历 (Post-order): 左 -> 右 -> 根
void PostOrder(bitNode *root) {
    if (root != NULL) {
        PostOrder(root->lchild);   // 【左】
        PostOrder(root->rchild);   // 【右】
        printf("%c ", root->data); // 【根】最后才访问
    }
}
// 销毁二叉树
void DestroyTree(bitree &T) {
    if (T) {
        DestroyTree(T->lchild); // 释放左边
        DestroyTree(T->rchild); // 释放右边
        free(T);                // 释放自己
        T = NULL;               // 防止悬空指针
    }
}
int main() {
    bitree T = NULL;
    
    printf("请输入先序序列建立二叉树: \n");
    CreateTree(T);

    printf("\n-----------------------\n");
    
    printf("先序遍历结果 ( A B C D E): \n");
    PreOrder(T);
    printf("\n");

    printf("中序遍历结果 ( B A D C E): \n");
    InOrder(T);
    printf("\n");

    printf("后序遍历结果 ( B D E C A): \n");
    PostOrder(T);
    printf("\n");
    DestroyTree(T);
    return 0;
}
/*AB..CD..E..*/