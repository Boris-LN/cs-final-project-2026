#include <stdio.h>
#include <string.h>
#include "inventory.h"

static int read_line(FILE *fp, char *line, size_t size){
    if(fgets(line, (int)size, fp) == NULL){
        return 0;
    }
    line[strcspn(line, "\r\n")] = '\0';
    return 1;
}

void cmd_save(const Store *s, const char *filename){
    FILE *fp = fopen(filename, "w");
    const Product *p;
    const Batch *b;
    int products = 0;
    int batches = 0;

    if(fp == NULL){
        printf("ERR FILE_OPEN\n");
        return;
    }
    for(p = s->products; p != NULL; p = p->next){
        products++;
        for(b = p->head; b != NULL; b = b->next){
            batches++;
        }
    }
    fprintf(fp, "NEXT_BATCH %d\n", s->next_batch_id);
    fprintf(fp, "PRODUCTS %d\n", products);
    for(p = s->products; p != NULL; p = p->next){
        fprintf(fp, "%s %d\n%s\n", p->id, p->price, p->name);
    }
    if(s->promo.active){
        fprintf(fp, "PROMO 1\n%s %d %s %d\n", s->promo.a, s->promo.n, s->promo.b, s->promo.p);
    }
    else{
        fprintf(fp, "PROMO 0\n");
    }
    fprintf(fp, "TOTALS %d %d %d\n", s->revenue, s->cogs, s->gift_cost);
    fprintf(fp, "BATCHES %d\n", batches);
    for(p = s->products; p != NULL; p = p->next){
        for(b = p->head; b != NULL; b = b->next){
            fprintf(fp, "%s %d %d %d\n", p->id, b->id, b->qty, b->unit_cost);
        }
    }
    fclose(fp);
    printf("OK SAVE\n");
}

void cmd_load(Store *s, const char *filename){
    FILE *fp = fopen(filename, "r");
    char line[LINE_SIZE];
    char pid[ID_SIZE];
    char name[LINE_SIZE];
    int count;
    int i;
    int price;
    int batch_id;
    int qty;
    int unit_cost;
    Product *p;

    if(fp == NULL){
        printf("ERR FILE_OPEN\n");
        return;
    }
    store_clear(s);

    read_line(fp, line, sizeof line);
    sscanf(line, "NEXT_BATCH %d", &s->next_batch_id);

    read_line(fp, line, sizeof line);
    count = 0;
    sscanf(line, "PRODUCTS %d", &count);
    for(i = 0; i < count; i++){
        read_line(fp, line, sizeof line);
        sscanf(line, "%15s %d", pid, &price);
        read_line(fp, name, sizeof name);
        p = product_get_or_create(s, pid, name);
        p->price = price;
    }

    read_line(fp, line, sizeof line);
    count = 0;
    sscanf(line, "PROMO %d", &count);
    if(count == 1){
        read_line(fp, line, sizeof line);
        sscanf(line, "%15s %d %15s %d", s->promo.a, &s->promo.n, s->promo.b, &s->promo.p);
        s->promo.active = 1;
    }

    read_line(fp, line, sizeof line);
    sscanf(line, "TOTALS %d %d %d", &s->revenue, &s->cogs, &s->gift_cost);

    read_line(fp, line, sizeof line);
    count = 0;
    sscanf(line, "BATCHES %d", &count);
    for(i = 0; i < count; i++){
        read_line(fp, line, sizeof line);
        sscanf(line, "%15s %d %d %d", pid, &batch_id, &qty, &unit_cost);
        p = product_find(s, pid);
        if(p != NULL){
            batch_append(p, batch_id, qty, unit_cost);
        }
    }
    fclose(fp);
    printf("OK LOAD\n");
}
