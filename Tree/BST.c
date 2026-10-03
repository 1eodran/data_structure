#define _CRT_SECURE_NO_WARININGS
#include<stdio.h>
#include<stdlib.h>

typedef struct _Node{
	int data;
	struct _Node* left;
	struct _Node* right;
}Node;

Node* GetNewNode(int x) {
	Node* tmp = (Node*)malloc(sizeof(Node));
	tmp->data = x;
	tmp->left = NULL;
	tmp->right = NULL;
	return tmp;
}

Node* a[100];
int front = 0;
int rear = -1;

void Enqueue(Node* root)
{
	if (rear == 99) return;
	a[++rear] = root;
}

void Dequeue()
{
	if (front == 0 && rear == -1) return;
	front += 1;
}

int IsEmpty()
{
	if (rear == -1) return 1;
	else return 0;
}

Node* Insert(Node* root, int data)
{
	if (root == NULL)
	{
		root = GetNewNode(data);
	}
	else if (root->data >= data)
	{
		root->left = Insert(root->left, data);
	}
	else
	{
		root->right = Insert(root->right, data);
	}
	return root;
}

int Search(Node* root, int data)
{
	if (root == NULL) return;

	if (root->data == data)
	{
		return data;
	}
	else if(root->data > data)
	{
		data = Search(root->left, data);
	}
	else
	{
		data = Search(root->right, data);
	}
	return data;
}

int FindMin(Node* root)
{
	if (root == NULL) return;
	while (root->left != NULL)
	{
		root = root->left;
	}
	return root->data;
}

int FindMax(Node* root)
{
	if (root == NULL) return;
	while (root->right != NULL)
	{
		root = root->right;
	}
	return root->data;
}

int FindHeight(Node* root)
{
	if (root == NULL) return -1;
	int LeftHeight = FindHeight(root->left);
	int RightHeight = FindHeight(root->right);
	if (LeftHeight >= RightHeight)
	{
		return ++LeftHeight;
	}
	else
	{
		return ++RightHeight;
	}
}

void Levelorder(Node* root)
{
	if (root == NULL) return;
	Enqueue(root);
	while (!IsEmpty()) {
		Node* current = a[front];
		printf("%d ", current->data);
		if (current->left != NULL) Enqueue(current->left);
		if (current->right != NULL) Enqueue(current->right);
		Dequeue();
	}
}

int IsBST(Node* root)
{
	if (root == NULL) return 1;
	if (IsSTL(root, root->data) && IsSTG(root, root->data) && IsBST(root->left) && IsBST(root->right)) return 1;
	else return 0;
}

int IsSTL(Node* root, int value) //IsSubtreeLesser
{
	if (root == NULL) return 1;
	if (root->data <= value && IsSTL(root->left, value) && IsSTL(root->right, value)) return 1;
	else return 0;
}

int IsSTG(Node* root, int value) //IsSubtreeGreater
{
	if (root == NULL) return 1;
	if (root->data > value && IsSTG(root->left, value) && IsSTG(root->right, value)) return 1;
	else return 0;
}

void Preorder(Node* root)
{
	if (root == NULL) return;
	printf("%d ",root->data);
	Preorder(root->left);
	Preorder(root->right);
}
void Inorder(Node* root)
{
	if (root == NULL) return;
	Inorder(root->left);
	printf("%d ", root->data);
	Inorder(root->right);
}
void Postorder(Node* root)
{
	if (root == NULL) return;
	Postorder(root->left);
	Postorder(root->right);
	printf("%d ", root->data);
}

Node* Delete(Node* root, int data) {
	if (root == NULL) return root;
	else if (root->data > data) root->left = Delete(root->left, data);
	else if (root->data < data) root->right = Delete(root->right, data);
	else {
		if (root->left == NULL && root->right == NULL) //leaf 노드인 경우
		{
			Node* tmp = root;
			root = NULL;
			free(tmp);

		}
		else if (root->right == NULL)//left child를 가지고 있는 경우
		{
			Node* tmp = root;
			root = root->left;
			free(tmp);
		}
		else if (root->left == NULL)//right child를 가지고 있는 경우
		{
			Node* tmp = root;
			root = root->right;
			free(tmp);
		}
		else// 2 children을 가지고 있는 경우
		{
			Node* tmp = FindMax(root->left);
			root->data = FindMax(root->left)->data;
			root->left = Delete(root->left, tmp->data);
		}
	}
	return root;
}


int main(void)
{
	Node* root = NULL;
	root = Insert(root, 5);
	Insert(root, 4);
	Insert(root, 3);
	Insert(root, 6);
	Insert(root,7);
	Insert(root, 8);
	Insert(root, 2);
	printf("%d ", Search(root,5));
	printf("%d ", Search(root,4));
	printf("\n최솟값: %d ", FindMin(root));
	printf("\n최댓값: %d ", FindMax(root));
	printf("\nHeight값: %d \n", FindHeight(root));
	
	
	printf("Preorder값:");
	Preorder(root);
	printf("\nInorder값:");
	Inorder(root);
	printf("\nPostorder값:");
	Postorder(root);

	printf("\nIsBST>> %d", IsBST(root));

	
	printf("\nLevelorder값:");
	Levelorder(root);
	return 0;
}
