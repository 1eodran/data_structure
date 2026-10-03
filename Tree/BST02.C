#include<stdio.h>
#include<stdlib.h>

typedef struct _Node {
	int data;
	struct _Node* left;
	struct _Node* right;
}Node;

Node* GetNewNode(int x)
{
	Node* tmp = (Node*)malloc(sizeof(Node));
	tmp->data = x;
	tmp->left = NULL;
	tmp->right = NULL;
	return tmp;
}

int Insert(Node* root, int x)
{
	if (root == NULL) root = GetNewNode(x);
	else if (root->data >= x)
	{
		root->left = Insert(root->left, x);
	}
	else if (root->data < x)
	{
		root->right = Insert(root->right, x);
	}

	return root;
	
}

int Search(Node* root, int x)
{
	if (root->data == NULL) return;
	
	if (root->data == x)
	{
		return x;
	}
	else if (root->data > x)
	{
		 x = Search(root->left, x);
	}
	else if (root->data < x)
	{
		x = Search(root->right, x);
	}
	return x;
}

void Inorder(Node* root)
{
	if (root == NULL) return;
	Inorder(root->left);
	printf("%d ", root->data);
	Inorder(root->right);
}

void Levelorder(Node* root)
{

}

int main(void)
{
	Node* root = NULL;
	root = Insert(root, 5);
	Insert(root, 3);
	Insert(root, 4);
	Insert(root, 6);
	Inorder(root);


}