#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>

char* formiraj(int n, ...);

int main() 
{
    char *string = formiraj(5, -13, 24, 32, 31, 0);

    printf("%s\n", string);

    free(string);
    return 0;
}

char* formiraj(int n, ...)
{
    char *string = NULL;
    va_list argumenti;

    va_start(argumenti, n);
    for (int i = 0; i < n; i++)
    {
        int temp1 = va_arg(argumenti, int);
        int temp2 = temp1;
        char *temp_str, next[12];
        int brojac = 0;
        int len = (string) ? strlen(string) : 0;

        if(temp1 == 0) brojac = 1;
        if(temp1 < 0) brojac++;

        while (temp1)
        {
            brojac++;
            temp1 /= 10;
        }

        temp_str = calloc(len + brojac + 1, sizeof(char));

        if(temp_str == NULL)
        {
            va_end(argumenti);
            return NULL;
        }

        sprintf(next, "%d", temp2);
        if (string != NULL)
        {
            strcpy(temp_str, string);
            free(string);
        }
            
        strcat(temp_str, next);
        string = temp_str;
    }

    va_end(argumenti);

    return string;
}