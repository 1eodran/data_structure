#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct BtreeNode_ {
	int* keys; // 키
	struct BtreeNode_** child; //자녀 노드 포인터
	int t; //최소 자녀 노드수 t
	int n; //현재 키 수
	bool leaf; //leaf node 여부
}BtreeNode;

BtreeNode* root;

BtreeNode* GetNewNode(int to, int leafo)
{
	BtreeNode* tmp = (BtreeNode*)malloc(sizeof(BtreeNode));
	tmp->t = to;
	tmp->leaf = leafo;
	tmp->keys = (int*)malloc((2 * to - 1) * sizeof(int)); //최대 key수 2t-1
	tmp->child = (BtreeNode**)malloc((2 * to) * sizeof(BtreeNode*)); //최대 자녀 노드수 2t
	tmp->n = 0; //현재 키 수 초기화
	return tmp;
}

void Insert(BtreeNode* node, int key) {
	int i = node->n;

	if (node->leaf) {
		// 리프 노드에 키를 삽입
		while (i >= 1 && key < node->keys[i - 1]) {
			node->keys[i] = node->keys[i - 1];
			i--;
		}
		node->keys[i] = key;
		node->n++;
	}
	else {
		// 자식 노드로 삽입 위치를 찾아 이동
		while (i >= 1 && key < node->keys[i - 1])
			i--;

		if (node->child[i]->n == (2 * node->t - 1)) {
			// 자식 노드가 가득 차 있는 경우
			SplitChild(node, i);
			if (key > node->keys[i])
				i++;
		}
		Insert(node->child[i], key);
	}
}

void SplitChild(BtreeNode* parentNode, int childIndex) {
	BtreeNode* childNode = parentNode->child[childIndex];
	BtreeNode* newNode = GetNewNode(childNode->t, childNode->leaf);

	// 새로운 노드에 키와 자식 노드 복사
	for (int j = 0; j < childNode->t - 1; j++)
		newNode->keys[j] = childNode->keys[j + childNode->t];

	if (!childNode->leaf) {
		for (int j = 0; j < childNode->t; j++)
			newNode->child[j] = childNode->child[j + childNode->t];
	}

	childNode->n = childNode->t - 1;

	// 부모 노드에 키와 새로운 자식 노드 삽입
	for (int j = parentNode->n; j >= childIndex + 1; j--)
		parentNode->child[j + 1] = parentNode->child[j];

	parentNode->child[childIndex + 1] = newNode;

	for (int j = parentNode->n - 1; j >= childIndex; j--)
		parentNode->keys[j + 1] = parentNode->keys[j];

	parentNode->keys[childIndex] = childNode->keys[childNode->t - 1];
	parentNode->n++;
}

void Delete(BtreeNode* root, int k)
{
	if (root == NULL)
	{
		printf("B트리가 비어있습니다.\n");
		return;
	}

	int minKeys = root->leaf ? root->t - 1 : root->t;

	if (root->n == 0)
	{
		if (root->leaf)
		{
			printf("B트리에서 키 %d를 찾을 수 없습니다.\n", k);
			return;
		}
		else
		{
			BtreeNode* child = root->child[0];
			if (child->n == 0)
			{
				FreeNode(root);
				root = child;
			}
		}
	}

	DeleteKey(root, k, minKeys);

	if (root->n == 0 && !root->leaf)
	{
		BtreeNode* tmp = root;
		root = root->child[0];
		free(tmp);
	}
}

void DeleteKey(BtreeNode* node, int key, int minKeys)
{
    int i = 0;

    while (i < node->n && key > node->keys[i])
        i++;

    if (i < node->n && key == node->keys[i])
    {
        if (node->leaf)
        {
            // 리프 노드에서 키를 삭제
            for (int j = i; j < node->n - 1; j++)
                node->keys[j] = node->keys[j + 1];
            node->n--;
        }
        else
        {
            BtreeNode* predNode = node->child[i];
            BtreeNode* succNode = node->child[i + 1];

            if (predNode->n >= minKeys)
            {
                // 선임자와 위치를 바꾸고 선임자에서 키를 삭제
                int predKey = GetPredecessor(predNode);
                node->keys[i] = predKey;
                DeleteKey(predNode, predKey, minKeys);
            }
            else if (succNode->n >= minKeys)
            {
                // 후임자와 위치를 바꾸고 후임자에서 키를 삭제
                int succKey = GetSuccessor(succNode);
                node->keys[i] = succKey;
                DeleteKey(succNode, succKey, minKeys);
            }
            else
            {
                // 선임자와 후임자가 최소 키 수인 경우
                MergeChildren(node, i);
                DeleteKey(predNode, key, minKeys);
            }
        }
    }
    else
    {
        BtreeNode* childNode = node->child[i];

        if (childNode->n == minKeys - 1)
        {
            // 삭제할 키가 있는 자식 노드가 최소 키 수인 경우
            BtreeNode* leftSibling = (i > 0) ? node->child[i - 1] : NULL;
            BtreeNode* rightSibling = (i < node->n) ? node->child[i + 1] : NULL;

            if (leftSibling && leftSibling->n >= minKeys)
                BorrowFromLeftSibling(node, i);
            else if (rightSibling && rightSibling->n >= minKeys)
                BorrowFromRightSibling(node, i);
            else if (leftSibling)
                MergeChildren(node, i - 1);
            else
                MergeChildren(node, i);
        }

        DeleteKey(childNode, key, minKeys);
    }
}

void FreeNode(BtreeNode* node)
{
    if (node)
    {
        free(node->keys);
        free(node->child);
        free(node);
    }
}

void PrintBtree(BtreeNode* root)
{
    if (root == NULL)
    {
        printf("B트리가 비어있습니다.\n");
        return;
    }

    BtreeNode* queue[100];
    int front = 0, rear = 0;

    queue[rear++] = root;

    while (front != rear)
    {
        int levelSize = rear - front;

        for (int i = 0; i < levelSize; i++)
        {
            BtreeNode* current = queue[front++];

            for (int j = 0; j < current->n; j++)
            {
                printf("%d ", current->keys[j]);
            }

            if (!current->leaf)
            {
                for (int j = 0; j <= current->n; j++)
                {
                    queue[rear++] = current->child[j];
                }
            }

            printf("| ");
        }

        printf("\n");
    }
}

int main()
{
    root = GetNewNode(3, true);

    Insert(root, 10);
    Insert(root, 20);
    Insert(root, 5);
    Insert(root, 6);
    Insert(root, 12);
    Insert(root, 30);
    Insert(root, 7);
    Insert(root, 17);

    printf("B트리 출력:\n");
    PrintBtree(root);

    Delete(root, 6);
    Delete(root, 20);

    printf("B트리 삭제 후 출력:\n");
    PrintBtree(root);

    return 0;
}

