#include <iostream>
#include "FoodApp.h"
using namespace std;

int main() {
    // Create FoodApp Object
    FoodApp* foodApp = new FoodApp();

    // Simulate a user coming in (Happy Flow)
    User* user = new User(101, "Aditya", "Delhi");
    cout << "User: " << user->getName() << " is active." << endl;

    // User searches for restaurants by location
    vector<Restaurant*> restaurantList = foodApp->searchRestaurants("Delhi");

    if (restaurantList.empty()) {
        cout << "No restaurants found!" << endl;
        return 0;
    }
    cout << "Found Restaurants:" << endl;
    for (auto restaurant : restaurantList) {
        cout << " - " << restaurant->getName() << endl;
    }

    // User selects a restaurant
    foodApp->selectRestaurant(user, restaurantList[0]);

    cout << "Selected restaurant: " << restaurantList[0]->getName() << endl;

    // User adds items to the cart
    foodApp->addToCart(user, "P1");
    foodApp->addToCart(user, "P2");

    foodApp->printUserCart(user);

    // User checkout the cart
    Order* order = foodApp->checkoutNow(user, "Delivery", new UpiPaymentStrategy("1234567890"));
    
    // User pay for the cart. If payment is success, notification is sent.
    foodApp->payForOrder(user, order);

    // Cleanup Code.
    delete foodApp;
    delete user;
    
    return 0;
}
