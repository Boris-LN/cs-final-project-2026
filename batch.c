//batch order
#include <stdlib.h>
#include "inventory.h"

Batch *batch_append(Product *p, int id, int qty, int unit_cost){
    Batch *b = malloc(sizeof *b);
    if(b == NULL){
        exit(1);
    }
    b->id = id;
    b->qty = qty;
    b->unit_cost = unit_cost;
    b->next = NULL;
    if(p->tail == NULL){
        p->head = b;
    }
    else{
        p->tail->next = b;
    }
    p->tail = b;
    return b;
}

void batch_pop_front(Product *p){//free first after use
    Batch *b = p->head;

    if(b == NULL){
        return;
    }
    p->head = b->next;
    if(p->head == NULL){
        p->tail = NULL;
    }
    free(b);
}

void batch_free_all(Product *p){
    while(p->head != NULL){
        batch_pop_front(p);
    }
}

int product_stock(const Product *p){//how many stoc remain
    int total = 0;
    const Batch *b;

    for(b = p->head; b != NULL; b = b->next){
        total += b->qty;
    }
    return total;
}

int product_value(const Product *p){//stock*cost
    int total = 0;
    const Batch *b;

    for(b = p->head; b != NULL; b = b->next){
        total += b->qty * b->unit_cost;
    }
    return total;
}

int batch_take(Product *p, int qty){//take from old batch
    int cost = 0;

    while(qty > 0 && p->head != NULL){
        Batch *b = p->head;
        int take = b->qty < qty ? b->qty : qty;//use smaller

        cost += take * b->unit_cost;
        b->qty -= take;
        qty -= take;
        if(b->qty == 0){
            batch_pop_front(p);
        }
    }
    return cost;
}
