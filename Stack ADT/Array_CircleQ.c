//스택 Circle Q array로 구현
//push,pop,top,IsEmpty
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

int a[10];
int front = -1;
int rear = -1;

void Enqueue(int x)
{
	if ((rear+1)%10==front) //큐가 꽉 찼을 때
	{
		printf("스택이 가득 찼습니다.\n");
		return;
	}
	else if (front == -1 && rear== -1)//큐가 비어있을 때
	{
		front = rear = 0;
	}
	else {
		rear = (rear + 1) % 10; //(rear+1)%10
	}
	a[rear] = x;
}

void Dequeue()
{
	if (front == -1 &&rear ==-1) // 비어있을 때
	{
		printf("스택이 비어있습니다.\n");
		return;
	}
	if (rear == front) // 큐에 원소가 하나밖에 없을때
	{
		front = rear = -1;
	}
	else
	{
		front = (front + 1) % 10;
	}
	
}

void Front()
{
	printf("%d\n", a[front]);
}

void IsEmpty()
{
	if (rear == -1) printf("true\n");
	else printf("false\n");
}


void Print()
{
	if (front == -1 && rear == -1) //스택이 비었을 때
	{
		printf("스택이 비었습니다.\n");
		return;
	}
	for (int i = front; i <= rear; i++)
	{
		printf("%d ", a[i]);
	}
	printf("\n");
}

int main(void)
{
	int num, x;
	while (1)
	{
		printf("1.Enqueue 2.Dequeue 3.front 4.isEmpty 5.종료? ");
		scanf("%d", &num);
		switch (num) {
		case 1:
			printf("Enqueue값?> ");
			scanf("%d", &x);
			Enqueue(x);
			Print();
			break;
		case 2:
			printf("Dequeue실행 후 출력> ");
			Dequeue();
			Print();
			break;
		case 3:
			printf("Front의 데이터> ");
			Front();
			break;
		case 4:
			printf("isEmpty 출력> ");
			IsEmpty();
			break;
		case 5:
			return 0;
		default:
			printf("잘못된 입력입니다.\n");
		}

	}

}