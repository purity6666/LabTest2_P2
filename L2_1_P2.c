#include <stdio.h>
#define MAX 100

int suma(int *niz, int n);

int main()
{
    int n;
    int brojevi[MAX];

    do
    {
        printf("n=");
        scanf("%d", &n);
    } while (n < 0 || n > 99);
    
    for (int i = 0; i < n; i++)
    {
        printf("brojevi[%d]=", i);
        scanf("%d", &brojevi[i]);
    }
    

    printf("%d\n",suma(brojevi, n));
    return 0;
}

int suma(int *niz, int n)
{   
    return (n > 0) ? niz[n] + suma(niz, n - 1) : niz[n];
}