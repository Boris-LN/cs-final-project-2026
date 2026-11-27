//store create, delete, product
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "inventory.h"

void store_init(Store *s){//main.c store_clear
    s->products = NULL;
    s->carts = NULL;
    s->promo.active = 0;
    s->promo.a[0] = '\0';
    s->promo.n = 0;
    s->promo.b[0] = '\0';
    s->promo.p = 0;
    s->next_batch_id = 1;
    s->revenue = 0;
    s->cogs = 0;
    s->gift_cost = 0;
}

void store_clear(Store *s){//free all memory and call init | main.c(quit), cmd_load
    Product *p = s->products;

    cart_close_all(s);
    while(p != NULL){
        Product *next = p->next;
        batch_free_all(p);
        free(p);
        p = next;
    }
    store_init(s);
}

Product *product_find(const Store *s, const char *pid){
    //find by id, return if reached larger id(id is arranged
    Product *p = s->products;

    while(p != NULL){
        int cmp = strcmp(p->id, pid);
        if(cmp == 0){
            return p;
        }
        if(cmp > 0){
            return NULL;
        }
        p = p->next;
    }
    return NULL;
}
Product *product_get_or_create(Store *s, const char *pid, const char *name){
    //find id, create one if no | import, load
    Product *prev = NULL;
    Product *cur = s->products;
    Product *p;

    while(cur != NULL && strcmp(cur->id, pid) < 0){
        prev = cur;
        cur = cur->next;
    }
    if(cur != NULL && strcmp(cur->id, pid) == 0){
        return cur;
    }
    p = malloc(sizeof *p);
    if(p == NULL){
        exit(1);
    }
    snprintf(p->id, sizeof p->id, "%s", pid);
    snprintf(p->name, sizeof p->name, "%s", name);
    p->price = NO_PRICE;
    p->head = NULL;
    p->tail = NULL;
    p->next = cur;
    if(prev == NULL){
        s->products = p;
    }
    else{
        prev->next = p;
    }
    return p;
}

void cmd_price(Store *s, const char *pid, int price){
    //upadte price
    Product *p = product_find(s, pid);

    if(p == NULL){
        printf("ERR NO_PRODUCT\n");
        return;
    }
    p->price = price;
    printf("OK PRICE %s %d\n", pid, price);
}

void cmd_promo(Store *s, const char *a, int n, const char *b, int p){
    //store and marked promo
    s->promo.active = 1;
    snprintf(s->promo.a, sizeof s->promo.a, "%s", a);
    s->promo.n = n;
    snprintf(s->promo.b, sizeof s->promo.b, "%s", b);
    s->promo.p = p;
    printf("OK PROMO\n");
}
