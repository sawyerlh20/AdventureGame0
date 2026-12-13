#pragma once
//Written by sawyer 3/4/26

#include "item.h"
#include "enemy.h"
#include <iostream>
#include <string>
#include <map>
#include <optional>
using namespace std;

class Room {
private:
    //member ptrs and vars
    string name;
    string description;

    //new map for exitptrs
    map<string, Room*> exits;
    Room* northptr;
    Room* eastptr;
    Room* southptr;
    Room* westptr;

    //new map for items
    map<string, Item> items;

    BlockingEnemy* enemyptr;

public:
    //default constr, sets all exits to nullptr
    Room();
    //additions constr, passes name and description 
    Room(string n, string d);
    //get funcs
    string getName();

    string getDescription();
    //set func
    void setAllExits(Room* nptr, Room* eptr, Room* sptr, Room* wptr);

    void setExit(string direction, Room* room);
    //print func
    void printInfo();
    //for loops through ptr array and displays if not nullptr
    void printAllExits();

    Room* getExit(string direction);

    void addItem(string name, Item item);

    void removeItem(string name);

    bool checkForItem(string name);

    void printItems();

    void addEnemy(BlockingEnemy* newEnemy);

    BlockingEnemy* getEnemy();

    //optional usage
    Item* getItem(string item);
};