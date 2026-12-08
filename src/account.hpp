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
    void copy(char* A, const std::string &B) {
        for(int i = 0; i < (int)(B.size()); i++) {
            A[i] = B[i];
        }
        A[B.size()] = '\0';
    }
    Users() : Main("Main1"), Logs("Logs"), B_ID("B_ID1", "D_ID1") {
        bool exist = false;
        {
            std::ifstream file("Main1", std::ios::binary);
            exist = file.is_open();
        }
        if(!exist) {
            Main.initialise();
            User user;
            copy(user.ID, "root");
            copy(user.Name, "master");
            copy(user.Password, "sjtu");
            user.Privilage = 7;
            int index = Main.endpos();
            Main.write(user);
            B_ID.insert(user.ID, index);
        }
        exist = false;
        {
            std::ifstream file("Logs", std::ios::binary);
            exist = file.is_open();
        }
        if(!exist) {
            Logs.initialise();
        }
    }
    int now_prv() {
        if(stack.empty()) {
            return 0;
        }
        return stack.back().Privilage;
    }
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