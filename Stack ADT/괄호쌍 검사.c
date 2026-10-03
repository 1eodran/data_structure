#include<stdio.h>
#include<string.h>

char B[30];
int top = -1;

void push(char A) {//A배열의 값을 B배열로 구현한 스택에 넣어주기
   B[++top] = A;
}

void pop() {
   --top;//어차피 top이 기준이라 뒤에는 남아있어도 괜춘
}

void IsEmpty() {
   if (top == -1)
      printf("IsEmpty: true\n");
   else
      printf("IsEmpty: false\n");
}

int main(void) {
   int i = 0;
   char A[100];//일단 문자를 받을 배열 선언
   printf("문자를 입력");
   fgets(A, sizeof(A), stdin);//배열 A 초기화
   A[strlen(A) - 1] = 0;//fgets의 마지막 엔터 제거 해주기
   while (i < strlen(A)) {//A의 글자 수 만큼 반복
      switch (A[i]) {
      case '{':
      case'[':
      case'(': {
         push(A[i]); //위 세 종류의 괄호 중 하나이면 배열B로 구현한 스택에 push
         break;
      }
      case'}': {
         if (B[top] == '{') {
            pop();//아래 세 종류의 괄호와 스택에 쌓여있는 top과 비교하여 같은 종류이면 pop
            break;
         }
         else {
            printf("error\n");
            break;//다르면 error 출력
         }
      }
      case')': {
         if (B[top] == '(') {
            pop();
            break;
         }
         else {
            printf("error\n");
            break;
         }
      }
      case']': {
         if (B[top] == '[') {
            pop();
            break;
         }
         else {
            printf("error\n");
            break;
         }
      }
      default:;// 그냥 일반적인 문자이면 그냥 패스

      }
      i++;//i값을 증가 시켜주면서 A배열의 값을 하나하나 검사한다.
   }
   printf("\n");
   IsEmpty();// 배열이 비어있는지 차 있는지 확인 

}