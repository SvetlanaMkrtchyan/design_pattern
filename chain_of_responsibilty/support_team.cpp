#include <iostream>
#include <string>

struct Ticket {
    std::string text;
    int difficulty;
};

class Support {
    public:
        virtual ~Support() = default;

        Support* setNext(Support* next) {
            next_ = next;
            return next;
        }

        void handle(const Ticket& t) {
            if (t.difficulty <= level()) 
                std::cout << name() << " solved: " << t.text << "\n";
            else if (next_) {
                std::cout << name() << ": too complex, passing on...\n";
                next_->handle(t);
            } else 
                std::cout << "Nobody could solve: " << t.text << "\n";
        }

    protected:
        virtual int level() const = 0;
        virtual std::string name() const = 0;

    private:
        Support* next_ = nullptr;
};

class Operator : public Support {
    protected:
        int level() const override { 
            return 1; 
        }
        std::string name() const override { 
            return "Operator"; 
        }
};

class Technician : public Support {
    protected:
        int level() const override { 
            return 2; 
        }
        std::string name() const override { 
            return "Technician";
        }
};

class Engineer : public Support {
    protected:
        int level() const override { 
            return 3; 
        }
        std::string name() const override { 
            return "Engineer"; 
        }
};

int main() {
    Operator op;
    Technician tech;
    Engineer eng;

    op.setNext(&tech)->setNext(&eng);

    op.handle({"I forgot my password", 1});
    std::cout << "---\n";
    op.handle({"The internet is not working", 2});
    std::cout << "---\n";
    op.handle({"The server is down", 3});

    return 0;
}