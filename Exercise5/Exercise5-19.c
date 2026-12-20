#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAXTOKEN 100
#define getch() (bufp > 0) ? buf[--bufp] : getchar()

enum : unsigned char { NAME = 0, PARENS, BRACKETS };

void dcl(void); /* dcl: parse a declarator */
void dirdcl(void);  /* parese a direct declarator */

int gettoken(void);
int tokentype;              /* type of last tokken */
char token[MAXTOKEN];       /* last token string */
char name[MAXTOKEN];        /* identifer name */
char datatype[MAXTOKEN];    /* data type = char, int, etc */
char out[1000];             /* output string */

#define TYPECOUNT 5
const char* typelist[TYPECOUNT] = { "char", "int", "void", "double", "float" };
int istype(const char*);

#define BUFFERSIZE 100
char buf[BUFFERSIZE]; /* buffer for ungetch */
int bufp = 0; /* next free position in buf */
#define NUMBER '0'

int main()
{
#if 1
    /* undcl: convert word description to declaration */
    int type;
    char temp[MAXTOKEN];

    while(gettoken() != EOF)
    {
        strcpy(out, token);
        while((type = gettoken()) != '\n')
        {
            if(type == PARENS || type == BRACKETS)
                strcat(out, token);
            else if(type == '*')
            {
                do {
                    sprintf(temp, "*%s", out);
                    strcpy(out, temp);
                } while((type = gettoken()) == '*');
                if(istype(token) >= 0)
                {
                    sprintf(temp, "%s %s", token, out);
                    strcpy(out, temp);
                }
                else
                {
                    sprintf(temp, "(%s)", out);
                    strcpy(out, temp);
                    strcat(out, token);
                }
            }
            else if(type == NAME)
            {
                sprintf(temp, "%s %s", token, out);
                strcpy(out, temp);
            }
            else
                printf("invalid input at %s\n", token);
        }
        printf("%s\n", out);
    }
#else
    /* convert declaration to words */
    while(gettoken() != EOF)        /* 1st token on line */
    {
        strcpy(datatype, token);    /* is the datatype */
        out[0] = '\0';
        dcl();
        if(tokentype != '\n')
            puts("syntax error");
        printf("%s: %s %s\n", name, out, datatype);
    }
#endif

    return 0;
}

void dcl(void)
{
    int ns;

    for(ns = 0; gettoken() == '*'; ) /* count *'s */
        ns++;
    dirdcl();
    while(ns-- > 0)
        strcat(out, " pointer to");
}

void dirdcl(void)
{
    int type;

    if(tokentype == '(')
    {
        dcl();  /* ( dcl ) */
        if(tokentype != ')')
        {
            puts("error: missing )");
            return;
        }
    }
    else if(tokentype == NAME)  /* variable name */
        strcpy(name, token);
    else
        puts("error: expected name or (dcl)");
    while((type = gettoken()) == PARENS || type == BRACKETS || type == '[')
    {
        if(type == PARENS)
            strcat(out, " function returing");
        else if(type == '[')
            puts("error missing ]");
        else
        {
            strcat(out, " array");
            strcat(out, token);
            strcat(out, " of");
        }
    }
}

int gettoken(void)
{
    int c;
    void ungetch(int);
    char* p = token;

    while((c = getch()) == ' ' || c == '\t')
        ;
    if(c == '(')
    {
        if((c = getch()) == ')')
        {
            strcpy(token, "()");
            return tokentype = PARENS;
        }
        else
        {
            ungetch(c);
            return tokentype = '(';
        }
    }
    else if(c == '[')
    {
        for(*p++ = c; (*p++ = c = getch()) != ']' && c != '\n'; ) /* do something with '\n' */
            ;
        *p = '\0';
        if(c == '\n')
        {
            ungetch(c);
            return tokentype = '[';
        }
        return tokentype = BRACKETS;
    }
    else if(isalpha(c))
    {
        for(*p++ = c; isalnum(c = getch()); )
            *p++ = c;
        *p = '\0';
        ungetch(c);
        return tokentype = NAME;
    }
    else
        return tokentype = c;
}

int istype(const char* tp)
{
    int i;
    for(i = TYPECOUNT-1; i >= 0 && strcmp(tp, typelist[i]);)
        i--;
    return i;
}

void ungetch(int c) /* push character back on iput */
{
    if(bufp >= BUFFERSIZE)
        puts("ungetch: too many characters");
    else
        buf[bufp++] = c;
}
