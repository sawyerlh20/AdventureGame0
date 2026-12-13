#include "enemy.h"
#include <iostream>
#include <string>
#include <map>
using namespace std;

Enemy::Enemy() {
	name = "Unknown Character";
	description = "No Description";
}

//additions constr, passes name and description 
Enemy::Enemy(string n, string d) {
	name = n;
	description = d;
}
//get funcs
string Enemy::getName() {
	return name;
}
void Enemy::display() {
	cout << "Description: " << description << endl;
}

//constructor
BlockingEnemy::BlockingEnemy(string n, string d, Room* block, Item* key)
	: Enemy(n, d) {
	blockptr = block;
	keyItem = key;
}

//override func
void BlockingEnemy::display() {
	cout << "Description: " << description << endl;
	cout << "It seems like this family member is hiding something..." << endl;
}

string BlockingEnemy::getItemNecessary() {
	return (*keyItem).getName();
}

