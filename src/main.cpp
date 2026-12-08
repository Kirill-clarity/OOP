#include "SlotList.h"
#include <iostream>
struct Room { std::string number; SlotList slots; };
int main() {
    std::vector<Room> rooms; rooms.push_back(Room{"101",SlotList{}});
    rooms[0].slots.add("Monday, 1"); rooms[0].slots.add("Tuesday, 2");
    auto copy=rooms; rooms[0].slots.at(0)="Friday, 3";
    std::cout << "Room " << copy[0].number << "\nOriginal: " << rooms[0].slots.at(0) << "\nCopy: " << copy[0].slots.at(0) << '\n';
    SlotList::copies=SlotList::moves=0;
    std::vector<SlotList> v; for(int i=0;i<8;++i) v.emplace_back(2);
    std::cout << "Copies: " << SlotList::copies << " Moves: " << SlotList::moves << '\n';
}
