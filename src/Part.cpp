#include "Part.h"

#include <utility>

Part::Part(std::string name, std::string article, double price, int quantity)
    : name_(std::move(name)),
      article_(std::move(article)),
      price_(price),
      quantity_(quantity) {
}

std::string Part::getName() const {
    return name_;
}

std::string Part::getArticle() const {
    return article_;
}

double Part::getPrice() const {
    return price_;
}

int Part::getQuantity() const {
    return quantity_;
}

double Part::totalValue() const {
    return price_ * quantity_;
}
