%{
	#include<stdio.h>
	#include<string.h>
	
	int yylex(void);
	int yyerror(const char *s);
%}
  
%token VALID INVALID

%%

input:VALID {printf("Valid variable name");}
	|INVALID {printf("Invalid variable name");}
	;

%%

int yyerror(const char *s)
{
	fprintf(stderr,"\nSynatx error:%s\n ",s);
	return 0;
}
int main()
{
	printf("Enter the string:");
	yyparse();
	return 0;
}