#pragma once
//Written by: Sawyer 4/6/26
//Adventure game item class

#include <iostream>
#include <string>
#include <map>
using namespace std;

class Item {
private:
    //just has name and description
    string name;
    string description;
public:
    Item();

    //additions constr, passes name and description 
    Item(string n, string d);
    //get funcs
    string getName();

    string getDescription();
};