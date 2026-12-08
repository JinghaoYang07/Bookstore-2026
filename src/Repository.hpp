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
    Repository() : Main("Main"), B_ISBN("B_ISBN", "D_ISBN"), 
                   B_Name("B_Name", "D_Name"), B_Author("B_Author", "D_Author"), 
                   B_Keyword("B_Keyword", "D_keyword") {
        bool exist = false;
        {
            std::ifstream file("Main", std::ios::binary);
            exist = file.is_open(); 
        }
        if(!exist) {
            Main.initialise();
        }
    }
    void copy(char* A, const std::string &B) {
        for(int i = 0; i < (int)(B.size()); i++) {
            A[i] = B[i];
        }
        A[B.size()] = '\0';
    }
    int add(std::string ISBN) {
        int index = Main.endpos();
        B_ISBN.insert(ISBN, index);
        B_Name.insert("", index);
        B_Author.insert("", index);
        B_Keyword.insert("", index);
        Book book;
        copy(book.ISBN, ISBN);
        copy(book.BookName, "");
        copy(book.Author, "");
        copy(book.Keyword, "");
        book.price = book.res = book.totalcost = 0.0;
        Main.write(book);
        return index;
    }
    bool modify(std::string req, int index) {
        std::string key_word = "";
        if(req[1] == 'I') {
            for(int i = 6; i < (int)(req.size()); i++) {
                key_word += req[i];
            }
            auto vec = B_ISBN.find(key_word);
            if(vec.size() || key_word.empty()) {
                return false;
            }
            Book book;
            Main.read(book, index);
            B_ISBN.erase(book.ISBN, index);
            B_ISBN.insert(key_word, index);
            copy(book.ISBN, key_word);
            Main.update(book, index);
        }
        else if(req[1] == 'n') {
            for(int i = 7; i < (int)(req.size()) - 1; i++) {
                key_word += req[i];
            }
            Book book;
            Main.read(book, index);
            B_Name.erase(book.BookName, index);
            B_Name.insert(key_word, index);
            copy(book.BookName, key_word);
            Main.update(book, index);
        }
        else if(req[1] == 'a') {
            for(int i = 9; i < (int)(req.size()) - 1; i++) {
                key_word += req[i];
            }
            Book book;
            Main.read(book, index);
            B_Author.erase(book.Author, index);
            B_Author.insert(key_word, index);
            copy(book.Author, key_word);
            Main.update(book, index);
        }
        else if(req[1] == 'k') {
            for(int i = 10; i < (int)(req.size()) - 1; i++) {
                key_word += req[i];
            }
            Book book;
            Main.read(book, index);
            std::vector <std::string> vec{};
            std::string nw = "";
            for(int i = 10; i < (int)(req.size()) - 1; i++) {
                if(req[i] != '|') {
                    nw += req[i];
                }
                else {
                    vec.push_back(nw);
                    nw = "";
                }
            }
            vec.push_back(nw);
            nw = "";
            std::vector <std::string> cev{};
            for(int i = 0; i < strlen(book.Keyword); i++) {
                if(book.Keyword[i] != '|') {
                    nw += book.Keyword[i];
                }
                else {
                    cev.push_back(nw);
                    nw = "";
                }
            }
            cev.push_back(nw);
            nw = "";
            for(auto nw : cev) {
                B_Keyword.erase(nw, index);
            }
            for(auto nw : vec) {
                B_Keyword.insert(nw, index);
            }
            copy(book.Keyword, key_word);
            Main.update(book, index);
        }
        else if(req[1] == 'p') {
            int key_price = 0;
            std::string str = "";
            for(int i = 7; i < (int)(req.size()); i++) {
                str += req[i];
            }
            Book book;
            Main.read(book, index);
            book.price = std::stod(str);
            Main.update(book, index);
        }
        else {
            std::cout << "Invalid\n";
        }
        return true;
    }
    void show(const std::string &req) {
        std::cout << std::fixed << std::setprecision(2);
        std::string key_word = "";
        bool chk = false;
        if(req == "") {
            std::vector <int> ret = B_ISBN.find_all();
            for(auto nw : ret) {
                Book book;
                Main.read(book, nw);
                std::cout << book.ISBN << '\t' << book.BookName << '\t' << book.Author << '\t' 
                          << book.Keyword << '\t' << book.price << '\t' << book.res << '\n';
                chk = true;
            }
        }
        else if(req[1] == 'I') {
            for(int i = 6; i < (int)(req.size()); i++) {
                key_word += req[i];
            }
            std::vector <int> ret = B_ISBN.find(key_word);
            for(auto nw : ret) {
                Book book;
                Main.read(book, nw);
                std::cout << book.ISBN << '\t' << book.BookName << '\t' << book.Author << '\t' 
                          << book.Keyword << '\t' << book.price << '\t' << book.res << '\n';
                chk = true;
            }
        }
        else if(req[1] == 'n') {
            for(int i = 7; i < (int)(req.size()) - 1; i++) {
                key_word += req[i];
            }
            std::vector <int> ret = B_Name.find(key_word);
            std::vector <Book> out;
            for(auto nw : ret) {
                Book book;
                Main.read(book, nw);
                out.push_back(book);
            }
            sort(out.begin(), out.end());
            for(auto book : out) {
                std::cout << book.ISBN << '\t' << book.BookName << '\t' << book.Author << '\t' 
                          << book.Keyword << '\t' << book.price << '\t' << book.res << '\n';
                chk = true;
            }
        }
        else if(req[1] == 'a') {
            for(int i = 9; i < (int)(req.size()) - 1; i++) {
                key_word += req[i];
            }
            std::vector <int> ret = B_Author.find(key_word);
            std::vector <Book> out;
            for(auto nw : ret) {
                Book book;
                Main.read(book, nw);
                out.push_back(book);
            }
            sort(out.begin(), out.end());
            for(auto book : out) {
                std::cout << book.ISBN << '\t' << book.BookName << '\t' << book.Author << '\t' 
                          << book.Keyword << '\t' << book.price << '\t' << book.res << '\n';
                chk = true;
            }
        }
        else if(req[1] == 'k') {
            for(int i = 10; i < (int)(req.size()) - 1; i++) {
                key_word += req[i];
            }
            std::vector <int> ret = B_Keyword.find(key_word);
            std::vector <Book> out;
            for(auto nw : ret) {
                Book book;
                Main.read(book, nw);
                out.push_back(book);
            }
            sort(out.begin(), out.end());
            for(auto book : out) {
                std::cout << book.ISBN << '\t' << book.BookName << '\t' << book.Author << '\t' 
                          << book.Keyword << '\t' << book.price << '\t' << book.res << '\n';
                chk = true;
            }
        }
        else {
            std::cout << "Invalid\n";
            return ;
        }
        if(!chk) {
            std::cout << '\n';
        }
    }
    std::array<double,2> buy(const std::string &ISBN, const long long &num) {
        auto ret = B_ISBN.find(ISBN);
        if(ret.size() == 0 || ret.size() > 1 || num <= 0) {
            std::cout << "Invalid\n";
            return {-1, -1};
        }
        Book book;
        Main.read(book, ret[0]);
        if(book.res < num) {
            std::cout << "Invalid\n";
            return {-1, -1};
        }
        book.res -= num;
        Main.update(book, ret[0]);
        std::cout << std::fixed << std::setprecision(2) << 1.0 * num * book.price << '\n';
        return {1.0 * num * book.price, 0.0};
    }
    friend class Users;
};