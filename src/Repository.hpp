#pragma once
#include "storage/BlockLinkedList.hpp"
#include "storage/MemoryRiver.hpp"
#include <iomanip>
#include <iostream>
#include <algorithm>
/*

*/
struct Book {
    double price, totalcost;
    long long res;
    char ISBN[21], BookName[61], Author[61];
    char Keyword[61];
    bool operator < (const Book &other) const {
        return std::strcmp(ISBN, other.ISBN) < 0;
    }
};
class Repository {
private:
    MemoryRiver <Book> Main;
    BlockLinkedList B_ISBN, B_Name, B_Author, B_Keyword;
public:
    Repository();
    void copy(char* A, const std::string &B);
    int add(std::string ISBN);
    bool modify(std::string req, int index);
    void show(const std::string &req);
    std::array<double,2> buy(const std::string &ISBN, const long long &num);
    friend class Users;
};