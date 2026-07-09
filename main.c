#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "admin.h"
#include "user.h"
#include "database.h"

int main() {
    ensure_files_exist();

    while (1) {
        printf("\n=== DIU FOOD DELIVERY (MULTI-FILE) ===\n");
        printf("1. Looking for food (User)\n");
        printf("2. Admin\n");
        printf("3. Exit\n");
        printf("Choice: ");
        int ch; if (scanf("%d", &ch) != 1) { int c; while((c=getchar())!='\n'&&c!=EOF); continue; }

        if (ch == 1) {
            printf("\n--- User ---\n");
            printf("1. Sign Up\n2. Login\nChoice: ");
            int u; scanf("%d",&u);
            if (u == 1) user_signup();
            else if (u == 2) {
                char username[100];
                if (user_login(username)) user_menu(username);
            } else printf("Invalid.\n");
        } else if (ch == 2) {
            printf("\n--- Admin ---\n");
            printf("1. Sign Up\n2. Login\nChoice: ");
            int a; scanf("%d",&a);
            if (a == 1) admin_signup();
            else if (a == 2) {
                if (admin_login()) admin_menu();
            } else printf("Invalid.\n");
        } else if (ch == 3) {
            printf("Exiting...\n"); break;
        } else {
            printf("Invalid.\n");
        }
    }

    return 0;
}