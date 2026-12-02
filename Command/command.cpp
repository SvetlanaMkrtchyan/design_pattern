#include <iostream>
#include <string>

class Order {
    public:
        virtual ~Order() = default;
        virtual void execute() = 0;
};

class Chef {
    public:
        void cook(const std::string& dish) {
            std::cout << "Cooking " << dish << "...\n";
        }
};

class FoodOrder : public Order {
        Chef& chef_;
        std::string dish_;
    public:
        FoodOrder(Chef& chef, std::string dish) : chef_(chef), dish_(dish) {}
        void execute() override { 
            chef_.cook(dish_); 
        }
};

class Waiter {
    public:
        void sendToKitchen(Order& order) {
            order.execute();
        }
};

int main() {
    Chef chef;
    Waiter waiter;

    FoodOrder pizza(chef, "Pepperoni Pizza");
    waiter.sendToKitchen(pizza);

    return 0;
}