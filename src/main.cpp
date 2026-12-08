#include "Repository.hpp"
#include "account.hpp"
#include <sstream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    Users users;
    Repository books;
    std::string line;
    while(getline(std::cin, line)) {
        std::istringstream input(line);
        std::string command;
        if(!(input >> command)) {
            continue;
        }
        if(command == "quit" || command == "exit") {
            break;
        }
        else if(command == "su") {
            std::string UserID, password;
            input >> UserID >> password;
            users.su(UserID, password);
        }
        else if(command == "logout") {
            users.logout();
        }
        else if(command == "register") {
            std::string UserID, password, Username; 
            input >> UserID >> password >> Username;
            users.add(UserID, password, Username);
        }
        else if(command == "passwd") {
            std::string UserID, Currentpassword, Newpassword; 
            input >> UserID >> Currentpassword >> Newpassword;
            if(Newpassword == "") {
                swap(Newpassword, Currentpassword);
            }
            users.passwd(UserID, Newpassword, Currentpassword);
        }
        else if(command == "useradd") {
            std::string UserID, password, Username; 
            int Priviledge = 0;
            input >> UserID >> password >> Priviledge >> Username;
            users.useradd(UserID, password, Priviledge, Username);
        }
        else if(command == "delete") {
            std::string UserID;
            input >> UserID;
            users.erase(UserID);
        }
        else if(command == "show") {
            std::string other;
            input >> other;
            if(other == "finance") {
                int count = -1;
                input >> count;
                users.show_finance(count);
            }
            else {
                users.show(other, books);
            }
        }
        else if(command == "buy") {
            std::string ISBN; 
            long long Quanity = 0;
            input >> ISBN >> Quanity;
            users.buy(ISBN, Quanity, books);
        }
        else if(command == "select") {
            std::string ISBN;
            input >> ISBN;
            users.select(ISBN, books);
        }
        else if(command == "modify") {
            std::string req;
            getline(input, req);
            users.modify(req, books);
        }
        else if(command == "import") {
            long long num;
            double TotalCost;
            input >> num >> TotalCost;
            users.import(num, TotalCost, books);
        }
        else {
            std::cout << "Invalid" << '\n';
        }
    }
    return 0;
}