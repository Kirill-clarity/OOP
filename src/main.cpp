#include "Part.h"

#include <iomanip>
#include <iostream>
#include <vector>

int main() {
    std::vector<Part> parts = {
        Part("Масляний фільтр", "OF-101", 180.0, 12),
        Part("Гальмівні колодки", "BP-205", 650.0, 8),
        Part("Повітряний фільтр", "AF-310", 240.0, 15),
        Part("Свічка запалювання", "SP-420", 130.0, 20)
    };

    std::cout << "Склад автозапчастин\n";
    std::cout << "---------------------------------------------\n";
    std::cout << std::fixed << std::setprecision(2);

    for (const auto& part : parts) {
        std::cout << "Назва: " << part.getName() << '\n';
        std::cout << "Артикул: " << part.getArticle() << '\n';
        std::cout << "Ціна: " << part.getPrice() << " грн\n";
        std::cout << "Кількість: " << part.getQuantity() << '\n';
        std::cout << "Загальна вартість: " << part.totalValue() << " грн\n";
        std::cout << "---------------------------------------------\n";
    }

    return 0;
}
