//recursive print, reverse 전역변수(파라미터x)
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

typedef struct _Node {
	int data;
	struct _Node* ptr;
}Node;

Node* head =NULL;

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

void RecurPrint(Node* tmp)
{
	if (tmp == NULL)
	{
		return;
	}
	printf("%d ", tmp -> data );
	RecurPrint(tmp->ptr);
}

void RecurReverse(Node* tmp)
{
	if (tmp == NULL)
	{
		return;
	}
	RecurReverse(tmp->ptr);
	printf("%d ", tmp->data);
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
	RecurPrint(head);
	printf("\n");
	RecurReverse(head);
}