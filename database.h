#ifndef DATABASE_H
#define DATABASE_H

// initialization
void ensure_files_exist();

// restaurants & foods (restaurant-wise food files)
int add_restaurant(const char *restaurant);
int list_restaurants(); // prints list, returns count
int add_food_to_restaurant(const char *restaurant, const char *food, int price);
int list_foods_of_restaurant(const char *restaurant); // prints, returns count
int find_restaurants_offering(const char *food, char results[][100], int max_results);

// delivery boys
int add_delivery_boy(const char *name);
int list_delivery_boys(); // prints and returns count

// orders
int next_order_id();
int place_order(const char *username, const char *restaurant, const char *food, int qty);
int list_pending_orders(); // prints orders
int process_order_by_id(int order_id, int action, const char *delivery_boy); 
    /* action: 1=deliver, 2=cancel, 3=assign delivery boy (delivery_boy provided) */

// view history
int list_history();

#endif // DATABASE_H