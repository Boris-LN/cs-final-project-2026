//6767
#ifndef INVENTORY_H
#define INVENTORY_H

#define ID_SIZE    16
#define NAME_SIZE  32
#define LINE_SIZE  256
#define NO_PRICE   (-1)

typedef struct Batch {
    int id;
    int qty;
    int unit_cost;
    struct Batch *next;
} Batch;

typedef struct Product {
    char id[ID_SIZE];
    char name[NAME_SIZE];
    int price;
    Batch *head, *tail;//append can directly add
    struct Product *next;
} Product;

typedef struct CartItem {
    char pid[ID_SIZE];
    int qty;
    struct CartItem *next;
} CartItem;

typedef struct Cart {
    char id[ID_SIZE];
    CartItem *items;
    struct Cart *next;
} Cart;

typedef struct {
    int active;
    char a[ID_SIZE];
    int n;
    char b[ID_SIZE];
    int p;
} Promo;

typedef struct {
    Product *products;
    Cart *carts;
    Promo promo;
    int next_batch_id;
    int revenue;
    int cogs;//costs of goods sold
    int gift_cost;
} Store;

void store_init(Store *s);
void store_clear(Store *s);
Product *product_find(const Store *s, const char *pid);
Product *product_get_or_create(Store *s, const char *pid, const char *name);
void cmd_price(Store *s, const char *pid, int price);
void cmd_promo(Store *s, const char *a, int n, const char *b, int p);

Batch *batch_append(Product *p, int id, int qty, int unit_cost);
void batch_pop_front(Product *p);
void batch_free_all(Product *p);
int product_stock(const Product *p);
int product_value(const Product *p);
int batch_take(Product *p, int qty);

void cmd_import(Store *s, const char *filename);

Cart *cart_find(const Store *s, const char *cid);
void cmd_cart(Store *s, const char *cid);
void cmd_add(Store *s, const char *cid, const char *pid, int qty);
int cart_item_qty(const Cart *c, const char *pid);
void cart_close(Store *s, Cart *c);
void cart_close_all(Store *s);

void cmd_checkout(Store *s, const char *cid);

void cmd_query(const Store *s, const char *pid);
void cmd_report(const Store *s);

void cmd_save(const Store *s, const char *filename);
void cmd_load(Store *s, const char *filename);

#endif
