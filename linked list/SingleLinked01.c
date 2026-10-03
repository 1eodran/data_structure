//ver1 전역변수 존재, return 값 없음
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

typedef struct _Node {
	int data;
	struct _Node* ptr;
}Node;

Node* head = NULL;

void Insert(int x)
{
	Node* tmp = (Node*)malloc(sizeof(Node));
	tmp->data = x;
	tmp->ptr = NULL;
	if (head != NULL) tmp->ptr = head;
	head = tmp;
	return;
	/*if (head == NULL)
	{
		head = tmp;
		return;
	}
	tmp->ptr = head;
	head = tmp;*/
}

void Print()
{
	Node* tmp = head;
	if (head == NULL) return;
	while (tmp != NULL)
	{
		printf("%d ", tmp->data);
		tmp = tmp->ptr;
	}
}

void Reverse()
{
	Node* prev, * cur, * next;
	prev = NULL;
	cur = head;
	if (head == NULL) return;
	while (cur != NULL)
	{
		next = cur->ptr;
		cur->ptr = prev;
		prev = cur;
		cur = next;
	}
	head = prev;
}

void Add(int index, int x)
{
	Node* tmp = (Node*)malloc(sizeof(Node));
	tmp->data = x;
	Node* prev, * cur;
	prev = head;
	cur = head->ptr;
	if (index == 0)
	{
		tmp->ptr = head;
		head = tmp;
		return;
	}
	for (int i = 0; i < index - 1; i++)
	{
		prev = prev->ptr;
		cur = cur->ptr;
	}
	prev->ptr = tmp;
	tmp->ptr = cur;
}

void Delete(int index)
{
	Node* prev, * cur;
	prev = head;
	cur = head->ptr;
	if (head == NULL) return;
	if (index == 0)
	{
		head = cur;
		free(prev);
		return;
	}
	for (int i = 0; i < index - 1; i++)
	{
		prev = prev->ptr;
		cur = cur->ptr;
	}
	prev->ptr = cur->ptr;
	free(cur);
}

int main(void)
{
	printf("데이터 입력 횟수? ");
	int x, i, n;
	int index;
	scanf("%d", &n);
	for (i = 0; i < n; i++)
	{
		printf("\n변수입력");
		scanf("%d", &x);
		Insert(x);
		Print();
	}
	
	printf("\n추가위치, 입력값 ?\n");
	scanf("%d", &index);
	scanf("%d", &x);
	Add(index, x);
	Print();

	printf("\n삭제위치\n");
	scanf("%d", &index);
	Delete(index);
	Print();

	printf("\n뒤집기출력\n");
	Reverse();
	Print();
}