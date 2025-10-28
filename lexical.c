#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <stdbool.h>


#define MAX 100
char filename[30];

char keywords[][10] = {"int", "float", "if", "else", "while", "do", "break", "return", "char", "void"};

bool iskeyword(char *word)
{
    for (int i=0; i<10; i++)
    {
        if (strcmp(word, keywords[i])== 0 )
        return true;

    }
    return false;
}

void lexicalanalyzer()
{
    FILE *p1 = fopen(filename, "r");
    if (p1 == NULL)
    {
        printf("Failed to open file \n");
        return;
    }

    char ch;
    
    while((ch = fgetc(p1))!=EOF )
    {
        if (ch == ' '|| ch == '\t' || ch == '\n')
        continue;

        //start of identifier
        int i=0;
        if(isalpha(ch)|| ch == '_')
        {
            char buffer[MAX];
            buffer[i++] = ch;
            while((ch = fgetc(p1))!= EOF && (isalnum(ch)))
            {
                buffer[i++] = ch;
            }
            buffer[i] = '\0';

            bool _iskeyword = iskeyword(buffer);
            if (_iskeyword)
            printf("Keyword : %s \n", buffer);
            else
            printf("Identifier : %s \n",buffer);

            fseek(p1, -1, SEEK_CUR);

        }
        else if (isdigit(ch))
        {
            char buffer[MAX];
            int i=0;
            buffer[i++] = ch;
            while((ch = fgetc(p1))!= EOF && isdigit(ch))
            {
                buffer[i++] = ch;
            }
            buffer[i] = '\0';
            printf("NUMBER : %s",buffer);

            if (ch != EOF)
            fseek(p1, -1, SEEK_CUR);
        }
        else if (ch == '+'||ch == '-'||ch == '*'||ch == '/'||ch == '='||ch == '^')
        {
            printf("Operator : %c\n",ch);
        }
        else
        {
            printf("Unknow character");
        }

    }
}




int main()
{
    
    printf("Enter the filename :");
    scanf("%s",filename);
    lexicalanalyzer();
}