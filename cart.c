#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "inventory.h"

Cart *cart_find(const Store *s, const char *cid){
    Cart *c;

    for(c = s->carts; c != NULL; c = c->next){
        if(strcmp(c->id, cid) == 0){
            return c;
        }
    }
    return NULL;
}

void cmd_cart(Store *s, const char *cid){//add
    Cart *c = malloc(sizeof *c);

    if(c == NULL){
        exit(1);
    }
    snprintf(c->id, sizeof c->id, "%s", cid);
    c->items = NULL;
    c->next = s->carts;
    s->carts = c;
    printf("OK CART %s\n", cid);
}

void cmd_add(Store *s, const char *cid, const char *pid, int qty){
    Cart *c = cart_find(s, cid);
    CartItem *prev = NULL;
    CartItem *cur;
    CartItem *item;

    if(c == NULL){
        printf("ERR NO_CART\n");
        return;
    }
    if(product_find(s, pid) == NULL){
        printf("ERR NO_PRODUCT\n");
        return;
    }
    cur = c->items;
    while(cur != NULL && strcmp(cur->pid, pid) < 0){
        prev = cur;
        cur = cur->next;
    }
    if(cur != NULL && strcmp(cur->pid, pid) == 0){
        item = cur;
        item->qty += qty;
    }
    else{//product not in cart
        item = malloc(sizeof *item);
        if(item == NULL){
            exit(1);
        }
        snprintf(item->pid, sizeof item->pid, "%s", pid);
        item->qty = qty;
        item->next = cur;//id small to big
        if(prev == NULL){
            c->items = item;
        }
        else{
            prev->next = item;
        }
    }
    printf("OK ADD %s %s %d\n", cid, pid, item->qty);
}

int cart_item_qty(const Cart *c, const char *pid){
    const CartItem *item;

    for(item = c->items; item != NULL; item = item->next){
        if(strcmp(item->pid, pid) == 0){
            return item->qty;
        }
    }
    return 0;
}

void cart_close(Store *s, Cart *c){
    CartItem *item;

    Cart *prev = NULL;
    Cart *cur = s->carts;
    while(cur != NULL && cur != c){
        prev = cur;
        cur = cur->next;
    }
    if(prev == NULL){ //when c = carts head
        s->carts = c->next;
    }
    else{
        prev->next = c->next;
    }
    item = c->items;
    while(item != NULL){
        CartItem *next = item->next;
        free(item);
        item = next;
    }
    free(c);
}

void cart_close_all(Store *s){
    while(s->carts != NULL){
        cart_close(s, s->carts);
    }
}
