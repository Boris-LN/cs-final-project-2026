#include <stdio.h>
#include <string.h>
#include "inventory.h"

int main(){
    Store store;
    char line[LINE_SIZE];

    store_init(&store);

    while(fgets(line, sizeof line, stdin) != NULL){
        char cmd[32];
        char a[LINE_SIZE], b[LINE_SIZE], c[LINE_SIZE];
        int n1, n2;

        line[strcspn(line, "\r\n")] = '\0';

        if(sscanf(line, "%31s", cmd) != 1){
            continue;
        }
        if(strcmp(cmd, "IMPORT") == 0){
            if (sscanf(line, "%*s %255s", a) == 1){
                cmd_import(&store, a);
            }
        }
        else if(strcmp(cmd, "PRICE") == 0){
            if (sscanf(line, "%*s %15s %d", a, &n1) == 2){
                cmd_price(&store, a, n1);
            }
        }
        else if(strcmp(cmd, "PROMO") == 0){
            if(sscanf(line, "%*s %15s %d %15s %d", a, &n1, b, &n2) == 4){
                cmd_promo(&store, a, n1, b, n2);
            }
        }
        else if (strcmp(cmd, "CART") == 0){
            if (sscanf(line, "%*s %15s", a) == 1){
                cmd_cart(&store, a);
            }
        }
        else if(strcmp(cmd, "ADD") == 0){
            if(sscanf(line, "%*s %15s %15s %d", a, b, &n1) == 3){
                cmd_add(&store, a, b, n1);
            }
        }
        else if(strcmp(cmd, "CHECKOUT") == 0){
            if(sscanf(line, "%*s %15s", a) == 1){
                cmd_checkout(&store, a);
            }
        }
        else if(strcmp(cmd, "QUERY") == 0){
            if (sscanf(line, "%*s %15s", a) == 1){
                cmd_query(&store, a);
            }
        }
        else if(strcmp(cmd, "REPORT") == 0){
            cmd_report(&store);
        }
        else if(strcmp(cmd, "SAVE") == 0){
            if(sscanf(line, "%*s %255s", c) == 1){
                cmd_save(&store, c);
            }
        }
        else if(strcmp(cmd, "LOAD") == 0){
            if(sscanf(line, "%*s %255s", c) == 1){
                cmd_load(&store, c);
            }
        }
        else if(strcmp(cmd, "QUIT") == 0){
            break;
        }
    }

    store_clear(&store);
    printf("BYE\n");
    return 0;
}
