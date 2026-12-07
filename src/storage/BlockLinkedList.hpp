#pragma once
#include "MemoryRiver.hpp"
#include <string>
#include <cstring>
#include <cassert>
#include <vector>
#include <array>

const int B = 300, N = 1e5 + 5, M = N / B + 5;
struct Data {
    char s[65];
    int val;
    void initialise() {
        val = 0;
        std::strcpy(s, "");
    }
    bool operator < (const Data &other) const {
        int ret = strcmp(s, other.s);
        if(ret) return ret < 0;
        return val < other.val;
    }
    bool operator > (const Data &other) const {
        int ret = strcmp(s, other.s);
        if(ret) return ret > 0;
        return val > other.val;
    }
    bool operator == (const Data &other) const {
        int ret = strcmp(s, other.s);
        if(ret) return false;
        return val == other.val;
    }
    bool operator >= (const Data &other) const {
        int ret = strcmp(s, other.s);
        bool flg = false;
        if(ret) {
            flg = ret < 0;
        }
        else {
            flg = val < other.val;
        }
        return !flg;
    }
    bool operator <= (const Data &other) const {
        int ret = strcmp(s, other.s);
        bool flg = false;
        if(ret) {
            flg = ret > 0;
        }
        else {
           flg = val > other.val;
        }
        return !flg;
    }
};

struct DataSet {
    Data data[(B << 1) + 5];
    Data &operator [] (int pos)  {
        return data[pos];
    }
};
struct Base {
    int nxt_index, siz, index;
    Data mx;
    int data_index;
    Base() = default;
    Base(std::string Index, int val) {
        nxt_index = 0;
        siz = 1, index = 0;
        mx.val = val;
        for(int i = 0; i < (int)(Index.size()); i++) {
            mx.s[i] = Index[i];
        }
        mx.s[Index.size()] = '\0';
    }
};
class BlockLinkedList {
private:
    MemoryRiver <Base> storage;
    MemoryRiver <DataSet> datas;
public:
    explicit BlockLinkedList(const std::string &filename, const std::string &emanelif) : storage(filename), datas(emanelif) {
        bool exist = false;
        {
            std::ifstream file(filename, std::ios::binary);
            exist = file.is_open();
        }
        if(!exist) {
            storage.initialise();
            datas.initialise();
        }
    }
    void check_base(const Base &BASE) {
        if(B / 2 <= BASE.siz && BASE.siz <= 2 * B) {
            return ;
        }
        Base base = BASE;
        if(base.siz < B / 2) {
            if(!base.nxt_index) {
                return ;
            }
            Base other;
            storage.read(other, base.nxt_index);
            DataSet base_data, other_data;
            datas.read(base_data, base.data_index);
            datas.read(other_data, other.data_index);
            if(base.siz + other.siz <= 2 * B) {
                base.nxt_index = other.nxt_index;
                for(int i = base.siz; i < base.siz + other.siz; i++) {
                    base_data[i] = other_data[i - base.siz];
                }
                base.siz += other.siz;
                base.mx = other.mx;
                storage.update(base, base.index);
                datas.update(base_data, base.data_index);
                datas.update(other_data, other.data_index);
            }
            else {
                int siz = (base.siz + other.siz) / 2;
                int siz1 = base.siz, siz2 = other.siz;
                base.siz = siz, other.siz = siz1 + siz2 - siz;
                assert(siz1 < siz);
                base.mx = other_data[siz - siz1 - 1];
                for(int i = siz1; i < siz; i++) {
                    base_data[i] = other_data[i - siz1];
                }
                int ptr = 0;
                for(int i = siz - siz1; i < siz2; i++) {
                    other_data[ptr++] = other_data[i];
                }
                storage.update(base, base.index);
                storage.update(other, other.index);
                datas.update(base_data, base.data_index);
                datas.update(other_data, other.data_index);
            }
        }
        else {
            // mx, data, siz, nxt_index, index
            Base other;
            int siz = base.siz;
            base.siz = siz / 2, other.siz = siz - siz / 2;
            DataSet base_data, other_data;
            other.data_index = datas.endpos();
            datas.update(other_data, other.data_index);
            datas.read(base_data, base.data_index);
            for(int i = base.siz; i < siz; i++) {
                other_data[i - base.siz] = base_data[i];
            }
            other.mx = base.mx;
            other.nxt_index = base.nxt_index;
            other.index = storage.endpos();
            base.nxt_index = other.index;
            base.mx = base_data[base.siz - 1];
            storage.update(base, base.index);
            storage.update(other, other.index);
            datas.update(base_data, base.data_index);
            datas.update(other_data, other.data_index);
        }
    }
    void insert(const std::string &index, const int &val) {
        int head = 0;
        storage.get_info(head, 1);
        if(!head) {
            Base base(index, val);
            DataSet base_data;
            base_data[0] = base.mx;
            base.index = storage.endpos();
            base.data_index = datas.endpos();
            datas.update(base_data, base.data_index);
            storage.update(base, base.index);
            storage.write_info(base.index, 1);
            return ;
        }
        char str[65]="";
        for(int i = 0; i < (int)index.size(); i++) {
            str[i] = index[i];
        }
        int nw_index = head;
        Data key;
        std::strcpy(key.s, str);
        key.val = val;
        while(nw_index) {
            Base base;
            storage.read(base, nw_index);
            if(!base.nxt_index || key <= base.mx) {
                DataSet base_data;
                datas.read(base_data, base.data_index);
                int pos = -1;
                for(int i = 0; i < base.siz; i++) {
                    if(base_data[i] > key) {
                        break;
                    }
                    pos = i;
                }
                if(pos == base.siz - 1) {
                    base.mx = key;
                    base_data[base.siz] = key;
                }
                else {
                    for(int i = 0; i < base.siz - 1 - pos; i++) {
                        base_data[base.siz - i] = base_data[base.siz - i - 1];
                    }
                    base_data[pos + 1] = key;
                }
                base.siz++;
                storage.update(base, base.index);
                datas.update(base_data, base.data_index);
                check_base(base);
                break;
            }
            else {
                nw_index = base.nxt_index;
            }
        }
    }
    void erase(const std::string &index, const int &val) {
        int head = 0;
        storage.get_info(head, 1);
        if(!head) {
            return ;
        }
        char str[65]="";
        for(int i = 0; i < (int)index.size(); i++) {
            str[i] = index[i];
        }
        int nw_index = head;
        Data key;
        std::strcpy(key.s, str);
        key.val = val;
        Base cp_base;
        while(nw_index) {
            Base base;
            storage.read(base,nw_index);
            if(key <= base.mx) {
                int pos = -1;
                DataSet base_data;
                datas.read(base_data, base.data_index);
                for(int i = 0; i < base.siz; i++) {
                    if(base_data[i] > key) {
                        break;
                    }
                    pos = i;
                }
                if(pos == -1 || !(base_data[pos] == key)) {
                    break;
                }
                if(pos == base.siz - 1) {
                    if(pos == 0) {
                        if(head == nw_index) {
                            storage.write_info(base.nxt_index, 1);
                        }
                        else {
                            cp_base.nxt_index = base.nxt_index;
                            storage.update(cp_base, cp_base.index);
                        }
                        // clear head, special case
                        break;
                    }
                    if(pos) {
                        base.mx = base_data[pos - 1];
                    }
                }
                else {
                    for(int i = pos; i < base.siz - 1; i++) {
                        base_data[i] = base_data[i + 1];
                    }
                }
                base.siz--;
                storage.update(base, base.index);
                datas.update(base_data, base.data_index);
                check_base(base);
                break;
            }
            else {
                nw_index = base.nxt_index;
            }
            cp_base = base;
        }
    }
    std::vector <int> find(const std::string &index) {
        std::vector <int> ret{};
        Data key_min, key_max;
        char str[65]="";
        for(int i = 0; i < (int)index.size(); i++) {
            str[i] = index[i];
        }
        std::strcpy(key_min.s, str);
        std::strcpy(key_max.s, str);
        key_min.val = 0, key_max.val = 2147483647;
        int head = 0;
        storage.get_info(head, 1);
        if(!head) {
            return ret;
        }
        int nw_index = head;
        bool find_min = false;
        while(nw_index) {
            Base base;
            storage.read(base,nw_index);
            if(!find_min) {
                if(base.mx >= key_min) {
                    find_min = true;
                    int start = false;
                    bool brute_exit = false;
                    DataSet base_data;
                    datas.read(base_data, base.data_index);
                    for(int i = 0; i < base.siz; i++) {
                        if(!start) {
                            if(key_min <= base_data[i]) {
                                start = true;
                            }
                        }
                        if(start) {
                            if(base_data[i] <= key_max) {
                                ret.push_back(base_data[i].val);
                            }
                            else {
                                brute_exit = true;
                                break;
                            }
                        }
                    }
                    if(brute_exit) {
                        break;
                    }
                }
            }
            else {
                DataSet base_data;
                datas.read(base_data, base.data_index);
                bool brute_exit = false;
                for(int i = 0; i < base.siz; i++) {
                    if(base_data[i] <= key_max) {
                        ret.push_back(base_data[i].val);
                    }
                    else {
                        brute_exit = true;
                        break;
                    }
                }
                if(brute_exit) {
                    break;
                }
            }
            nw_index = base.nxt_index;
        }
        return ret;
    }
    std::vector <int> find_all() {
        std::vector <int> ret{};
        int head = 0;
        storage.get_info(head, 1);
        if(!head) {
            return ret;
        }
        int nw_index = head;
        bool find_min = false;
        while(nw_index) {
            Base base;
            storage.read(base,nw_index);
            DataSet base_data;
            datas.read(base_data, base.data_index);
            for(int i = 0; i < base.siz; i++) {
                ret.push_back(base_data[i].val);
            }
            nw_index = base.nxt_index;
        }
        return ret;
    }
};