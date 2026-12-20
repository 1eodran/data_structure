//스택adt list로 구현
//push,pop,top,IsEmpty
//ver.2 지역변수
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

typedef struct _Node {
	int data;
	struct _Node* link;
}Node;

Node* Push(Node* top, int x)
{
	Node* tmp = (Node*)malloc(sizeof(Node));
	tmp->data = x;
	tmp->link = NULL;
	if (top == NULL)
	{
		top = tmp;
		return top;
	}
	tmp->link = top;
	top = tmp;
	return top;
}

Node* Pop(Node* top)
{
	Node* tmp = top;
	if (top == NULL) return;
	top = top->link;
	free(tmp);
	return top;
}

int Top(Node* top)
{
	return top->data;
}

int IsEmpty(Node* top)
{
	if (top == NULL) {
		printf("true\n");
		return 1;
	}
	else {
		printf("false\n");
		return 0;
	}
}

Node* Print(Node* top)
{
	Node* tmp = top;
	if (top == NULL)
	{
		tmp = top;
		return top;
	}
	while (tmp != NULL)
	{
		printf("%d ", tmp->data);
		tmp = tmp->link;
	}
	return top;
	printf("\n");

	/*
	Node* tmp;
	for(tmp=top; tmp!=NULL; tmp=tmp->link;)
	{
	printf("%d ", tmp->data);
	}*/

}

int main(void)
{
	int num, x, data;
	Node* top = NULL;
	while (1)
	{
		printf("1.push 2.pop 3.top 4.isEmpty 5.종료? ");
		scanf("%d", &num);
		switch (num) {
		case 1:
			printf("push값?> ");
			scanf("%d", &x);
			top = Push(top, x);
			Print(top);
			break;
		case 2:
			printf("pop실행 후 출력> ");
			top = Pop(top);
			Print(top);
			printf("\n");
			break;
		case 3:
			printf("top의 데이터> ");
			Top(data);
			printf("\n");
			break;
		case 4:
			printf("isEmpty 출력> ");
			IsEmpty(top);
			break;
		}
		if (num == 5) break;
	}

}