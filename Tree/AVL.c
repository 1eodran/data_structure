#include<stdio.h>
#include<stdlib.h>

typedef struct Node_ {
    int data;
    struct Node_* left;
    struct Node_* right;
}Node;

Node* getNewNode(int data) {
    Node* tmp = (Node*)malloc(sizeof(Node));
    tmp->data = data;
    tmp->left = NULL;
    tmp->right = NULL;

    return tmp;
}

int findHeight(Node* root) {
    int leftLevel;
    int rightLevel;
    if (root == NULL) return -1;
    else if (root->left != NULL) {
        leftLevel = findHeight(root->left);
        rightLevel = findHeight(root->right);
    }
    else {
        leftLevel = findHeight(root->left);
        rightLevel = findHeight(root->right);
    }
    return leftLevel >= rightLevel ? leftLevel + 1 : rightLevel + 1;

}

int calcBalance(Node* node) {
    int LH = findHeight(node->left);
    int RH = findHeight(node->right);

    return LH - RH;
}


Node* LL(Node* node) {
    Node* l = node->left;
    Node* r = l->right; // 분해

    l->right = node;
    node->left = r;

    return l;
}

Node* RR(Node* node) {
    Node* r = node->right;
    Node* l = r->left; // 분해

    r->left = node;
    node->right = l;

    return r;
}

Node* LR(Node* node) {
    node->left = RR(node->left);
    return LL(node);
}

Node* RL(Node* node) {
    node->right = LL(node->right);
    return RR(node);
}



Node* setBalance(Node* node) {
    int balance;
    if (node == NULL)return NULL;

    balance = calcBalance(node);
    if (balance >= 2)
    {
        if (calcBalance(node->left) >= 1) {
            return LL(node);
        }
        else {
            return LR(node);
        }
    }
    else if (balance <= -2)
    {
        if (calcBalance(node->right) >= 1) {
            return RL(node);
        }
        else {
            return RR(node);
        }
    }
    else
        return node;
}

Node* insert(Node* root, int data)
{
    if (root == NULL)
    {
        Node* newNode = getNewNode(data);
        root = newNode;
        return root;
    }

    if (root->data > data)
    {
        root->left = insert(root->left, data);
        return setBalance(root);
    }
    else
    {
        root->right = insert(root->right, data);
        return setBalance(root);

    }
}

Node* findMin(Node* root) {
    if (root == NULL);
    else if (root->left == NULL);
    else
        root = findMin(root->left);
    return root;
}

Node* delete(Node* root, int data) {
    if (root == NULL) return NULL; // 트리가 비어있으면 NULL을 반환합니다.

    if (root->data > data) {
        root->left = delete(root->left, data); // 삭제할 데이터가 현재 노드의 데이터보다 작으면 왼쪽 서브트리에서 재귀적으로 노드를 삭제합니다.
        return setBalance(root); // 삭제 후 현재 노드부터 트리의 밸런스를 조정합니다.
    }
    else if (root->data < data) {
        root->right = delete(root->right, data); // 삭제할 데이터가 현재 노드의 데이터보다 크면 오른쪽 서브트리에서 재귀적으로 노드를 삭제합니다.
        return setBalance(root); // 삭제 후 현재 노드부터 트리의 밸런스를 조정합니다.
    }
    else { // (root->data == data) <- 현재 노드의 데이터와 삭제할 데이터가 일치하는 경우
        if (root->left == NULL && root->right == NULL) { // Case 1: 리프 노드
            free(root); // 현재 노드가 차지하고 있는 메모리를 해제합니다.
            return NULL; // 삭제된 노드를 나타내기 위해 NULL을 반환합니다.
        }
        else if (root->left == NULL) { // Case 2: 오른쪽 자식만 있는 노드
            Node* tmp = root->right; // 오른쪽 자식을 임시 변수에 저장합니다.
            free(root); // 현재 노드가 차지하고 있는 메모리를 해제합니다.
            return tmp; // 삭제된 노드를 대체할 새로운 노드로 오른쪽 자식을 반환합니다.
        }
        else if (root->right == NULL) { // Case 3: 왼쪽 자식만 있는 노드
            Node* tmp = root->left; // 왼쪽 자식을 임시 변수에 저장합니다.
            free(root); // 현재 노드가 차지하고 있는 메모리를 해제합니다.
            return tmp; // 삭제된 노드를 대체할 새로운 노드로 왼쪽 자식을 반환합니다.
        }
        else { // Case 4: 양쪽 자식을 모두 갖고 있는 노드
            Node* tmp = findMin(root->right); // 오른쪽 서브트리에서 최솟값을 찾습니다.

            root->data = tmp->data; // 현재 노드의 데이터를 최솟값으로 대체합니다.
            root->right = delete(root->right, tmp->data); // 오른쪽 서브트리에서 최솟값을 갖는 노드를 삭제합니다.
            return setBalance(root); // 삭제 후 현재 노드부터 트리의 밸런스를 조정합니다.
        }
    }
}

void levelOrder(Node* root) {
    if (root == NULL) return;

    Node* queue[100];
    int front = 0, rear = 0;
    int level = 0;
    int levelSize = 1;

    queue[rear++] = root;

    while (front != rear) {
        printf("Level %d: ", level);

        for (int i = 0; i < levelSize; i++) {
            Node* current = queue[front++];
            printf("%d ", current->data);

            if (current->left != NULL)
                queue[rear++] = current->left;
            if (current->right != NULL)
                queue[rear++] = current->right;
        }

        printf("\n");
        level++;
        levelSize = rear - front;
    }
}

int main(void) {
    Node* root = NULL;

    root = insert(root, 5);
    root = insert(root, 4); root = insert(root, 12); root = insert(root, 21);
    root = insert(root, 17); root = insert(root, 13);
    root = insert(root, 19);

    root = delete(root, 17);

    levelOrder(root);

}