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
struct Base {
    int nxt_index, siz, index;
    Data mx;
    Data data[(B << 1) + 5];
    Base() = default;
    Base(std::string Index, int val) {
        nxt_index = 0;
        siz = 1, index = 0;
        data[0].val = val;
        for(int i = 0; i < (int)(Index.size()); i++) {
            data[0].s[i] = Index[i];
        }
        data[0].s[Index.size()] = '\0';
        mx = data[0];
    }
};
class BlockLinkedList {
private:
    MemoryRiver <Base> storage;
public:
    explicit BlockLinkedList(const std::string &filename) : storage(filename) {
        bool exist = false;
        {
            std::ifstream file(filename, std::ios::binary);
            exist = file.is_open();
        }
        if(!exist) {
            storage.initialise();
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
            if(base.siz + other.siz <= 2 * B) {
                base.nxt_index = other.nxt_index;
                for(int i = base.siz; i < base.siz + other.siz; i++) {
                    base.data[i] = other.data[i - base.siz];
                }
                base.siz += other.siz;
                base.mx = other.mx;
                storage.update(base, base.index);
            }
            else {
                int siz = (base.siz + other.siz) / 2;
                int siz1 = base.siz, siz2 = other.siz;
                base.siz = siz, other.siz = siz1 + siz2 - siz;
                assert(siz1 < siz);
                base.mx = other.data[siz - siz1 - 1];
                for(int i = siz1; i < siz; i++) {
                    base.data[i] = other.data[i - siz1];
                }
                int ptr = 0;
                for(int i = siz - siz1; i < siz2; i++) {
                    other.data[ptr++] = other.data[i];
                }
                storage.update(base, base.index);
                storage.update(other, other.index);
            }
        }
        else {
            // mx, data, siz, nxt_index, index
            Base other;
            int siz = base.siz;
            base.siz = siz / 2, other.siz = siz - siz / 2;
            for(int i = base.siz; i < siz; i++) {
                other.data[i - base.siz] = base.data[i];
            }
            other.mx = base.mx;
            other.nxt_index = base.nxt_index;
            other.index = storage.endpos();
            base.nxt_index = other.index;
            base.mx = base.data[base.siz - 1];
            storage.update(base, base.index);
            storage.update(other, other.index);
        }
    }
    void insert(const std::string &index, const int &val) {
        int head = 0;
        storage.get_info(head, 1);
        if(!head) {
            Base base(index, val);
            base.index = storage.endpos();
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
            storage.read(base,nw_index);
            if(!base.nxt_index || key <= base.mx) {
                int pos = -1;
                for(int i = 0; i < base.siz; i++) {
                    if(base.data[i] > key) {
                        break;
                    }
                    pos = i;
                }
                if(pos == base.siz - 1) {
                    base.mx = key;
                    base.data[base.siz] = key;
                }
                else {
                    for(int i = 0; i < base.siz - 1 - pos; i++) {
                        base.data[base.siz - i] = base.data[base.siz - i - 1];
                    }
                    base.data[pos + 1] = key;
                }
                base.siz++;
                storage.update(base, base.index);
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
                for(int i = 0; i < base.siz; i++) {
                    if(base.data[i] > key) {
                        break;
                    }
                    pos = i;
                }
                if(pos == -1 || !(base.data[pos] == key)) {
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
                        base.mx = base.data[pos - 1];
                    }
                }
                else {
                    for(int i = pos; i < base.siz - 1; i++) {
                        base.data[i] = base.data[i + 1];
                    }
                }
                base.siz--;
                storage.update(base, base.index);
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
            storage.read(base, nw_index);
            if(!find_min) {
                if(base.mx >= key_min) {
                    find_min = true;
                    int start = false;
                    bool brute_exit = false;
                    for(int i = 0; i < base.siz; i++) {
                        if(!start) {
                            if(key_min <= base.data[i]) {
                                start = true;
                            }
                        }
                        if(start) {
                            if(base.data[i] <= key_max) {
                                ret.push_back(base.data[i].val);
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
                bool brute_exit = false;
                for(int i = 0; i < base.siz; i++) {
                    if(base.data[i] <= key_max) {
                        ret.push_back(base.data[i].val);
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
        if(ret.empty()) {
            return ret;
        }
        std::vector <int> uni_vec{};
        uni_vec.push_back(ret[0]);
        for(int i = 1; i < (int)(ret.size()); i++) {
            if(ret[i] != ret[i - 1]) {
                uni_vec.push_back(ret[i]);
            }
        }
        return uni_vec;
    }
};