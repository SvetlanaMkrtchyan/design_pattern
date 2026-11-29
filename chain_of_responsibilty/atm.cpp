#include <iostream>

class Dispenser {
    public:
        explicit Dispenser(int denomination) : denomination_(denomination) {}

        Dispenser* setNext(Dispenser* next) {
            next_ = next;
            return next;
        }

        void dispense(int amount) {
            int count = amount / denomination_;  
            int remainder = amount % denomination_; 

            if (count > 0) 
                std::cout << count << " x " << denomination_ << " amd\n";

            if (remainder > 0) {
                if (next_) 
                    next_->dispense(remainder);    
                else 
                    std::cout << "Rest " << remainder << " is not possible to dispense\n";
            }
        }

    private:
        int denomination_;
        Dispenser* next_ = nullptr;
};

int main() {
    Dispenser d20000(20000);
    Dispenser d10000(10000);
    Dispenser d5000(5000);
    Dispenser d2000(2000);
    Dispenser d1000(1000);

    d20000.setNext(&d10000)->setNext(&d5000)->setNext(&d2000)->setNext(&d1000);

    std::cout << "87400 amd\n";
    d20000.dispense(87400);

    std::cout << "\n12350 amd\n";
    d20000.dispense(12350);
    
    return 0;
}