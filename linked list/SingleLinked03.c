//ver3 지역변수, double pointer
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

typedef struct _Node {
	int data;
	struct _Node* ptr;
}Node;

Node* Insert(Node** head, int x)
{
	Node* tmp = (Node*)malloc(sizeof(Node));
	tmp->data = x;
	tmp->ptr = NULL;
	if (*head == NULL)
	{
		*head = tmp;
		return *head;
	}
	tmp->ptr = *head;
	*head = tmp;
	return *head;
}

void Print(Node *head)
{
	Node* tmp = head;
	if (head == NULL) return;
	while (tmp != NULL)
	{
		printf("%d ", tmp->data);
		tmp = tmp->ptr;
	}
}

Node* Reverse(Node** head)
{
	Node* prev, * cur, * next;
	prev = NULL;
	cur = *head;
	if (head == NULL) return;
	while (cur != NULL)
	{
		next = cur->ptr;
		cur->ptr = prev;
		prev = cur;
		cur = next;
	}
	*head = prev;
	return *head;
}

Node* Add(Node** head, int index, int x)
{
	Node* tmp = (Node*)malloc(sizeof(Node));
	tmp->data = x;
	Node* prev, * cur;
	prev = *head;
	cur = (*head)->ptr;
	if (index == 0)
	{
		tmp->ptr = *head;
		*head = tmp;
		return *head;
	}
	for (int i = 0; i < index - 1; i++)
	{
		prev = prev->ptr;
		cur = cur->ptr;
	}
	prev->ptr = tmp;
	tmp->ptr = cur;
	return *head;
}

Node* Delete(Node** head, int index)
{
	Node* prev, * cur;
	prev = *head;
	cur = (*head)->ptr;
	if (head == NULL) return;
	if (index == 0)
	{
		*head = cur;
		free(prev);
		return *head;
	}
	for (int i = 0; i < index - 1; i++)
	{
		prev = prev->ptr;
		cur = cur->ptr;
	}
	prev->ptr = cur->ptr;
	free(cur);
	return *head;
}

int main(void)
{
	printf("데이터 입력 횟수? ");
	int x, i, n;
	int index;
	Node* head = NULL;
	scanf("%d", &n);
	for (i = 0; i < n; i++)
	{
		printf("\n변수입력");
		scanf("%d", &x);
		head = Insert(&head, x);
		Print(head);
	}

	printf("\n추가위치, 입력값 ?\n");
	scanf("%d", &index);
	scanf("%d", &x);
	head = Add(&head, index, x);
	Print(head);

	printf("\n삭제위치\n");
	scanf("%d", &index);
	head = Delete(&head, index);
	Print(head);

	printf("\n뒤집기출력\n");
	head = Reverse(&head);
	Print(head);
}