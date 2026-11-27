#include <stdio.h>
#include <string.h>
#include "inventory.h"

static Product *pick_gift(const Store *s){//only here
    Product *best = NULL;
    Product *p;

    for(p = s->products; p != NULL; p = p->next){
        if(p->price == NO_PRICE || p->head == NULL){//p->head is oldest batch
            continue;
        }
        if(best == NULL || p->price - p->head->unit_cost < best->price - best->head->unit_cost){
            best = p;
        }
    }
    return best;
}

void cmd_checkout(Store *s, const char *cid){
    Cart *c = cart_find(s, cid);
    CartItem *item;
    Product *p;
    int promo_on;
    int total = 0;
    int cost = 0;
    int gift_total = 0;
    int gifts;
    int given = 0;
    int i;

    if(c == NULL){
        printf("ERR NO_CART\n");
        return;
    }

    for(item = c->items; item != NULL; item = item->next){
        p = product_find(s, item->pid);
        if(p == NULL || p->price == NO_PRICE){
            printf("ERR NO_PRICE\n");
            cart_close(s, c);
            return;
        }
        if(product_stock(p) < item->qty){
            printf("ERR INSUFFICIENT %s\n", item->pid);
            cart_close(s, c);
            return;
        }
    }

    promo_on = s->promo.active && cart_item_qty(c, s->promo.a) >= s->promo.n;

    printf("RECEIPT %s\n", cid);
    for(item = c->items; item != NULL; item = item->next){
        int percent = 100;
        int subtotal;

        p = product_find(s, item->pid);
        if(promo_on && strcmp(item->pid, s->promo.b) == 0){
            percent = s->promo.p;
        }
        subtotal = (p->price * item->qty * percent + 50) / 100;
        cost += batch_take(p, item->qty);
        total += subtotal;
        if(percent != 100){
            printf("  %s x%d @%d *%d%% = %d\n", item->pid, item->qty, p->price, percent, subtotal);
        }
        else{
            printf("  %s x%d @%d = %d\n", item->pid, item->qty, p->price, subtotal);
        }
    }
    printf("TOTAL %d\n", total);
    printf("COST %d\n", cost);

    gifts = total / 1000;//how many
    for(i = 0; i < gifts; i++){
        int unit_cost;

        p = pick_gift(s);
        if(p == NULL){
            break;
        }
        unit_cost = p->head->unit_cost;
        batch_take(p, 1);
        gift_total += unit_cost;
        given++;
        printf("GIFT %s @%d\n", p->id, unit_cost);
    }
    if(given == 0){
        printf("GIFT none\n");
    }
    if(given < gifts){
        printf("GIFT_SHORT %d\n", gifts - given);
    }
    printf("PROFIT %d\n", total - cost - gift_total);

    s->revenue += total;
    s->cogs += cost;
    s->gift_cost += gift_total;
    cart_close(s, c);
}
