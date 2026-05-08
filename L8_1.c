/*
* L8_1.c
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <time.h>
#define STR_MAX 25

typedef struct Proces
{
    char *naziv;
    int vrijeme_izvrsavanja;
} PROCES;

typedef struct Cvor 
{ 
    PROCES proces; 
    struct Cvor *sljedeci; 
} CVOR;

void dodaj(CVOR **pf, CVOR **pr, PROCES *p);
int brisi(CVOR **que_front, CVOR **que_rear, PROCES *pr);
void pisi(CVOR *que_front);

int main(int argc, char *argv[])
{
    int n;
    char temp[10] = {0};
    CVOR *qf = NULL, *qr = NULL, *temp_cvor;
    PROCES p;

    printf("broj_procesa=");
    scanf("%d", &n);
    srand(time(NULL));

    for (int i = 0; i < n; i++)
    {
        p.naziv = calloc(1, STR_MAX + 1);

        if (p.naziv == NULL)
            break;
        
        sprintf(p.naziv, "proces%d", i + 1);
        p.vrijeme_izvrsavanja = rand() % 5 + 1;

        dodaj(&qf, &qr, &p);
    }

    temp_cvor = qf;

    while (temp_cvor)
    {

        printf("naziv_procesa: %s; vrijeme_izvrsavanja: %ds\n",
            temp_cvor->proces.naziv,
            temp_cvor->proces.vrijeme_izvrsavanja);

        temp_cvor = temp_cvor->sljedeci;
    }

    printf("\n");
    printf("Pisi START\n");

    scanf("%9s", temp);

    if(!strcmp(temp, "START"))
        pisi(qf);
    
    while (qf)
        brisi(&qf, &qr, &qf->proces);
    

    return 0;
}


void dodaj(CVOR **que_front, CVOR **que_rear, PROCES *p) 
{
    CVOR *novi = (CVOR *)malloc(sizeof(CVOR));

    if(novi == NULL)
        return;

    novi->proces = *p;
    novi->sljedeci = 0;

    if (*que_front == 0) 
        *que_front = *que_rear = novi;
    else {
        (*que_rear)->sljedeci = novi;
        *que_rear = novi;
    }
}

int brisi(CVOR **que_front, CVOR **que_rear, PROCES *pr) 
{
    if (*que_front == 0) 
        return 0;

    CVOR *p = *que_front;
    *pr = p->proces;

    if (*que_front == *que_rear) 
        *que_front = *que_rear = 0;
    else *que_front = p->sljedeci;

    free(p->proces.naziv);
    free(p);
    return 1;
}

void pisi(CVOR *que_front)
{
    if (que_front == NULL) 
        return;
    
    while (que_front)
    {
        sleep(que_front->proces.vrijeme_izvrsavanja);

        printf("naziv_procesa: %s; vrijeme_izvrsavanja: %ds\n",
            que_front->proces.naziv,
            que_front->proces.vrijeme_izvrsavanja);

        que_front = que_front->sljedeci;
    }
    
}