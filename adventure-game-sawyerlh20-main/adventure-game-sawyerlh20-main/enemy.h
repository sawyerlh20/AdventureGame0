#pragma once
//Written by: Sawyer 4/20/26
//Adventure game enemy class

#include "item.h"
#include <iostream>
#include <string>
#include <map>

using namespace std;

class Room;

class Enemy {
protected:
    //just has name and description
    string name;
    string description;
public:
    Enemy();

    //additions constr, passes name and description 
    Enemy(string n, string d);
    //get funcs
    string getName();

    //displays description
    virtual void display();
};

//derived class
class BlockingEnemy : public Enemy {
private:
    //has pointer to blocked room and item to get past
    Room* blockptr;
    Item* keyItem;
public:

    BlockingEnemy(string n, string d, Room* block, Item* key);
    
    void display() override;

    string getItemNecessary();
    
};