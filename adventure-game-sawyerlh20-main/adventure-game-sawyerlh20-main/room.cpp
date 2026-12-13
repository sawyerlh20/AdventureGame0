//Written by sawyer 3/4/26
//Adventure game room class

#include "room.h"
#include <iostream>
#include <string>
#include <map>
#include <optional>
using namespace std;


//default constr setting all exits to nullptr
Room::Room() {
    northptr = nullptr;
    eastptr = nullptr;
    southptr = nullptr;
    westptr = nullptr;
    exits["north"] = northptr;
    exits["east"] = eastptr;
    exits["south"] = southptr;
    exits["west"] = westptr;
    enemyptr = nullptr;
}
//additions constr, passes name and description and nullptrs 
Room::Room(string n, string d) {

    name = n;
    description = d;

    northptr = nullptr;
    eastptr = nullptr;
    southptr = nullptr;
    westptr = nullptr;
    exits["north"] = northptr;
    exits["east"] = eastptr;
    exits["south"] = southptr;
    exits["west"] = westptr;
    enemyptr = nullptr;
}
//get funcs
string Room::getName() {
    return name;
}
string Room::getDescription() {
    return description;
}
//set func for all exits, takes all four direction ptrs
void Room::setAllExits(Room* nptr, Room* eptr, Room* sptr, Room* wptr) {
    northptr = nptr;
    eastptr = eptr;
    southptr = sptr;
    westptr = wptr;
    exits["north"] = northptr;
    exits["east"] = eastptr;
    exits["south"] = southptr;
    exits["west"] = westptr;
}
//this one is only one exit, and depends on the string direction entered and roomptr
void Room::setExit(string direction, Room* room) {
    if (direction == "north") {
        northptr = room;
        exits["north"] = northptr;
    }
    else if (direction == "east") {
        eastptr = room;
        exits["east"] = eastptr;
    }
    else if (direction == "south") {
        southptr = room;
        exits["south"] = southptr;
    }
    else if (direction == "west") {
        westptr = room;
        exits["west"] = westptr;
    }
}
//print func
void Room::printInfo() {
    cout << "Room Name: " << name << endl;
    cout << "Description: " << description << endl;
}
//for loops through ptr array and displays if not nullptr
void Room::printAllExits() {
    //this changes and loops through map using for range, pairs are data type
    for (pair<string, Room*> exit : exits) {
        //if the actual ptr exists, print the direction
        if (exit.second != nullptr) {
            cout << "Exit: " << exit.first << endl;
        }
    }
}

//helper get exit function for move command in main.cpp
Room* Room::getExit(string direction) {
    //doesnt use the map structure yet
    if (direction == "north") return northptr;
    if (direction == "east")  return eastptr;
    if (direction == "south") return southptr;
    if (direction == "west")  return westptr;
    return nullptr;
}
//takes the name and object as args and adds them to the map
void Room::addItem(string name, Item item) {
    items[name] = item;
}
//makes use of erase on the map
void Room::removeItem(string name) {
    items.erase(name);
}
bool Room::checkForItem(string name) {
    //searches for that key and yields false only if it goes past the last element and hasn't found it
    return items.find(name) != items.end();
}
void Room::printItems() {
    if (items.empty()) {
        cout << "There are no items in this room." << endl;
    }
    else {
        cout << "Items in this room:" << endl;
        //for range loop again
        for (pair<string, Item> item : items) {
            //goes into the item object and applies the get methods
            cout << item.second.getName() << ": " << item.second.getDescription() << endl;
        }
    }
}

//returns itemptr if in room
Item* Room::getItem(string item) {

    //contains is built in
    if (items.contains(item)) {
        //return ptr
        return &items[item];
    }
    else {
        cout << item << "is not in room" << endl;
        return nullptr;
    }
}

//add and get funcs for enemy info
void Room::addEnemy(BlockingEnemy* newEnemy) {
    enemyptr = newEnemy;
}

BlockingEnemy* Room::getEnemy() {
    return enemyptr;
}
