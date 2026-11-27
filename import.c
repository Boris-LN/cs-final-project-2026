#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "inventory.h"

void cmd_import(Store *s, const char *filename){
    FILE *fp = fopen(filename, "r");
    char line[LINE_SIZE];
    int count = 0;

    if(fp == NULL){
        printf("ERR FILE_OPEN\n");
        return;
    }
    while(fgets(line, sizeof line, fp) != NULL){
        char pid[ID_SIZE];
        char name[NAME_SIZE];
        char *sep1;
        char *sep2;
        char *sep3;
        size_t len;
        Product *p;

        line[strcspn(line, "\r\n")] = '\0';
        sep1 = strstr(line, "###");//name
        if(sep1 == NULL){
            continue;
        }
        sep2 = strstr(sep1 + 3, "@@@");//qty
        if(sep2 == NULL){
            continue;
        }
        sep3 = strstr(sep2 + 3, "&&&");//cost
        if(sep3 == NULL){
            continue;
        }

        len = (size_t)(sep1 - line);//pid len
        if(len >= sizeof pid){
            len = sizeof pid - 1;
        }
        memcpy(pid, line, len);
        pid[len] = '\0';

        len = (size_t)(sep2 - (sep1 + 3));
        if(len >= sizeof name){
            len = sizeof name - 1;
        }
        memcpy(name, sep1 + 3, len);
        name[len] = '\0';

        p = product_get_or_create(s, pid, name);
        batch_append(p, s->next_batch_id, atoi(sep2 + 3), atoi(sep3 + 3));
        s->next_batch_id++;
        count++;
    }
    fclose(fp);
    printf("OK IMPORT %d\n", count);
}
