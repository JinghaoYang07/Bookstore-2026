#include "Repository.hpp"
#include "account.hpp"
#include <sstream>

std::string get_range(const std::string &s, int l, int r) {
    if(l > r || r >= (int)s.size()) {
        return "";
    }
    string ret = "";
    for(int i = l; i <= r; i++) {
        ret += s[i];
    }
    return ret;
}
bool check_IBSN(const std::string &str) {
    for(int i = 0; i < (int)(str.size()); i++) {
        if(str[i] < 33 || str[i] > 126) {
            return false;
        }
    }
    if((int)(str.size()) > 20 || (int)(str.size()) == 0) {
        return false;
    }
    return true;
}
bool check_name(const std::string &str) {
    for(int i = 0; i < (int)(str.size()); i++) {
        if(str[i] < 33 || str[i] > 126 || str[i] == '\"') {
            return false;
        }
    }
    if((int)(str.size()) > 60 || (int)(str.size()) == 0) {
        return false;
    }
    return true;
}
bool check_author(const std::string &str) {
    for(int i = 0; i < (int)(str.size()); i++) {
        if(str[i] < 33 || str[i] > 126 || str[i] == '\"') {
            return false;
        }
    }
    if((int)(str.size()) > 60 || (int)(str.size()) == 0) {
        return false;
    }
    return true;
}
bool check_keyword(const std::string &str) {
    for(int i = 0; i < (int)(str.size()); i++) {
        if(str[i] < 33 || str[i] > 126 || str[i] == '\"') {
            return false;
        }
    }
    if((int)(str.size()) > 60 || (int)(str.size()) == 0) {
        return false;
    }
    return true;
}
bool check_price(const std::string &str) {
    int dots = 0, number = 0;
    for(int i = 0; i < (int)(str.size()); i++) {
        if((str[i] < '0' || str[i] > '9') && str[i] != '.') {
            return false;
        }
        else {
            if(str[i] == '.') {
                dots++;
            }
            else {
                number++;
            }
        }
    }
    if(dots > 1 || number == 0) {
        return false;
    }
    if((int)(str.size()) > 13 || (int)(str.size()) == 0) {
        return false;
    }
    return true;
}
bool check_normal(const std::string &str) {
    for(int i = 0; i < (int)(str.size()); i++) {
        if((str[i] < '0' || str[i] > '9') && (str[i] < 'a' || str[i] > 'z') && (str[i] < 'A' || str[i] > 'Z') && str[i] != '_') {
            return false;
        }
    }
    if((int)(str.size()) > 30 || (int)(str.size()) == 0) {
        return false;
    }
    return true;
}
bool check_int(std::string str, int lenth) {
    if(str.size() == 0 || str.size() > lenth) {
        return false;
    }
    for(int i = 0; i < (int)(str.size()); i++) {
        if((str[i] < '0' || str[i] > '9')) {
            return false;
        }
    }
    long long ans = stoll(str);
    if(ans > 2147483647ll) {
        return false;
    }
    return true;
}
bool check_username(const std::string &str) {
    for(int i = 0; i < (int)(str.size()); i++) {
        if(str[i] < 33 || str[i] > 126) {
            return false;
        }
    }
    if((int)(str.size()) > 30 || (int)(str.size()) == 0) {
        return false;
    }
    return true;
}
bool modify_check(std::vector <std::string> vec) {
    if(vec.size() == 0) {
        return false;
    }
    for(auto str : vec) {
        if(str[0] != '-') {
            return false;
        }
        if(str[1] == 'I') {
            if(str.size() < 6) {
                return false;
            }
            if(get_range(str, 1, 4) != "ISBN") {
                return false;
            }
            if(str[5] != '=') {
                return false;
            }
            if(!check_IBSN(get_range(str, 6, (int)(str.size()) - 1))) {
                return false;
            }
        }
        else if(str[1] == 'n') {
            if(str.size() < 7) {
                return false;
            }
            if(get_range(str, 1, 4) != "name") {
                return false;
            }
            if(str[5] != '=') {
                return false;
            }
            if(str[6] != '\"' || str.back() != '\"') {
                return false;
            }
            if(!check_name(get_range(str, 7, (int)(str.size()) - 2))) {
                return false;
            }
        }
        else if(str[1] == 'a') {
            if(str.size() < 9) {
                return false;
            }
            if(get_range(str, 1, 6) != "author") {
                return false;
            }
            if(str[7] != '=') {
                return false;
            }
            if(str[8] != '\"' || str.back() != '\"') {
                return false;
            }
            if(!check_author(get_range(str, 9, (int)(str.size()) - 2))) {
                return false;
            }
        }
        else if(str[1] == 'k') {
            if(str.size() < 10) {
                return false;
            }
            if(get_range(str, 1, 7) != "keyword") {
                return false;
            }
            if(str[8] != '=') {
                return false;
            }
            if(str[9] != '\"' || str.back() != '\"') {
                return false;
            }
            if(!check_keyword(get_range(str, 10, (int)(str.size()) - 2))) {
                return false;
            }
        }
        else if(str[1] == 'p') {
            if(str.size() < 7) {
                return false;
            }
            if(get_range(str, 1, 5) != "price") {
                return false;
            }
            if(str[6] != '=') {
                return false;
            }
            if(!check_price(get_range(str, 7, (int)(str.size()) - 1))) {
                return false;
            }
        }
        else {
            return false;
        }
    }
    return true;
}
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    Users users;
    Repository books;
    std::string line;
    while(getline(std::cin, line)) {
        bool goodbye = false;
        for(auto ch : line) {
            if(ch < 32 || ch > 126) {
                goodbye = true;
                break;
            }
        }
        if(goodbye) {
            std::cout << "Invalid\n";
            continue;
        }
        std::istringstream input(line);
        std::istringstream count(line);
        std::string command;
        if(!(input >> command)) {
            continue;
        }
        int cnt = -1;
        std::string tmp;
        std::vector <std::string> vec{};
        while(count >> tmp) {
            cnt++;
            if(cnt > 0) {
                vec.push_back(tmp);
            }
        }
        if(command == "quit" || command == "exit") {
            if(cnt != 0) {
                std::cout << "Invalid\n";
                continue;
            }
            break;
        }
        else if(command == "su") {
            if(cnt != 1 && cnt != 2) {
                std::cout << "Invalid\n";
                continue;
            }
            std::string UserID, password;
            input >> UserID >> password;
            if(!check_normal(UserID) || (cnt == 2 && !check_normal(password))) {
                std::cout << "Invalid\n";
                continue;
            }
            users.su(UserID, password);
        }
        else if(command == "logout") {
            if(cnt != 0) {
                std::cout << "Invalid\n";
                continue;
            }
            users.logout();
        }
        else if(command == "register") {
            if(cnt != 3) {
                std::cout << "Invalid\n";
                continue;
            }
            std::string UserID, password, Username; 
            input >> UserID >> password >> Username;
            if(!check_normal(UserID) || !check_normal(password) || !check_username(Username)) {
                std::cout << "Invalid\n";
                continue;
            }
            users.add(UserID, password, Username);
        }
        else if(command == "passwd") {
            if(cnt != 2 && cnt != 3) {
                std::cout << "Invalid\n";
                continue;
            }
            std::string UserID, Currentpassword, Newpassword; 
            input >> UserID >> Currentpassword >> Newpassword;
            if(Newpassword == "") {
                if(!check_normal(UserID) || !check_normal(Currentpassword)) {
                    std::cout << "Invalid\n";
                    continue;
                }
                swap(Newpassword, Currentpassword);
            }
            else {
                if(!check_normal(UserID) || !check_normal(Currentpassword) || !check_normal(Newpassword)) {
                    std::cout << "Invalid\n";
                    continue;
                }
            }
            users.passwd(UserID, Newpassword, Currentpassword);
        }
        else if(command == "useradd") {
            if(cnt != 4) {
                std::cout << "Invalid\n";
                continue;
            }
            std::string UserID, password, Username, strPriviledge; 
            int Priviledge = 0;
            input >> UserID >> password >> strPriviledge >> Username;
            if(!check_normal(UserID) || !check_normal(password) || !check_username(Username) || !check_int(strPriviledge, 1)) {
                std::cout << "Invalid\n";
                continue;
            }
            Priviledge = std::stoi(strPriviledge);
            users.useradd(UserID, password, Priviledge, Username);
        }
        else if(command == "delete") {
            if(cnt != 1) {
                std::cout << "Invalid\n";
                continue;
            }
            std::string UserID;
            input >> UserID;
            if(!check_normal(UserID)) {
                std::cout << "Invalid\n";
                continue;
            }
            users.erase(UserID);
        }
        else if(command == "show") {
            std::string other;
            input >> other;
            if(other == "finance") {
                if(cnt != 1 && cnt != 2) {
                    std::cout << "Invalid\n";
                    continue;
                }
                int count = -1;
                std::string strcount;
                input >> strcount;
                if(cnt == 2 && !check_int(strcount, 10)) {
                    std::cout << "Invalid\n";
                    continue;
                }
                if(cnt == 2) {
                    count = std::stoi(strcount);
                }
                users.show_finance(count);
            }
            else {
                if(cnt != 0 && cnt != 1) {
                    std::cout << "Invalid\n";
                    continue;
                }
                if(cnt == 1 && !modify_check(vec)) {
                    std::cout << "Invalid\n";
                    continue;
                }
                users.show(other, books);
            }
        }
        else if(command == "buy") {
            if(cnt != 2) {
                std::cout << "Invalid\n";
                continue;
            }
            std::string ISBN; 
            long long Quanity = 0;
            input >> ISBN;
            if(!check_IBSN(ISBN)) {
                std::cout << "Invalid\n";
                continue;
            }
            std::string strQuanity;
            input >> strQuanity;
            if(!check_int(strQuanity, 10)) {
                std::cout << "Invalid\n";
                continue;
            }
            Quanity = std::stoi(strQuanity);
            users.buy(ISBN, Quanity, books);
        }
        else if(command == "select") {
            if(cnt != 1) {
                std::cout << "Invalid\n";
                continue;
            }
            std::string ISBN;
            input >> ISBN;
            if(!check_IBSN(ISBN)) {
                std::cout << "Invalid\n";
                continue;
            }
            users.select(ISBN, books);
        }
        else if(command == "modify") {
            if(cnt < 1 || cnt > 5) {
                std::cout << "Invalid\n";
                continue;
            }
            if(!modify_check(vec)) {
                std::cout << "Invalid\n";
                continue;
            }
            std::string req;
            getline(input, req);
            users.modify(req, books);
        }
        else if(command == "import") {
            if(cnt != 2) {
                std::cout << "Invalid\n";
                continue;
            }
            long long num;
            double TotalCost;
            std::string strnum,strTotalCost;
            input >> strnum >> strTotalCost;
            if(!check_int(strnum, 10) || !check_price(strTotalCost)) {
                std::cout << "Invalid\n";
                continue;
            }
            num = std::stoi(strnum);
            TotalCost = std::stod(strTotalCost);
            users.import(num, TotalCost, books);
        }
        else {
            std::cout << "Invalid" << '\n';
        }
    }
    return 0;
}