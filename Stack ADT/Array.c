//스택adt array로 구현
//push,pop,top,IsEmpty
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

int ary[10];
int top = -1;

void Push(int x) 
{
	if (top == 10 - 1)
	{
		printf("스택이 가득 찼습니다.\n");
		return;
	}
	ary[++top] = x;
}

void Pop()
{
	if (top == -1) return;
	top -= 1;
	printf("\n");
}

void Top()
{
	if (top == -1) return;
	printf("%d\n", ary[top]);
}

void IsEmpty()
{
	if (top == -1) printf("true\n");
	else printf("false\n");
}

void Print()
{
	if (top == -1) return;
	for (int i = top; i >=0; i--)
	{
		printf("%d ", ary[i]);
	}
	printf("\n");
}

int main(void)
{
	int num, x;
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