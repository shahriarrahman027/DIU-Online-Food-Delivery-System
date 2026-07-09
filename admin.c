#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "admin.h"
#include "database.h"

#define MAXC 100

// simple admin signup (one admin only)
void admin_signup() {
    if (admin_exists()) {
        printf("Admin account already exists. Please login.\n");
        return;
    }
    char user[100], pass[100];
    printf("Create admin username (single word): ");
    scanf("%s", user);
    printf("Create admin password: ");
    scanf("%s", pass);
    FILE *f = fopen("admin.txt", "w");
    if (!f) { printf("Error creating admin file.\n"); return; }
    fprintf(f, "%s %s\n", user, pass);
    fclose(f);
    printf("Admin account created. Now login.\n");
}

// check admin exists by reading admin.txt
int admin_exists() {
    FILE *f = fopen("admin.txt","r");
    if (!f) return 0;
    char u[100], p[100];
    int ok = (fscanf(f, "%s %s", u, p) == 2);
    fclose(f);
    return ok;
}

// admin login
int admin_login() {
    char user[100], pass[100], su[100], sp[100];
    if (!admin_exists()) { printf("No admin account. Please sign up first.\n"); return 0; }
    printf("Admin username: "); scanf("%s", user);
    printf("Admin password: "); scanf("%s", pass);
    FILE *f = fopen("admin.txt","r");
    if (!f) return 0;
    fscanf(f, "%s %s", su, sp); fclose(f);
    if (strcmp(user, su) == 0 && strcmp(pass, sp) == 0) {
        printf("Welcome, admin.\n");
        return 1;
    }
    printf("Wrong credentials.\n");
    return 0;
}

// admin menu: uses database functions
void admin_menu() {
    int ch;
    while (1) {
        printf("\n--- ADMIN MENU ---\n");
        printf("1. Today's Orders (View pending)\n");
        printf("2. Process an Order (deliver/cancel/assign)\n");
        printf("3. View Order History\n");
        printf("4. Menu Management (Add restaurant / Add foods)\n");
        printf("5. Delivery Boy Management\n");
        printf("6. Back to Main\n");
        printf("Choice: ");
        if (scanf("%d", &ch) != 1) { int c; while ((c=getchar())!='\n' && c!=EOF); continue; }
        if (ch == 1) {
            list_pending_orders();
        } else if (ch == 2) {
            printf("Enter Order ID to process: ");
            int oid; scanf("%d",&oid);
            printf("1=Deliver, 2=Cancel, 3=Assign delivery boy: ");
            int act; scanf("%d",&act);
            char db[100] = "None";
            if (act == 3) {
                printf("Enter delivery boy name: "); scanf("%s", db);
            }
            if (process_order_by_id(oid, act, (act==3)?db:NULL)) printf("Processed.\n");
            else printf("Order not found.\n");
        } else if (ch == 3) {
            list_history();
        } else if (ch == 4) {
            int m;
            printf("1. Add Restaurant\n2. View Restaurants\n3. Add Foods under Restaurant\nChoice: ");
            scanf("%d",&m);
            if (m==1) {
                char r[100];
                printf("Restaurant name: "); scanf("%s", r);
                if (add_restaurant(r)) printf("Restaurant added.\n"); else printf("Failed or duplicate.\n");
            } else if (m==2) list_restaurants();
            else if (m==3) {
                char r[100]; printf("Restaurant name: "); scanf("%s", r);
                int n; printf("How many foods to add? "); scanf("%d",&n);
                for (int i=0;i<n;i++) {
                    char fname[100]; int price;
                    printf("Food %d name: ", i+1); scanf("%s", fname);
                    printf("Price: "); scanf("%d", &price);
                    if (add_food_to_restaurant(r, fname, price)) printf("Added %s.\n", fname);
                    else printf("Failed to add %s (restaurant may not exist).\n", fname);
                }
            }
        } else if (ch == 5) {
            int d; printf("1. Add Delivery Boy\n2. View Delivery Boys\nChoice: ");
            scanf("%d",&d);
            if (d==1) {
                char name[100]; printf("Name: "); scanf("%s", name);
                if (add_delivery_boy(name)) printf("Added.\n"); else printf("Already exists or error.\n");
            } else if (d==2) list_delivery_boys();
        } else if (ch == 6) {
            break;
        } else {
            printf("Invalid.\n");
        }
    }
}