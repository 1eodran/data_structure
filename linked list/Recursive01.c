//재귀 리버스, 전역함수
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

typedef struct _Node {
	int data;
	struct _Node* ptr;
}Node;

Node* head=NULL;

void Insert(int x)
{
	Node* tmp = (Node*)malloc(sizeof(Node));
	tmp->data = x;
	tmp->ptr = NULL;
	if (head == NULL)
	{
		head = tmp;
		return;
	}
	tmp->ptr = head;
	head = tmp;
}

void Reverse(Node* p)
{
	if (p->ptr == NULL)
	{
		head = p;
		printf("%d ", p->data);
		return;
	}
	Reverse(p->ptr);
	Node* q = p->ptr;
	q->ptr = p;
	p->ptr = NULL;
	printf("%d ", p->data);
}


int main(void)
{
	printf("데이터 입력 횟수? ");
	int x, i, n;
	scanf("%d", &n);
	for (i = 0; i < n; i++)
	{
		printf("\n변수입력");
		scanf("%d", &x);
		Insert(x);
	}
	Reverse(head);
}