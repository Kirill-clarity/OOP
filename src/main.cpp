#include "room.h"

#include <iostream>

void printRoom(const Room& room) {
    std::cout << "Номер аудиторії: " << room.roomNumber() << '\n';
    std::cout << "Корпус: " << room.building() << '\n';
    std::cout << "Місткість: " << room.capacity() << '\n';
    std::cout << "Комп'ютерних місць: "
              << room.computerWorkplaces() << '\n';
    std::cout << "Зайнятих місць: " << room.occupiedSeats() << '\n';
    std::cout << "Вільних місць: " << room.availableSeats() << '\n';
    std::cout << "Місць без комп'ютерів: "
              << room.nonComputerSeats() << '\n';
}

int main() {
    Room room;

    room.setRoomNumber("203");
    room.setBuilding("Головний корпус");
    room.setCapacity(30);
    room.setComputerWorkplaces(20);
    room.setOccupiedSeats(18);

    std::cout << "Розклад аудиторій\n";
    std::cout << "-------------------------\n";
    printRoom(room);

    std::cout << "\nСпроба зайняти ще одне місце: ";
    std::cout << (room.occupySeat() ? "успішно" : "неможливо") << '\n';

    std::cout << "Кількість зайнятих місць після операції: "
              << room.occupiedSeats() << '\n';

    return 0;
}
