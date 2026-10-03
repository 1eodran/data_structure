//ver2.지역변수
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

typedef struct _Node {
	int data;
	struct _Node* prev;
	struct _Node* next;
}Node;

Node* GetNewNode(int x)
{
	Node* tmp = (Node*)malloc(sizeof(Node));
	tmp->data = x;
	tmp->prev = NULL;
	tmp->next = NULL;
	return tmp;
}

Node* Insert(Node* head,int x)
{
	Node* tmp = GetNewNode(x);
	if (head == NULL)
	{
		head = tmp;
		return head;
	}
	head->prev = tmp;
	tmp->next = head;
	head = tmp;
	return head;
}

void Print(Node* head)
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

Node* ReversePrint(Node* head)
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
	return head;
	printf("\n");
}

Node* Delete(Node* head,int index)
{
	Node* tmp = head;
	if (head == NULL) return;
	if (index == 0)
	{
		head = tmp->next;
		tmp->next->prev = NULL;
		free(tmp);
		return head;
	}
	for (int i = 0; i < index; i++)
	{
		tmp = tmp->next;
	}
	tmp->prev->next = tmp->next;
	return head;
	if (tmp->next != NULL)
	{
		tmp->next->prev = tmp->prev;
	}
	free(tmp);
	return head;
}

Node* InsertAtHead(Node* head,int x)
{
	Node* tmp = GetNewNode(x);
	if (head == NULL)
	{
		head = tmp;
		return head;
	}
	head->prev = tmp;
	tmp->next = head;
	head = tmp;
	return head;
}

Node* InsertAtTail(Node* head,int x)
{
	Node* tmp = GetNewNode(x);
	Node* p = head;
	if (head == NULL)
	{
		head = tmp;
		return head;
	}
	if (p == NULL)
	{
		p = tmp;
		return head;
	}
	while (p->next != NULL)
	{
		p = p->next;
	}
	p->next = tmp;
	tmp->prev = p;
	return head;
}

int main(void)
{
	printf("입력횟수? ");
	int n, x;
	int num;
	int f, t;
	Node* head = NULL;
	scanf("%d", &n);
	for (int i = 0; i < n; i++)
	{
		printf("삽입할 값은?: ");
		scanf("%d", &x);
		head = Insert(head,x);
		Print(head);
	}
	printf("\n뒤집기 출력>>");
	head = ReversePrint(head);

	printf("\n삭제위치? ");
	scanf("%d", &num);
	printf("\n결과>>");
	head = Delete(head,num);
	Print(head);

	printf("\n맨앞 삽입값? ");
	scanf("%d", &f);
	head = InsertAtHead(head,f);
	printf("\n맨앞에 삽입>>");
	Print(head);

	printf("\n맨뒤 삽입값? ");
	scanf("%d", &t);
	head = InsertAtTail(head,t);
	printf("\n맨뒤에 삽입>>");
	Print(head);
}