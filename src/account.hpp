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
    void su(const std::string &User_ID, const std::string &Password = "") {
        if(Password == "") {
            User user;
            auto ret = B_ID.find(User_ID);
            if(ret.size() == 0) {
                std::cout << "Invalid\n";
                return ;
            }
            assert(ret.size() == 1);
            Main.read(user, ret[0]);
            if(now_prv() <= user.Privilage) {
                std::cout << "Invalid\n";
                return ;
            }
            stack.push_back(user);
            choice.push_back(0);
            return ;
        }
        User user;
        auto ret = B_ID.find(User_ID);
        if(ret.size() == 0) {
            std::cout << "Invalid\n";
            return ;
        }
        assert(ret.size() == 1);
        Main.read(user, ret[0]);
        char pwd[31] = "";
        for(int i = 0; i < (int)Password.size(); i++) {
            pwd[i] = Password[i];
        }
        if(std::strcmp(user.Password, pwd)) {
            std::cout << "Invalid\n";
            return ;
        }
        stack.push_back(user);
        choice.push_back(0);
    }
    void logout() {
        if(stack.empty()) {
            std::cout << "Invalid\n";
            return ;
        }
        stack.pop_back();
        choice.pop_back();
    }
    void add(const std::string &UserID, const std::string &Password, const std::string &Username) {
        auto ret = B_ID.find(UserID);
        if(ret.size()) {
            std::cout << "Invalid\n";
            return ;
        }
        User user;
        copy(user.ID, UserID), copy(user.Password, Password), copy(user.Name, Username);
        user.Privilage = 1;
        int index = Main.endpos();
        Main.write(user);
        B_ID.insert(UserID, index);
    }
    void passwd(const std::string &UserID, const std::string &NewPassword, const std::string &CurrentPassword = "") {
        if(now_prv() == 0) {
            std::cout << "Invalid\n";
            return ;
        }
        if(CurrentPassword == "") {
            if(now_prv() != 7) {
                std::cout << "Invalid\n";
                return ;
            }
            User user;
            auto ret = B_ID.find(UserID);
            if(ret.size() == 0) {
                std::cout << "Invalid\n";
                return ;
            }
            assert(ret.size() == 1);
            Main.read(user, ret[0]);
            copy(user.Password, NewPassword);
            Main.update(user, ret[0]);
            return ;
        }
        User user;
        auto ret = B_ID.find(UserID);
        if(ret.size() == 0) {
            std::cout << "Invalid\n";
            return ;
        }
        assert(ret.size() == 1);
        Main.read(user, ret[0]);
        char pwd[31] = "";
        for(int i = 0; i < (int)CurrentPassword.size(); i++) {
            pwd[i] = CurrentPassword[i];
        }
        if(std::strcmp(user.Password, pwd)) {
            std::cout << "Invalid\n";
            return ;
        }
        copy(user.Password, NewPassword);
        Main.update(user, ret[0]);
    }
    void useradd(const std::string &UserID, const std::string &Password, const int &Privilege, const std::string &Username) {
        if(now_prv() <= Privilege || Privilege == 0) {
            std::cout << "Invalid\n";
            return ;
        }
        if(Privilege != 1 && Privilege != 3 && Privilege != 7) {
            std::cout << "Invalid\n";
            return ;
        }
        auto ret = B_ID.find(UserID);
        if(ret.size()) {
            std::cout << "Invalid\n";
            return ;
        }
        User user;
        copy(user.ID, UserID), copy(user.Password, Password), copy(user.Name, Username);
        user.Privilage = Privilege;
        int index = Main.endpos();
        Main.write(user);
        B_ID.insert(UserID, index);
    }
    void erase(const std::string &UserID) {
        if(now_prv() != 7) {
            std::cout << "Invalid\n";
            return ;
        }
        for(auto nw : stack) {
            if(nw.ID == UserID) {
                std::cout << "Invalid\n";
                return ;
            }
        }
        User user;
        auto ret = B_ID.find(UserID);
        if(ret.size() == 0) {
            std::cout << "Invalid\n";
            return ;
        }
        assert(ret.size() == 1);
        Main.read(user, ret[0]);
        B_ID.erase(user.ID, ret[0]);
    }
    void select(std::string ISBN, Repository &Books) {
        if(now_prv() < 3) {
            std::cout << "Invalid\n";
            return ;
        }
        if(stack.empty()) {
            std::cout << "Invalid\n";
            return ;
        }
        auto ret = Books.B_ISBN.find(ISBN);
        if(ret.size() > 1) {
            std::cout << "Invalid\n";
            return ;
        }
        if(ret.size() == 0) {
            choice.back() = Books.add(ISBN);
            return ;
        }
        choice.back() = ret[0];
    }
    void modify(std::string req, Repository &Books) {
        if(now_prv() < 3) {
            std::cout << "Invalid\n";
            return ;
        }
        if(stack.empty()) {
            std::cout << "Invalid\n";
            return ;
        }
        if(choice.back() == 0) {
            std::cout << "Invalid\n";
            return ;
        }
        std::string reqI = "", reqn = "", reqa = "", reqk = "", reqp = "";
        int ptr = 0, count = 0;
        bool special = false;
        std::string nw_s = "";
        req += " ";
        while(ptr < (int)(req.size())) {
            if((req[ptr] == '-' && (ptr == 0 || req[ptr - 1] == ' ') && count == 0) ||
              (req[ptr] == '\"' && req[ptr + 1] ==  ' ' && count == 1 && !special)) {
                if(req[ptr] == '-') {
                    if(req[ptr + 1] == 'I' || req[ptr + 1] == 'p') {
                        special = true;
                    }
                }
                count++;
            }
            if(special && req[ptr] == ' ') {
                if(nw_s[1] == 'I') {
                    if(reqI != "") {
                        std::cout << "Invalid\n";
                        return ;
                    }
                    reqI = nw_s;
                    special = false, count = 0;
                    nw_s = "";
                }
                else if(nw_s[1] == 'p') {
                    if(reqp != "") {
                        std::cout << "Invalid\n";
                        return ;
                    }
                    reqp = nw_s;
                    special = false, count = 0;
                    nw_s = "";
                }
                else {
                    std::cout << "Invalid\n";
                    return ;
                }
            }
            if(count) {
                nw_s += req[ptr];
            }
            if(count == 2) {
                if(nw_s[1] == 'n') {
                    if(reqn != "") {
                        std::cout << "Invalid\n";
                        return ;
                    }
                    reqn = nw_s;
                }
                else if(nw_s[1] == 'a') {
                    if(reqa != "") {
                        std::cout << "Invalid\n";
                        return ;
                    }
                    reqa = nw_s;
                }
                else if(nw_s[1] == 'k') {
                    if(reqk != "") {
                        std::cout << "Invalid\n";
                        return ;
                    }
                    reqk = nw_s;
                }
                else {
                    std::cout << "Invalid\n";
                    return ;
                }
                special = false, count = 0;
                nw_s = "";
            }
            ++ptr;
        }
        Book book;
        Books.Main.read(book, choice.back());
        if(reqI.size() == 6) {
            std::cout << "Invalid\n";
            return ;
        }
        if(reqn.size() == 8) {
            std::cout << "Invalid\n";
            return ;
        }
        if(reqa.size() == 10) {
            std::cout << "Invalid\n";
            return ;
        }
        if(reqk.size() == 11) {
            std::cout << "Invalid\n";
            return ;
        }
        if(reqp.size() == 7) {
            std::cout << "Invalid\n";
            return ;
        }
        if(reqk != "") {
            std::vector <std::string> vec{};
            std::string nw = "";
            for(int i = 10; i < (int)(reqk.size()) - 1; i++) {
                if(reqk[i] != '|') {
                    nw += reqk[i];
                }
                else {
                    if(nw == "") {
                        std::cout << "Invalid\n";
                        return ;
                    }
                    vec.push_back(nw);
                    nw = "";
                }
            }
            if(nw == "") {
                std::cout << "Invalid\n";
                return ;
            }
            vec.push_back(nw);
            nw = "";
            sort(vec.begin(), vec.end());
            for(int i = 1; i < (int)(vec.size()); i++) {
                if(vec[i] == vec[i - 1]) {
                    std::cout << "Invalid\n";
                    return ;
                }
            }
        }
        bool chk = false;
        if(reqI != "") {
            if(!Books.modify(reqI, choice.back())) {
                std::cout << "Invalid\n";
                return ;
            }
            chk = true;
        }
        if(reqn != "") {
            Books.modify(reqn, choice.back());
            chk = true;
        }
        if(reqa != "") {
            Books.modify(reqa, choice.back());
            chk = true;
        }
        if(reqk != "") {
            Books.modify(reqk, choice.back());
            chk = true;
        }
        if(reqp != "") {
            Books.modify(reqp, choice.back());
            chk = true;
        }
    }
    void import(const int &Quantity, const double &TotalCost, Repository &Books) {
        if(now_prv() < 3) {
            std::cout << "Invalid\n";
            return ;
        }
        if(stack.empty()) {
            std::cout << "Invalid\n";
            return ;
        }
        if(choice.back() == 0 || Quantity <= 0 || TotalCost <= 0) {
            std::cout << "Invalid\n";
            return ;
        }
        Book book;
        Books.Main.read(book, choice.back());
        book.totalcost += TotalCost;
        book.res += Quantity;
        Books.Main.update(book, choice.back());
        int count = 0;
        Logs.get_info(count, 1);
        std::array <double,2> ret = {0.0, TotalCost};
        if(count) {
            std::array <double,2> log;
            Logs.read(log, Logs.endpos() - sizeof(std::array<double,2>));
            ret[0] += log[0], ret[1] += log[1];
        }
        count++;
        Logs.write_info(count, 1);
        Logs.write(ret);
    }
    void show(const std::string &req, Repository &Books) {
        if(now_prv() < 1) {
            std::cout << "Invalid\n";
            return ;
        }
        if(req == "") {
            Books.show(req);
            return ;
        }
        if(req[1] == 'I' && req.size() == 6) {
            std::cout << "Invalid\n";
            return ;
        }
        if(req[1] == 'n' && req.size() == 8) {
            std::cout << "Invalid\n";
            return ;
        }
        if(req[1] == 'a' && req.size() == 10) {
            std::cout << "Invalid\n";
            return ;
        }
        if(req[1] == 'k' && req.size() == 11) {
            std::cout << "Invalid\n";
            return ;
        }
        if(req[1] == 'k') {
            for(int i = 0; i < (int(req.size())); i++) {
                if(req[i] == '|') {
                    std::cout << "Invalid\n";
                    return ;
                }
            }
        }
        Books.show(req);
    }
    void buy(const std::string &ISBN, const long long &num, Repository &Books) {
        if(now_prv() < 1) {
            std::cout << "Invalid\n";
            return ;
        }
        std::array <double,2> ret = Books.buy(ISBN, num);
        if(ret[0] < 0 || ret[1] < 0) {
            return ;
        }
        int count = 0;
        Logs.get_info(count, 1);
        if(count) {
            std::array <double,2> log;
            Logs.read(log, Logs.endpos() - sizeof(std::array<double,2>));
            ret[0] += log[0], ret[1] += log[1];
        }
        count++;
        Logs.write_info(count, 1);
        Logs.write(ret);
    }
    void show_finance(int need = -1) {
        if(now_prv() != 7) {
            std::cout << "Invalid\n";
            return ;
        }
        if(need == 0) {
            std::cout << '\n';
            return ;
        }
        int count = 0;
        Logs.get_info(count, 1);
        if(need > count) {
            std::cout << "Invalid\n";
            return ;
        }
        std::cout << std::fixed << std::setprecision(2);
        if(count == 0) {
            std::cout << "+ " << 0.0 << " - " << 0.0 << '\n';
            return ;
        }
        if(need == -1 || need == count) {
            std::array <double,2> log;
            Logs.read(log, Logs.endpos() - sizeof(std::array<double,2>));
            std::cout << "+ " << log[0] << " - " << log[1] << '\n';
            return ;
        }
        std::array <double,2> log1, log2;
        Logs.read(log2, Logs.endpos() - sizeof(std::array<double,2>));
        Logs.read(log1, Logs.endpos() - (need + 1) * sizeof(std::array<double,2>));
        std::cout << "+ " << (log2[0] - log1[0]) << " - " << (log2[1] - log1[1]) << '\n';
    }
};