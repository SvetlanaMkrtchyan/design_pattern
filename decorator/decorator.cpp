#include <iostream>
#include <memory>
#include <string>
#include <utility>

class Notifier {
    public:
        virtual ~Notifier() = default;
        virtual void send(const std::string& message) const = 0;
};

class EmailNotifier : public Notifier {
    public:
        void send(const std::string& message) const override {
            std::cout << "Email: " << message << '\n';
        }
};

class NotifierDecorator : public Notifier {
    private:
        std::unique_ptr<Notifier> wrapped;
    public:
        explicit NotifierDecorator(std::unique_ptr<Notifier> n) : wrapped(std::move(n)) {}
        void send(const std::string& message) const override { 
            wrapped->send(message); 
        }
};

class SmsDecorator : public NotifierDecorator {
    public:
        using NotifierDecorator::NotifierDecorator;
        void send(const std::string& message) const override {
            NotifierDecorator::send(message);
            std::cout << "SMS: " << message << '\n';
        }
};

int main() {
    std::unique_ptr<Notifier> notifier = std::make_unique<EmailNotifier>();
    notifier = std::make_unique<SmsDecorator>(std::move(notifier));
   
    notifier->send("Server is down");

    return 0;
}