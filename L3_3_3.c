#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void spoji_saberi(int argc, char *argv[], char* (*dodaj)(char*, char*), int (*saberi)(int, int));
char* dodaj(char*, char*);
int saberi(int suma, int n);

int main(int argc, char **argv) 
{
    spoji_saberi(argc, argv, &dodaj, &saberi);

    return 0;
}

void spoji_saberi(int argc, char *argv[], char* (*dodaj)(char*, char*), int (*saberi)(int, int))
{
    char *str = NULL;
    int suma = 0;

    for (int i = 1; i < argc; i++)
    {
        if (i < argc && !strcmp(argv[i], "-s"))
        {
            i++;
            while(i < argc && strcmp(argv[i], "-b"))
            {   
                str = (*dodaj)(str, argv[i]);
                i++;
            }
            i--;
        } else if (i < argc && !strcmp(argv[i], "-b"))
        {
            i++;
            while(i < argc && strcmp(argv[i], "-s") != 0)
                suma = (*saberi)(suma, atoi(argv[i++]));
            i--;
        }
    }

    if(str) 
    {
        printf("String je \'%s\'. ", str);
        free(str);
    } 
    
    if (suma)
        printf("Suma brojeva je %d. ", suma);
    
}

char* dodaj(char* s1, char* s2)
{
    if (s1 != NULL)
    {
        char *temp = realloc(s1, strlen(s1) + strlen(s2) + 1);
        if (!temp) return NULL;
        s1 = temp;

        strcat(s1, s2);
    }
    else
    {
        s1 = malloc(strlen(s2) + 1);
        if (!s1) return NULL;

        strcpy(s1, s2);
    }

    return s1;
}

int saberi(int suma, int n)
{
    return suma + n;
}