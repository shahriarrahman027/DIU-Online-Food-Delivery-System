#ifndef USER_H
#define USER_H

#define BUF 256

// User functions
void user_signup();
int user_login(char out_username[]);
void user_menu(const char *username);

// Database-related functions (placeholders)
int find_restaurants_offering(const char *food, char results[][100], int max_results);
int place_order(const char *username, const char *restaurant, const char *food, int qty);
void list_restaurants();
void list_foods_of_restaurant(const char *restaurant);

#endif