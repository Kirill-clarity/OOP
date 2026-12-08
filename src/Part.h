#pragma once

#include <string>

class Part {
public:
    Part(std::string name, std::string article, double price, int quantity);

    std::string getName() const;
    std::string getArticle() const;
    double getPrice() const;
    int getQuantity() const;
    double totalValue() const;

private:
    std::string name_;
    std::string article_;
    double price_ = 0.0;
    int quantity_ = 0;
};
