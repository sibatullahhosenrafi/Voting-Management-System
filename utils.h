#ifndef UTILS_H
#define UTILS_H

#include <iostream>
#include <string>
#include <conio.h>
#include <vector>
using namespace std;

// Template function
template<typename T>
void displayAllItems(vector<T>& items) {
    for ( auto& item : items) {
        item.displayInfo();
    }
}

// Password function
string getHiddenPassword(const string& prompt = "Enter Password: ");

#endif
