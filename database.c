#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "database.h"

#define BUF 256

// Ensure all necessary files exist
void ensure_files_exist() {
    FILE *f;
    f = fopen("admin.txt","a"); if(f) fclose(f);
    f = fopen("restaurants.txt","a"); if(f) fclose(f);
    f = fopen("orders.txt","a"); if(f) fclose(f);
    f = fopen("history.txt","a"); if(f) fclose(f);
    f = fopen("deliveryboys.txt","a"); if(f) fclose(f);
}

// Add restaurant (creates restaurants.txt entry and an empty restaurant foods file)
// returns 1 on success, 0 if duplicate or error
int add_restaurant(const char *restaurant) {
    // check duplicate
    FILE *f = fopen("restaurants.txt","r");
    if (f) {
        char tmp[100];
        while (fscanf(f, "%s", tmp) == 1) {
            if (strcmp(tmp, restaurant) == 0) { fclose(f); return 0; }
        }
        fclose(f);
    }
    f = fopen("restaurants.txt","a");
    if (!f) return 0;
    fprintf(f, "%s\n", restaurant);
    fclose(f);

    // create foods file for this restaurant
    char fname[200];
    snprintf(fname, sizeof(fname), "%s_foods.txt", restaurant);
    FILE *ff = fopen(fname, "a");
    if (ff) fclose(ff);

    return 1;
}

// Print restaurants, return count
int list_restaurants() {
    FILE *f = fopen("restaurants.txt","r");
    if (!f) { printf("No restaurants found.\n"); return 0; }
    char line[BUF];
    int idx = 0;
    while (fscanf(f, "%s", line) == 1) {
        idx++;
        printf("%d. %s\n", idx, line);
    }
    fclose(f);
    if (idx == 0) printf("No restaurants added yet.\n");
    return idx;
}

// Add food to restaurant file. Returns 1 on success, 0 on error.
int add_food_to_restaurant(const char *restaurant, const char *food, int price) {
    // verify restaurant exists
    FILE *r = fopen("restaurants.txt","r");
    int exists = 0;
    if (r) {
        char tmp[100];
        while (fscanf(r, "%s", tmp) == 1) if (strcmp(tmp, restaurant) == 0) { exists = 1; break; }
        fclose(r);
    }
    if (!exists) return 0;

    char fname[200];
    snprintf(fname, sizeof(fname), "%s_foods.txt", restaurant);
    FILE *f = fopen(fname,"a");
    if (!f) return 0;
    // store as: FoodName Price
    fprintf(f, "%s %d\n", food, price);
    fclose(f);
    return 1;
}

// List foods of restaurant. Returns count.
int list_foods_of_restaurant(const char *restaurant) {
    char fname[200];
    snprintf(fname, sizeof(fname), "%s_foods.txt", restaurant);
    FILE *f = fopen(fname, "r");
    if (!f) { printf("No foods found for %s.\n", restaurant); return 0; }
    char food[100]; int price; int idx = 0;
    while (fscanf(f, "%s %d", food, &price) == 2) {
        idx++;
        printf("%d. %s - %d Taka\n", idx, food, price);
    }
    fclose(f);
    if (idx == 0) printf("No foods under %s.\n", restaurant);
    return idx;
}

// Find restaurants offering a given food name. Fill results array (max_results).
// Returns number of matching restaurants.
int find_restaurants_offering(const char *food, char results[][100], int max_results) {
    FILE *r = fopen("restaurants.txt","r");
    if (!r) return 0;
    char rest[100], fname[200];
    int count = 0;
    while (fscanf(r, "%s", rest) == 1) {
        snprintf(fname, sizeof(fname), "%s_foods.txt", rest);
        FILE *f = fopen(fname, "r");
        if (!f) continue;
        char fname_item[100]; int price;
        while (fscanf(f, "%s %d", fname_item, &price) == 2) {
            if (strcmp(fname_item, food) == 0) {
                if (count < max_results) strncpy(results[count], rest, 100);
                count++;
                break; // restaurant listed once only
            }
        }
        fclose(f);
    }
    fclose(r);
    return count;
}

// Delivery boys
int add_delivery_boy(const char *name) {
    // prevent duplicate
    FILE *f = fopen("deliveryboys.txt","r");
    if (f) {
        char tmp[100];
        while (fscanf(f, "%s", tmp) == 1) if (strcmp(tmp, name) == 0) { fclose(f); return 0; }
        fclose(f);
    }
    f = fopen("deliveryboys.txt","a");
    if (!f) return 0;
    fprintf(f, "%s\n", name);
    fclose(f);
    return 1;
}

int list_delivery_boys() {
    FILE *f = fopen("deliveryboys.txt","r");
    if (!f) { printf("No delivery boys found.\n"); return 0; }
    char tmp[100]; int idx = 0;
    while (fscanf(f, "%s", tmp) == 1) {
        idx++;
        printf("%d. %s\n", idx, tmp);
    }
    fclose(f);
    if (idx == 0) printf("No delivery boys added yet.\n");
    return idx;
}

// Orders: next order id
int next_order_id() {
    int maxid = 0;
    FILE *f = fopen("orders.txt","r");
    if (f) {
        int id; char line[BUF];
        while (fgets(line, sizeof(line), f)) {
            if (sscanf(line, "%d", &id) == 1) if (id > maxid) maxid = id;
        }
        fclose(f);
    }
    f = fopen("history.txt", "r");
    if (f) {
        int id; char line[BUF];
        while (fgets(line, sizeof(line), f)) {
            if (sscanf(line, "%d", &id) == 1) if (id > maxid) maxid = id;
        }
        fclose(f);
    }
    return maxid + 1;
}

// Place order: returns order id on success, 0 on failure
int place_order(const char *username, const char *restaurant, const char *food, int qty) {
    int id = next_order_id();
    FILE *f = fopen("orders.txt","a");
    if (!f) return 0;
    // format: id username restaurant food qty status deliveryboy
    fprintf(f, "%d %s %s %s %d Pending None\n", id, username, restaurant, food, qty);
    fclose(f);
    return id;
}

// List pending orders
int list_pending_orders() {
    FILE *f = fopen("orders.txt","r");
    if (!f) { printf("No pending orders.\n"); return 0; }
    char line[BUF]; int found = 0;
    while (fgets(line, sizeof(line), f)) {
        printf("%s", line);
        found++;
    }
    fclose(f);
    if (!found) printf("No pending orders.\n");
    return found;
}

// Process order:
// action: 1=deliver (move to history with Delivered), 2=cancel (move to history with Cancelled),
// 3=assign delivery boy (delivery_boy non-null)
int process_order_by_id(int order_id, int action, const char *delivery_boy) {
    FILE *f = fopen("orders.txt","r");
    if (!f) return 0;
    FILE *tmp = fopen("orders_tmp.txt","w");
    if (!tmp) { fclose(f); return 0; }
    char line[BUF];
    int found = 0;
    while (fgets(line, sizeof(line), f)) {
        int id; char username[100], rest[100], food[100], status[100], delboy[100]; int qty;
        if (sscanf(line, "%d %s %s %s %d %s %s", &id, username, rest, food, &qty, status, delboy) >= 6) {
            if (id == order_id) {
                found = 1;
                if (action == 1) {
                    // mark delivered and move to history
                    FILE *h = fopen("history.txt","a");
                    if (h) { fprintf(h, "%d %s %s %s %d Delivered %s\n", id, username, rest, food, qty, delboy); fclose(h); }
                    // do not write to tmp (removes from orders)
                } else if (action == 2) {
                    FILE *h = fopen("history.txt","a");
                    if (h) { fprintf(h, "%d %s %s %s %d Cancelled %s\n", id, username, rest, food, qty, delboy); fclose(h); }
                    // removed from orders
                } else if (action == 3) {
                    // assign delivery boy: update delboy field and keep in orders
                    fprintf(tmp, "%d %s %s %s %d %s %s\n", id, username, rest, food, qty, status, delivery_boy?delivery_boy:"None");
                }
            } else {
                fputs(line, tmp);
            }
        } else {
            fputs(line, tmp);
        }
    }
    fclose(f);
    fclose(tmp);
    remove("orders.txt");
    rename("orders_tmp.txt","orders.txt");
    return found;
}

// List history
int list_history() {
    FILE *f = fopen("history.txt","r");
    if (!f) { printf("No history found.\n"); return 0; }
    char line[BUF]; int found = 0;
    while (fgets(line, sizeof(line), f)) {
        printf("%s", line);
        found++;
    }
    fclose(f);
    if (!found) printf("No history entries.\n");
    return found;
}