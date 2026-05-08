    /*
    * L7_1.c
    */
    #include <stdio.h>
    #include <stdlib.h>
    #include <string.h>

    typedef struct Node 
    {
        void *data; 
        struct Node *prev, *next;
    } NODE;

    void add(NODE **phead, NODE **ptail, void *data, int (*cmp)(const void *, const void *));
    void delete(NODE **phead, NODE **ptail, void *data, int (*cmp)(const void *, const void *));
    NODE* search(NODE *head, NODE *tail, const void *data, int (*cmp)(const void *, const void *));
    void write(NODE *head, void (*write_one)(const void *));
    void write_str(const void *data);
    void delete_list(NODE **phead, NODE **ptail);
    int cmp_s(const void *a, const void *b);

    int main(int argc, char **argv) 
    {
        NODE *phead = NULL, *ptail = NULL;

        add(&phead, &ptail, "ponedjeljak", &cmp_s);
        add(&phead, &ptail, "utorak", &cmp_s);
        add(&phead, &ptail, "srijeda", &cmp_s);
        add(&phead, &ptail, "cetvrtak", &cmp_s);
        add(&phead, &ptail, "petak", &cmp_s);
        add(&phead, &ptail, "subota", &cmp_s);

        write(phead, write_str);

        printf("string se nalazi na %p\n", search(phead, ptail, "subota", &cmp_s));

        printf("\n");
        delete(&phead, &ptail, "subota", &cmp_s);

        write(phead, write_str);

        return 0;
    }

    void add(NODE **phead, NODE **ptail, void *data, int (*cmp)(const void *, const void *))
    {
        NODE *p, *q, *novi = malloc(sizeof(NODE));

        if (novi == NULL)
            return;
        
        novi->data = data;
        novi->prev = 0; 
        novi->next = 0;

        p = *phead;
        q = *ptail;
        
        if (*phead == NULL)
            *phead = *ptail = novi;
        else if (cmp(novi->data, p->data) <= 0)
        {
            novi->next = *phead;
            (*phead)->prev = novi;
            *phead = novi;
        } else if (cmp(novi->data, q->data) > 0)
        {
            novi->prev = *ptail;
            (*ptail)->next = novi;
            *ptail = novi;
        } else 
        {
            while (p->next != NULL && cmp(novi->data, p->next->data) > 0)
                p = p->next;

            novi->next = p->next;
            if (p->next != NULL)
                p->next->prev = novi;
            
            p->next = novi;
            novi->prev = p;
        }
    }

    void delete(NODE **phead, NODE **ptail, void *data, int (*cmp)(const void *, const void *))
    {
        NODE *p;
        p = *phead;

        if (*phead == NULL)
            return;
        
        while (p->next != NULL && cmp(data, p->data) != 0)
            p = p->next;
        
        if (p != NULL && cmp(data, p->data) == 0)
        {
            if (p->next != NULL)
                p->next->prev = p->prev;
            else *ptail = p->prev;
            
            if (p->prev != NULL)
                p->prev->next = p->next;
            else *phead = p->next;

            free(p);
        } else
        {
            printf("Podatak nije pronadjen\n");
            return;
        }
    }

    NODE* search(NODE *head, NODE *tail, const void *data, int (*cmp)(const void *, const void *))
    {
        if (head == NULL)
            return NULL;
        while (cmp(data, head->data) > 0 && cmp(data, tail->data) < 0)
        {
            head = head->next;
            tail = tail->prev;
        }
        return cmp(data, head->data) == 0 ? head : (cmp(data, tail->data) == 0 ? tail : 0);
    }

    void write(NODE *head, void (*write_one)(const void *))
    {
        while (head != NULL)
        {
            write_one(head->data);
            head = head->next;
        }
    }

    void write_str(const void *data)
    {
        const char *str = (const char*) data;
        printf("%s\n", str);
    }

    void delete_list(NODE **phead, NODE **ptail)
    {
        NODE *temp;

        if(*phead == NULL)
            return;
        
        while (*phead != NULL)
        {
            temp = *phead;
            *phead = (*phead)->next;

            free(temp);
        }
        *ptail = NULL;
    }

    int cmp_s(const void *a, const void *b)
    {
        return strcmp((const char*)a, (const char*)b);
    }