//Written by sawyer 3/4/26
//Adventure game main 
//bulding a world with some rooms and exits
// cl main.cpp room.cpp item.cpp /Fe:MyProgram.exe

#include "room.h"
#include <iostream>
#include <string>
#include <sstream>
using namespace std;

//two separate words
struct Command {
    string verb;
    string arg;
};

//helper function for finding a roomptr
Room* findRoom(string name, Room roomarr[], int size) {

    //going through available arr
    for (int i = 0; i < size; i++) {
        //use getname func
        if (roomarr[i].getName() == name) {
            //return that room
            return &roomarr[i];
        }
    }
    cout << "No room matches that name." << endl;
    //return nullptr if not
    return nullptr;
}

//pass takes enemy, and the inventory
bool pass(BlockingEnemy blocker, map<string, Item> inventory) {
    //for range loop
    for (auto element : inventory) {
        //see if inventory contains the item necessary
        if (element.second.getName() == blocker.getItemNecessary()) {
            return true;
        }
    }
    return false;
}

//split the getline input into a verb and arg
Command parseCommand(string input) {
    //make a command struct c
    Command c;
    //takes input and wraps it in string object that separates at the space
    stringstream ss(input);
    ss >> c.verb;

    //had to getline the arg in case of 2 words
    getline(ss, c.arg);
    //some handling
    if (!c.arg.empty() && c.arg[0] == ' ')
        c.arg.erase(0, 1);

    return c;
}

//getline input
string getCommand() {
    string input;
    cout << "> ";
    getline(cin, input);
    return input;
}

//take a roomptr by reference and direction string
void Move(Room*& rptr, string direction) {

    //next room ptr
    Room* nextRoom = rptr->getExit(direction);

    //get the enemy
    BlockingEnemy* enemy = nextRoom->getEnemy();

    if (nextRoom == nullptr) {
        cout << "You can't go that way." << endl;
    }

    //dont continue if enemy is present ptr
    else if (enemy != nullptr) {
        cout << "A boss blocks your path! If you have the item required, use the pass command in combination with the direction you'd like to go." << endl;
        enemy->display();
    }
    else {
        rptr = nextRoom;
        cout << "You moved " << direction << "." << endl;
        rptr->printInfo();
        rptr->printAllExits();
    }
}
void teleport(Room *& currentptr, string nextroom, Room roomarr[], int size) {
    //make a target ptr by using find room
    Room* target = findRoom(nextroom, roomarr, size);

    if (target != nullptr) {
        //set current ptr to the target
        currentptr = target;
        cout << "Teleported to " << (*currentptr).getName() << endl;
        (*currentptr).printInfo();
        (*currentptr).printAllExits();
    }
    else cout << "Teleport failed." << endl;
}

//map for inventory
map<string, Item> inventory;

//takes current room, inventory map and string of requested item
void take(Room* rptr, string item, map<string, Item>& inventory) {
    //check if its there based on name
    if ((*rptr).checkForItem(item)) {
        //make a placeholder while I delete it from room
        Item takenItem = (*(*rptr).getItem(item));
        
        cout << "Removing " << item << "from " << (*rptr).getName() << endl;
        (*rptr).removeItem(item);
        //add it to inventory
        inventory[item] = (takenItem);
    }
    //if it isn't there
    else cout << (*rptr).getName() << "does not have " << item << endl;
}

//same logic just backwards for drop
void drop(Room* rptr, string item, map<string, Item>& inventory) {
    //same check
    if (inventory.contains(item)) {

        //make that clone but erase original
        Item droppedItem = inventory[item];
        inventory.erase(item);
        (*rptr).addItem(item, droppedItem);
    }
    else {
        cout << "You don't have " << item << endl;
    }
}

//takes the map
void printInventory(map<string, Item> inventory) {

    cout << "Inventory: " << endl;

    //some exception
    if (inventory.empty()) {
        cout << "Nothing in inventory yet.." << endl;
    }
    else {
        //for range loop using the key to print out name
        for (auto element : inventory) {
            cout << element.first << endl;
        }
    }
}

void spawnItem(string n, string d, Room* rptr) {

    //make a dynamically allocated item
    Item* newItem = new Item(n, d);
    //add it to current room
    (*rptr).addItem((*newItem).getName(), (*newItem));
}


//take a command and roomptr by reference so that movement can actually be made, also add inventory just in case
bool interpretCommand(Command c, Room*& currentRoom, map<string, Item>& inventory, bool admin, Room roomarr[], int size) {
    //check command structure and take action
    if (c.verb == "look") {
        //look actions
        (*currentRoom).printInfo();
        (*currentRoom).printAllExits();
        (*currentRoom).printItems();
    }
    else if (c.verb == "help") {
        cout << "Commands: 'look', 'go', 'take', 'pass', 'drop', 'inventory' or 'quit'" << endl;
    }
    //use move function and give the direction as an arg
    else if (c.verb == "go") {
        //take current room and move in the direction specified in c.arg
        Move(currentRoom, c.arg);
    }
    else if (c.verb == "quit") {
        //quit program
        return false;
    }
    else if (c.verb == "take") {
        //take
        take(currentRoom, c.arg, inventory);
    }
    else if (c.verb == "drop") {
        //drop
        drop(currentRoom, c.arg, inventory);
    }
    else if (c.verb == "inventory") {
        //print inventory
        printInventory(inventory);
    }
    else if (c.verb == "teleport") {

        //use those extra args and admin check
        if (admin) teleport(currentRoom, c.arg, roomarr, size);
        else cout << "Only admins can do that." << endl;
    }

    else if (c.verb == "spawn") {

        if (admin) {
            //prompt admin to add description and add that item
            string d;
            cout << "Add a description for " << c.arg << endl;
            cin >> d;
            spawnItem(c.arg, d, currentRoom);
        }
        else cout << "Must have admin privileges.";
    }

    else if (c.verb == "pass") {
        //get nextroom ptr using arg
        Room* nextRoom = (*currentRoom).getExit(c.arg);

        if (nextRoom == nullptr) {
            cout << "There is no room in that direction." << endl;
            return true;
        }

        //get enemy ptr
        BlockingEnemy* enemy = (*nextRoom).getEnemy();

        if (enemy == nullptr) {
            cout << "There is nothing blocking that path. Just use 'go'." << endl;
            return true;
        }
        //if pass returns true
        if (pass((*enemy), inventory)) {
            cout << "You used the key to family secrets and have defeated" << (*enemy).getName() << "! Congratulations!vYou're a billionare with a few counts of light treason!" << endl;

            // move player
            currentRoom = nextRoom;
            (*currentRoom).printInfo();
            (*currentRoom).printAllExits();
        }
        else {
            cout << "You cannot pass. You are missing the required item." << endl;
            (*enemy).display();
        }
    }

    else {
        //default statement
        cout << "Invalid Command? Enter 'help' to get ideas." << endl;
        (*currentRoom).printAllExits();
    }
    return true;
}

int main() {

    //admin password and status
    string adminPass = "ba";
    bool admin = false;

    //get an inventory container
    map<string, Item> inventory;

    //array of rooms using second constructor
    Room roomarr[] = {
        Room("Front Door", "where the story starts"), Room("Kitchen", "cooking sometimes happens here"),
        Room("Living Room", "full of freeloaders"), Room("Tobias's Room", "where most arguments happen"),
        Room("Maeby and George Michael's Room", "childhood trauma occurs here"), Room("Gob's Thunderdome", "where the magic happens")
    };
    //setting the exits for each room using the address of each NESW direction, (very unintuitive)
    roomarr[0].setAllExits(&roomarr[4], &roomarr[2], nullptr, nullptr);
    roomarr[1].setAllExits(&roomarr[2], nullptr, nullptr, &roomarr[5]);
    roomarr[2].setAllExits(&roomarr[3], nullptr, &roomarr[1], &roomarr[0]);
    roomarr[3].setAllExits(nullptr, nullptr, &roomarr[2], &roomarr[4]);
    roomarr[4].setAllExits(nullptr, &roomarr[3], &roomarr[0], nullptr);
    roomarr[5].setAllExits(&roomarr[0], &roomarr[1], nullptr, nullptr);

    //getting a current room variable and ptr for it
    //lets test with the front door
    Room* currentRoom = &roomarr[0];

    //make some items
    Item bluth_banana("Banana", "A yellow fruit I like.");
    Item documents("Documents", "Some important papers the government might want.");
    Item gob_wand("Gob's Wand", "A magic wand that may or may not work.");
    Item tobias_jorts("Tobias's Jorts", "Jean shorts that are very tight and uncomfortable.");

    //add them to prospective rooms
    roomarr[1].addItem(bluth_banana.getName(), bluth_banana);
    roomarr[2].addItem(documents.getName(), documents);
    roomarr[5].addItem(gob_wand.getName(), gob_wand);
    roomarr[3].addItem(tobias_jorts.getName(), tobias_jorts);

    //cout << "You see a " << bluth_banana.getName() << ": " << bluth_banana.getDescription() << endl;

    BlockingEnemy gob("Gob", "Very lazy man", &roomarr[5], &bluth_banana);
    roomarr[5].addEnemy(&gob);

    //get user to select mode
    string mode;
    cout << "Are you playing in admin mode or regular? (a/r)" << endl;
    cin >> mode;

    //only need this check for admin, regular is already pre-prepared as false admin bool
    if (mode == "a") {

        //test by making them enter a password and compare it
        string passwordEntered;
        cout << "Enter the password for admin privileges: " << endl;
        cin >> passwordEntered;
        if (passwordEntered == adminPass) {
            admin = true;
            cout << "Admin granted!" << endl;
        }
        else {
            cout << "Wrong password, you must not be an admin" << endl;
            admin = false;
        }
    }

    cout << "Welcome to The Model Home!" << endl;
    cout << "What would you like to do?" << endl;
    (*currentRoom).printInfo(); (*currentRoom).printAllExits();

    //running logic
    bool start = true;
    while (start == true) {
        
        //keep looping command and test
        string command = getCommand();
        Command c = parseCommand(command);
        start = interpretCommand(c, currentRoom, inventory, admin, roomarr, 6);
    }
}