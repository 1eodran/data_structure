//ver1.전역변수
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

typedef struct _Node {
	int data;
	struct _Node* prev;
	struct _Node* next;
}Node;

Node* head;

Node* GetNewNode(int x)
{
	Node* tmp = (Node*)malloc(sizeof(Node));
	tmp->data = x;
	tmp->prev = NULL;
	tmp->next = NULL;
}

void Insert(int x)
{
	Node* tmp = GetNewNode(x);
	if (head == NULL)
	{
		head = tmp;
		return;
	}
	head->prev = tmp;
	tmp->next = head;
	head = tmp;
}

void Print()
{
	Node* tmp = head;
	if (head == NULL) return;
	while (tmp != NULL)
	{
		printf("%d ", tmp->data);
		tmp = tmp->next;
	}
	printf("\n");
}

void ReversePrint()
{
	Node* tmp = head;
	if (tmp == NULL) return;
	while (tmp->next != NULL)
	{
		tmp = tmp->next;
	}
	while (tmp != NULL)
	{
		printf("%d ", tmp->data);
		tmp = tmp->prev;
	}
	printf("\n");
}

void Delete(int index)
{
	Node* tmp = head;
	if (head == NULL) return;
	if (index == 0)
	{
		head = tmp->next;
		head->prev = NULL;
		free(tmp);
		return;
	}
	for (int i = 0; i < index; i++)
	{
		tmp = tmp->next;
	}
	tmp->prev->next = tmp->next;
	if (tmp->next != NULL)
	{
		tmp->next->prev = tmp->prev;
	}
	free(tmp);
}

void Add(int index, int x)
{
	Node* tmp = GetNewNode(x);
	Node* p = head;
	if (head == NULL)
	{
		head = tmp;
		return;
	}
	if (index == 0)
	{
		tmp->next = head;
		head->prev = tmp;
		head = tmp;
		return;
	}
	for (int i = 0; i < index - 1; i++)
	{
		p = p->next;
		if (p == NULL) return;
	}
	tmp->prev = p;
	tmp->next = p->next;
	if (p->next != NULL)
	{
		p->next->prev = tmp;
	}
	p->next = tmp;
}


void InsertAtHead(int x)
{
	Node* tmp = GetNewNode(x);
	if (head == NULL)
	{
		head = tmp;
		return;
	}
	head->prev = tmp;
	tmp->next = head;
	head = tmp;
}

void InsertAtTail(int x)
{
	Node* tmp = GetNewNode(x);
	Node* p = head;
	if (head == NULL)
	{
		head = tmp;
		return;
	}
	if (p == NULL)
	{
		p = tmp;
		return;
	}
	while (p->next != NULL)
	{
		p = p->next;
	}
	p->next = tmp;
	tmp->prev = p;
}

int main(void)
{
	printf("입력횟수? ");
	int n, x;
	int num;
	int num1;
	int f, t;
	scanf("%d", &n);
	for (int i = 0; i < n; i++)
	{
		printf("삽입할 값은?: ");
		scanf("%d", &x);
		Insert(x);
		Print();
	}
	printf("\n뒤집기 출력>>");
	ReversePrint();
	
	printf("\n삭제위치? ");
	scanf("%d", &num);
	printf("\n결과>>");
	Delete(num);
	Print();

	printf("\n추가위치,추가 값? ");
	scanf("%d", &num);
	scanf("%d", &num1);
	printf("\n결과>>");
	Add(num,num1);
	Print();

	printf("\n맨앞 삽입값? ");
	scanf("%d", &f);
	InsertAtHead(f);
	printf("\n맨앞에 삽입>>");
	Print();

	printf("\n맨뒤 삽입값? ");
	scanf("%d", &t);
	InsertAtTail(t);
	printf("\n맨뒤에 삽입>>");
	Print();
	
}