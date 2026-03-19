#include <stdio.h>
#define MAX 100

void saberi(double *vektor_a, double *vektor_b, double *vektor_rez, int n);

int main() 
{
    int n;
    double vektor_a[MAX];
    double vektor_b[MAX];
    double vektor_c[MAX] = {0};

    do
    {
        printf("n=");
        scanf("%d", &n);
    } while (n < 0);

    for (int i = 0; i < n; i++)
    {
        printf("vektor_a[%d]=", i);
        scanf("%lf", &vektor_a[i]);

        printf("vektor_b[%d]=", i);
        scanf("%lf", &vektor_b[i]);
    }

    saberi(vektor_a, vektor_b, vektor_c, n);

    for (int i = 0; i < n; i++)
    {
        printf("vektor_rez[%d] = %lf\n", i, vektor_c[i]);
    }
    
    return 0;
}

void saberi(double *vektor_a, double *vektor_b, double *vektor_rez, int n)
{
    if(n==0)
        vektor_rez[n] = vektor_a[n]+ vektor_b[n];
    else 
    {
        vektor_rez[n] = vektor_a[n]+ vektor_b[n];
        saberi(vektor_a, vektor_b, vektor_rez, n - 1);
    }
}