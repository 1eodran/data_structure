#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

typedef struct _Node {
	int data;
	struct _Node* prev;
	struct _Node* next;
}Node;

Node* head = NULL;

Node* GetNewNode(int x)
{
	Node* tmp = (Node*)malloc(sizeof(Node));
	tmp->data = x;
	tmp->prev = NULL;
	tmp->next = NULL;
	return tmp;
}

void Insert(int x)
{
	Node* tmp = GetNewNode(x);
	if (head == NULL)
	{
		head = tmp;
		tmp->prev = head;
		tmp->next = head;
		return;
	}
	head->prev->next = tmp;
	tmp->prev = head->prev;
	head->prev = tmp;
	tmp->next = head;

	
}

void Print()
{
	Node* tmp = head;
	if (head == NULL) return;
	do
	{
		printf("%d ", tmp->data);
		tmp = tmp->next;
	} while (tmp != head);
}

void Reverse()
{
	Node* tmp = head->prev;
	if (head == NULL) return;
	
	do {
		printf("%d ", tmp->data);
		tmp = tmp->prev;
	} while (tmp != head->prev);
	printf("\n");
}

void Add(int index, int x)
{
	Node* tmp = GetNewNode(x);
	if (head == NULL)
	{
		head = tmp;
		head->prev = head;
		head->next = head;
		return;
	}
	Node* p = head;
	if (index == 0)
	{
		head->prev->next = tmp;
		tmp->prev = head->prev;
		head->prev = tmp;
		tmp->next = head;
		head = tmp;
		return;
	}
	for (int i = 0; i < index; i++)
	{
		p = p->next;
	}
	p->prev->next = tmp;
	tmp->next = p;
}

void Delete(int index)
{
    Node* tmp = head;
    if (head == NULL) return;
    if (index == 0)
    {
        head = head->next;
        head->prev = tmp->prev;
        tmp->prev->next = head;
        free(tmp);
        return;
    }
    for (int i = 0; i < index; i++)
    {
        tmp = tmp->next;
    }
    tmp->prev->next = tmp->next;
    tmp->next->prev = tmp->prev;
    free(tmp);
}
	
int main(void)
{
	int n, x, index;
	printf("입력횟수>>");
	scanf("%d", &n);
	printf("\n");
	for (int i = 0; i < n; i++)
	{
		printf("데이터 입력>>");
		scanf("%d", &x);
		Insert(x);
	}

	printf("출력 ");
	Print();
	printf("\n");
	printf("리버스 출력 ");
	Reverse();

	printf("추가위치, 추가값? ");
	scanf("%d", &index);
	scanf("%d", &x);
	Add(index, x);
	Print();
	printf("\n");

	printf("삭제위치? ");
	scanf("%d", &index);
	Delete(index);
	Print();
}

