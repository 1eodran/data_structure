//스택adt list로 구현
//push,pop,top,IsEmpty
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

typedef struct _Node {
	int data;
	struct _Node* link;
}Node;

Node* top = NULL;

void Push(int x)
{
	Node* tmp = (Node*)malloc(sizeof(Node));
	tmp->data = x;
	tmp->link = NULL;
	if (top == NULL)
	{
		top = tmp;
		return;
	}
	tmp->link = top;
	top = tmp;
}

void Pop()
{
	Node* tmp = top;
	if (top == NULL) return;
	top = top->link;
	free(tmp);
}

void Top()
{
	printf("%d",top->data);
}

void IsEmpty()
{
	if (top == NULL) printf("true\n");
	else printf("false\n");
}

void Print()
{
	Node* tmp = top;
	if (top == NULL)
	{
		tmp = top;
		return;
	}
	while(tmp != NULL)
	{	
		printf("%d ", tmp->data);
		tmp = tmp->link;
	}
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
	int num,x;
	while (1)
	{
		printf("1.push 2.pop 3.top 4.isEmpty 5.종료? ");
		scanf("%d", &num);
		switch (num) {
			case 1:
				printf("push값?> ");
				scanf("%d", &x);
				Push(x);
				Print();
				break;
			case 2:
				printf("pop실행 후 출력> ");
				Pop();
				Print();
				break;
			case 3:
				printf("top의 데이터> ");
				Top();
				printf("\n");
				break;
			case 4:
				printf("isEmpty 출력> ");
				IsEmpty();
				break;
		}
		if (num == 5) break;
	}
	
}