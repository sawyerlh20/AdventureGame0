//Written by: Sawyer 4/6/26
//Adventure game item class

#include "item.h"
#include <iostream>
#include <string>
#include <map>
using namespace std;

//default constr
Item::Item() {
    name = "Unknown Item";
    description = "No Description";
}
//additions constr, passes name and description 
Item::Item(string n, string d) {
    name = n;
    description = d;
}
//get funcs
string Item::getName() {
    return name;
}
string Item::getDescription() {
    return description;
}
