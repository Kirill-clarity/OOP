#pragma once

#include <string>

// Інваріант Room:
// 1. Номер аудиторії містить від однієї до чотирьох цифр.
// 2. Назва корпусу не порожня.
// 3. Місткість аудиторії більша за нуль.
// 4. Кількість комп'ютерних місць не перевищує місткість.
// 5. Кількість зайнятих місць не перевищує місткість.
// Пункти 4 і 5 описують зв'язок числових полів.
class Room {
public:
    // Методи читання стану.
    const std::string& roomNumber() const;
    const std::string& building() const;
    int capacity() const;
    int computerWorkplaces() const;
    int occupiedSeats() const;

    // Обчислювальні методи.
    int availableSeats() const;
    int nonComputerSeats() const;

    // Методи зміни стану з перевіркою.
    bool setRoomNumber(const std::string& number);
    bool setBuilding(const std::string& building);
    bool setCapacity(int capacity);
    bool setComputerWorkplaces(int count);
    bool setOccupiedSeats(int count);
    bool occupySeat();
    bool releaseSeat();

    // Перевірка формату номера аудиторії.
    static bool isValidRoomNumber(const std::string& number);

private:
    bool checkInvariant() const;

    std::string roomNumber_;
    std::string building_;
    int capacity_ = 0;
    int computerWorkplaces_ = 0;
    int occupiedSeats_ = 0;
};
