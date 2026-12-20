//스택 Q 리스트로 구현
//EnQueue DeQueue Front IsEmpty
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

typedef struct _Node {
	int data;
	struct _Node* next;
}Node;

Node* front = NULL;
Node* rear = NULL;

void EnQueue(int x)
{
	Node* tmp = (Node*)malloc(sizeof(Node));
	tmp->data = x;
	tmp->next = NULL;
	if (front == NULL && rear == NULL)
	{
		front = tmp;
		rear = tmp;
		return;
	}
	rear->next = tmp;
	rear = tmp;
}

void DeQueue()
{
	Node* tmp = front;
	if (front == NULL) return;
	if (front == rear)
	{
		front = rear = NULL;
	}
	else
	{
		front = front->next;
	}
	free(tmp);
}

void Front() //스택 젤위값 출력??
{
	if (front == NULL && rear == NULL) return;
	else printf("stack top? : %d\n", front->data);
}

void IsEmpty()
{
	if (front == NULL && rear == NULL) printf("true\n");
	else printf("false\n");
}

void Print()
{
	Node* tmp = front;
	if (front == NULL) return;
	while (front != rear->next) {
		printf("%d ", front->data);
		front = front->next;
	}
	printf("\n");
}

int main(void)
{
	EnQueue(1), EnQueue(2), EnQueue(3), EnQueue(4);
	DeQueue(), DeQueue(), DeQueue(), DeQueue();
	Front();
	Print();
	IsEmpty();
	EnQueue(5);
	Front();
	Print();
	return 0;
}
