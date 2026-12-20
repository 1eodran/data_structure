//재귀 리버스, 지역함수
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

typedef struct _Node {
	int data;
	struct _Node* ptr;
}Node;

void Insert(Node* head,int x)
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
	return head;
}

Node* Reverse(Node* head, Node* p)
{
	if (p->ptr == NULL)
	{
		head = p;
		printf("%d ", p->data);
		return head;
	}
	Reverse(p->ptr);
	Node* q = p->ptr;
	q->ptr = p;
	p->ptr = NULL;
	printf("%d ", p->data);
	return head;
}


int main(void)
{
	printf("데이터 입력 횟수? ");
	int x, i, n;
	Node* head = NULL;
	scanf("%d", &n);
	for (i = 0; i < n; i++)
	{
		printf("\n변수입력");
		scanf("%d", &x);
		head=Insert(x);
	}
	head=Reverse(head);
}