#include <stdio.h>

int suma_cifara(int b);

int main()
{
    int b;

    do
    {
        printf("n=");
        scanf("%d", &b);
    } while (b < 0);


    printf("%d\n",suma_cifara(b));
    return 0;
}

int suma_cifara(int b)
{   
    return (b > 10) ? b % 10 + suma_cifara(b/10) : b;
}