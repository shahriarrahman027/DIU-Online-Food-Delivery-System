#include <stdio.h>
#include <string.h>
#include "user.h"

// -------------------- USER SIGNUP --------------------
void user_signup() {
    char user[100], pass[100], tu[100], tp[100];
    FILE *f = fopen("users.txt","a+");
    if (!f) { printf("Error opening users file.\n"); return; }

    printf("Create username (single word): "); scanf("%s", user);
    printf("Create password: "); scanf("%s", pass);

    // check duplicate
    rewind(f);
    while (fscanf(f, "%s %s", tu, tp) == 2) {
        if (strcmp(tu, user) == 0) {
            printf("Username taken.\n");
            fclose(f);
            return;
        }
    }

    fprintf(f, "%s %s\n", user, pass);
    fclose(f);
    printf("✔ User created successfully.\n");
}

// -------------------- USER LOGIN --------------------
int user_login(char out_username[]) {
    char user[100], pass[100], tu[100], tp[100];
    FILE *f = fopen("users.txt","r");
    if (!f) { printf("No users exist. Please sign up.\n"); return 0; }

    printf("Username: "); scanf("%s", user);
    printf("Password: "); scanf("%s", pass);

    while (fscanf(f, "%s %s", tu, tp) == 2) {
        if (strcmp(tu, user) == 0 && strcmp(tp, pass) == 0) {
            strcpy(out_username, user);
            fclose(f);
            printf("✔ Login successful.\n");
            return 1;
        }
    }

    fclose(f);
    printf("❌ Wrong username or password.\n");
    return 0;
}

// -------------------- USER MENU --------------------
void user_menu(const char *username) {
    while (1) {
        printf("\n--- USER MENU ---\n");
        printf("1. Search food and order\n");
        printf("2. View restaurants\n");
        printf("3. View foods of a restaurant\n");
        printf("4. Check my orders (pending)\n");
        printf("5. Back to Main\n");

        int c;
        if (scanf("%d", &c) != 1) {
            int ch; while((ch=getchar())!='\n'&&ch!=EOF) { }
            continue;
        }

        if (c == 1) {
            char food[100];
            printf("Enter food name (single word): "); scanf("%s", food);
            char results[100][100];
            int found = find_restaurants_offering(food, results, 100);
            if (found == 0) { printf("No restaurant offers %s.\n", food); continue; }

            printf("Restaurants offering %s:\n", food);
            for (int i=0;i<found;i++) printf("%d. %s\n", i+1, results[i]);

            int choice; 
            printf("Choose restaurant number to order from (0 to cancel): "); scanf("%d",&choice);
            if (choice < 1 || choice > found) { printf("Cancelled or invalid.\n"); continue; }

            char chosen[100]; strcpy(chosen, results[choice-1]);
            int qty; printf("Enter quantity: "); scanf("%d",&qty);

            int oid = place_order(username, chosen, food, qty);
            if (oid) printf("✔ Order placed. Your Order ID: %d\n", oid);
            else printf("❌ Failed to place order.\n");

        } else if (c == 2) {
            list_restaurants();

        } else if (c == 3) {
            char r[100]; printf("Restaurant name: "); scanf("%s", r);
            list_foods_of_restaurant(r);

        } else if (c == 4) {
            FILE *f = fopen("orders.txt","r");
            if (!f) { printf("No pending orders.\n"); continue; }

            char line[BUF]; int found = 0;
            while (fgets(line, sizeof(line), f)) {
                int id; char uname[100], rest[100], food[100], status[100], delboy[100]; int qty;
                if (sscanf(line, "%d %s %s %s %d %s %s", &id, uname, rest, food, &qty, status, delboy) >= 6) {
                    if (strcmp(uname, username) == 0) {
                        printf("%s", line);
                        found = 1;
                    }
                }
            }

            fclose(f);
            if (!found) printf("You have no pending orders.\n");

        } else if (c == 5) {
            break;

        } else {
            printf("Invalid choice!\n");
        }
    }
}