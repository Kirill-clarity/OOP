#include "room.h"

#include <cctype>

const std::string& Room::roomNumber() const {
    return roomNumber_;
}

const std::string& Room::building() const {
    return building_;
}

int Room::capacity() const {
    return capacity_;
}

int Room::computerWorkplaces() const {
    return computerWorkplaces_;
}

int Room::occupiedSeats() const {
    return occupiedSeats_;
}

int Room::availableSeats() const {
    return capacity_ - occupiedSeats_;
}

int Room::nonComputerSeats() const {
    return capacity_ - computerWorkplaces_;
}

bool Room::isValidRoomNumber(const std::string& number) {
    if (number.empty() || number.size() > 4) {
        return false;
    }

    for (char symbol : number) {
        if (!std::isdigit(static_cast<unsigned char>(symbol))) {
            return false;
        }
    }

    return true;
}

bool Room::setRoomNumber(const std::string& number) {
    if (!isValidRoomNumber(number)) {
        return false;
    }

    roomNumber_ = number;
    return true;
}

bool Room::setBuilding(const std::string& building) {
    if (building.empty()) {
        return false;
    }

    building_ = building;
    return true;
}

bool Room::setCapacity(int capacity) {
    if (capacity <= 0 || computerWorkplaces_ > capacity ||
        occupiedSeats_ > capacity) {
        return false;
    }

    capacity_ = capacity;
    return true;
}

bool Room::setComputerWorkplaces(int count) {
    if (count < 0 || count > capacity_) {
        return false;
    }

    computerWorkplaces_ = count;
    return true;
}

bool Room::setOccupiedSeats(int count) {
    if (count < 0 || count > capacity_) {
        return false;
    }

    occupiedSeats_ = count;
    return true;
}

bool Room::occupySeat() {
    if (occupiedSeats_ >= capacity_) {
        return false;
    }

    ++occupiedSeats_;
    return true;
}

bool Room::releaseSeat() {
    if (occupiedSeats_ <= 0) {
        return false;
    }

    --occupiedSeats_;
    return true;
}

bool Room::checkInvariant() const {
    return isValidRoomNumber(roomNumber_) &&
           !building_.empty() &&
           capacity_ > 0 &&
           computerWorkplaces_ >= 0 &&
           computerWorkplaces_ <= capacity_ &&
           occupiedSeats_ >= 0 &&
           occupiedSeats_ <= capacity_;
}
