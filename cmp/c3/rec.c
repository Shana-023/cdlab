#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

char input[100];
int pos;

void E();
void E_();
void T();
void T_();
void F();
void P();

void match(char exp)
{
    if(input[pos]==exp)
    {
        pos++;
    }
    else
    {
        printf("Syntax error: %c\n",input[pos]);
        exit(1);
    }
}

void P()
{
    if(input[pos]=='(')
    {
        match('(');
        E();
        match(')');
    }
    else if(isalpha(input[pos]))
    {
        printf("Matched id %c\n",input[pos]);
        pos++;
    }
    else
    {
        printf("Synatx error at %c \n",input[pos]);
        exit(1);
    }
}

void E()
{
    T();
    E_();
}
 
void E_()
{
    if(input[pos]=='+' || input[pos]=='-')
    {
        match(input[pos]);
        printf("Operator %c\n",input[pos]);
        T();
	E_();
    } 
}
void T()
{
    F();
    T_();
}
void T_()
{
    if(input[pos]=='*' || input[pos]=='/')
    {
        
        printf("Matched operator %c\n",input[pos]);
match(input[pos]);
        F();
	T_();
    }
}

void F()
{
    P();
    if(input[pos]=='^')
    {
        match('^');
        printf("Operator %c\n",input[pos]);
  	F();
    }
  
}

int main()
{
    printf("ENter the expression: ");
    fgets(input,sizeof(input),stdin);

    input[strcspn(input,"\n")]='\0';

    strcat(input,"$");

    E();

    if(input[pos]=='$')
    {
        printf("\n Expression Accepted");
    }
    else
    {
        printf("Unexpected Symbol %c",input[pos]);
    }
    return 0;
}