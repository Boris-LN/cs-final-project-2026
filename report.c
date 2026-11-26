#include <stdio.h>
#include "inventory.h"

void cmd_query(const Store *s, const char *pid){
    Product *p = product_find(s, pid);
    Batch *b;

    if(p == NULL){
        printf("ERR NO_PRODUCT\n");
        return;
    }
    printf("QUERY %s %s price=", p->id, p->name);
    if(p->price == NO_PRICE){
        printf("none");
    }
    else{
        printf("%d", p->price);
    }
    printf(" stock=%d\n", product_stock(p));
    for(b = p->head; b != NULL; b = b->next){
        printf("  #%d qty=%d cost=%d\n", b->id, b->qty, b->unit_cost);
    }
}

void cmd_report(const Store *s){
    Product *p;

    printf("REPORT\n");
    for(p = s->products; p != NULL; p = p->next){
        int stock = product_stock(p);
        if(stock > 0){
            printf("  %s stock=%d value=%d\n", p->id, stock, product_value(p));
        }
    }
    printf("REVENUE %d\n", s->revenue);
    printf("COGS %d\n", s->cogs);
    printf("GIFTCOST %d\n", s->gift_cost);
    printf("PROFIT %d\n", s->revenue - s->cogs - s->gift_cost);
}
