#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include "room.h"

TEST_CASE("Номер аудиторії встановлюється") {
    Room room;
    CHECK(room.setRoomNumber("203"));
    CHECK(room.roomNumber() == "203");
}

TEST_CASE("Некоректний номер відхиляється") {
    Room room;
    CHECK_FALSE(room.setRoomNumber("20A"));
    CHECK(room.roomNumber().empty());
}

TEST_CASE("Корпус не може бути порожнім") {
    Room room;
    CHECK_FALSE(room.setBuilding(""));
    CHECK(room.building().empty());
}

TEST_CASE("Місткість має бути додатною") {
    Room room;
    CHECK_FALSE(room.setCapacity(0));
    CHECK(room.capacity() == 0);
    CHECK(room.setCapacity(30));
}

TEST_CASE("Кількість комп'ютерних місць не перевищує місткість") {
    Room room;
    room.setCapacity(30);
    CHECK_FALSE(room.setComputerWorkplaces(31));
    CHECK(room.setComputerWorkplaces(20));
}

TEST_CASE("Кількість зайнятих місць не перевищує місткість") {
    Room room;
    room.setCapacity(30);
    CHECK_FALSE(room.setOccupiedSeats(31));
    CHECK(room.setOccupiedSeats(18));
}

TEST_CASE("Обчислення вільних місць") {
    Room room;
    room.setCapacity(30);
    room.setOccupiedSeats(18);
    CHECK(room.availableSeats() == 12);
}

TEST_CASE("Обчислення місць без комп'ютерів") {
    Room room;
    room.setCapacity(30);
    room.setComputerWorkplaces(20);
    CHECK(room.nonComputerSeats() == 10);
}

TEST_CASE("Не можна зайняти місце понад місткість") {
    Room room;
    room.setCapacity(1);
    room.setOccupiedSeats(1);
    CHECK_FALSE(room.occupySeat());
    CHECK(room.occupiedSeats() == 1);
}

TEST_CASE("Можна звільнити зайняте місце") {
    Room room;
    room.setCapacity(5);
    room.setOccupiedSeats(2);
    CHECK(room.releaseSeat());
    CHECK(room.occupiedSeats() == 1);
}

TEST_CASE("Не можна звільнити незайняте місце") {
    Room room;
    room.setCapacity(5);
    CHECK_FALSE(room.releaseSeat());
    CHECK(room.occupiedSeats() == 0);
}
