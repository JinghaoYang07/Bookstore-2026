#pragma once
#include "Repository.hpp"
#include <iostream>
/*

*/
struct User {
    int Privilage;
    char ID[31], Password[31], Name[31];
};
class Users {
private:
    MemoryRiver <User> Main;
    MemoryRiver <std::array<double,2>> Logs;
    BlockLinkedList B_ID;
    std::vector <User> stack;
    std::vector <int> choice;
public:
    void copy(char* A, const std::string &B);
    Users();
    int now_prv();
    void su(const std::string &User_ID, const std::string &Password = "");
    void logout();
    void add(const std::string &UserID, const std::string &Password, const std::string &Username);
    void passwd(const std::string &UserID, const std::string &NewPassword, const std::string &CurrentPassword = "");
    void useradd(const std::string &UserID, const std::string &Password, const int &Privilege, const std::string &Username);
    void erase(const std::string &UserID);
    void select(std::string ISBN, Repository &Books);
    void modify(std::string req, Repository &Books);
    void import(const int &Quantity, const double &TotalCost, Repository &Books);
    void show(const std::string &req, Repository &Books);
    void buy(const std::string &ISBN, const long long &num, Repository &Books);
    void show_finance(int need = -1);
};