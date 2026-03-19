#include <stdio.h>

int clan(int n);

int main()
{
    int n;

    do
    {
        printf("n=");
        scanf("%d", &n);
    } while (n < 1);

    printf("n-ti clan -> %d\n", clan(n));

    return 0;
}

int clan(int n)
{
    if (n < 4)
        return n;
    else 
        return clan(n-1) + clan(n-2) + clan(n-3);
}