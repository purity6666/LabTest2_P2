#include <stdio.h>
#include <stdlib.h>

void serija(int *niz, int n, int (*s)(int), int **pocetak, int *duzina);
int parni(int n);
int pozitivni(int n);

int main() 
{
    int n;
    int *niz;
    int *pocetak;
    int duzina = 0;

    do
    {
        printf("n=");
        scanf("%d", &n);
    } while (n < 1);
    
    niz = calloc(n, sizeof(int));

    if (niz == NULL)
        return 1;
    
    for (int i = 0; i < n; i++)
    {
        printf("n[%d]=", i);
        scanf("%d", &niz[i]);
    }

    pocetak = niz;

    serija(niz, n, &parni, &pocetak, &duzina);

    for (int i = 0; i < duzina; i++)
        printf("Parni %d: %d\n", i + 1, pocetak[i]);

    duzina = 0;

    serija(niz, n, &pozitivni, &pocetak, &duzina);

    for (int i = 0; i < duzina; i++)
        printf("Pozitivni %d: %d\n", i + 1, pocetak[i]);
    
    free(niz);
    return 0;
}

void serija(int *niz, int n, int (*s)(int), int **pocetak, int *duzina)
{
   int *temp_pocetak;
   int temp_duzina = 0;

    for (int i = 0; i < n; i++)
    {
        if((*s)(niz[i]))
        {
            temp_pocetak = &niz[i];
            temp_duzina++;

            if(i == n - 1)
            {
                *pocetak = temp_pocetak - temp_duzina + 1;
                *duzina = temp_duzina;
            }

        } else if (temp_duzina > *duzina)
        {
            *pocetak = temp_pocetak - temp_duzina + 1;
            *duzina = temp_duzina;
            temp_duzina = 0;
            
        } else temp_duzina = 0;
    }
}

int parni(int n)
{
    if(n % 2 == 0)
        return 1;
    else
        return 0;
}

int pozitivni(int n)
{
    if (n > 0)
        return 1;
    else 
        return 0;
}