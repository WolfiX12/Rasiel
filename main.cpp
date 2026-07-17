#include <iostream>
#include <cstring>
#include <cstdlib>
#include <ctime>
#include <utility>

using namespace std;

#define uint unsigned int

class String {
    char* text = nullptr;
    uint length = 0;
    uint capacity = 80;

    void ensure_capacity(uint required_capacity) {
        if (required_capacity <= capacity) return;

        uint new_capacity = capacity * 1.5 + 1;
        if (new_capacity < required_capacity) {
            new_capacity = required_capacity;
        }

        capacity = new_capacity;
        char* temp = new char[capacity];

        if (text != nullptr) {
            strcpy(temp, text);
            delete[] text;
        }

        text = temp;
    }

public:
    String() : String("", 80) {}

    String(const char* text) : String(text, 80) {}

    String(uint capacity) : String("", capacity) {}

    String(const String& original) : String(original.text, original.capacity) {}

    String(const char* text, uint capacity) {
        set_string(text, capacity);
    }

    ~String() {
        if (text != nullptr) {
            delete[] text;
            text = nullptr;
        }
    }

    String get_string() const {
        String copy = text;
        return copy;
    }

    void set_string(const char* text, uint capacity = 80) {
        length = strlen(text);

        if (capacity <= length)
            capacity = length + 1;

        this->capacity = capacity;

        delete[] this->text;
        this->text = new char[capacity];
        strcpy(this->text, text);
    }

    int get_length() const {
        return length;
    }

    int get_capacity() const {
        return capacity;
    }

    void clear() {
        text[0] = 0;
        length = 0;
    }

    void shrink_to_fit() {
        if (length + 1 <= capacity) {
            return;
        }

        capacity = length + 1;
        char* temp = new char[capacity];
        strcpy(temp, text);
        delete[] text;
        text = temp;
    }

    void print() const {
        cout << "Рядок тексту: " << text << "\n";
        cout << "Довжина: " << length << "\n";
        cout << "Резервна пам'ять: " << capacity << "\n";
    }

    void trim_to_size() {
        if (capacity == length + 1) return;
        capacity = length + 1;
        char* temp = new char[capacity];
        strcpy(temp, text);
        delete[] text;
        text = temp;
    }

    void append(const char* str) {
        uint str_len = strlen(str);
        ensure_capacity(length + str_len + 1);
        strcpy(text + length, str);
        length += str_len;
    }

    void push_back(char c) {
        ensure_capacity(length + 2);
        text[length] = c;
        text[length + 1] = '\0';
        length++;
    }

    void prepend(const char* str) {
        uint str_len = strlen(str);
        ensure_capacity(length + str_len + 1);
        for (int i = length; i >= 0; --i) {
            text[i + str_len] = text[i];
        }
        for (uint i = 0; i < str_len; ++i) {
            text[i] = str[i];
        }
        length += str_len;
    }

    void push_front(char c) {
        ensure_capacity(length + 2);
        for (int i = length; i >= 0; --i) {
            text[i + 1] = text[i];
        }
        text[0] = c;
        length++;
    }

    void insert(uint index, const char* str) {
        if (index > length) return;
        uint str_len = strlen(str);
        ensure_capacity(length + str_len + 1);
        for (int i = length; i >= (int)index; --i) {
            text[i + str_len] = text[i];
        }
        for (uint i = 0; i < str_len; ++i) {
            text[index + i] = str[i];
        }
        length += str_len;
    }

    void erase_at(uint index) {
        if (index >= length) return;
        for (uint i = index; i < length; ++i) {
            text[i] = text[i + 1];
        }
        length--;
    }

    void remove_at(uint index) {
        erase_at(index);
    }

    void remove(char c) {
        for (uint i = 0; i < length; ) {
            if (text[i] == c) {
                erase_at(i);
            } else {
                i++;
            }
        }
    }

    void pop_front() {
        if (length > 0) erase_at(0);
    }

    void pop_back() {
        if (length > 0) {
            text[length - 1] = '\0';
            length--;
        }
    }

    bool is_empty() const {
        return length == 0;
    }

    int index_of(char c) const {
        for (uint i = 0; i < length; ++i) {
            if (text[i] == c) return i;
        }
        return -1;
    }

    int last_index_of(char c) const {
        for (int i = length - 1; i >= 0; --i) {
            if (text[i] == c) return i;
        }
        return -1;
    }

    char get_at(uint index) const {
        if (index >= length) return '\0';
        return text[index];
    }

    void reverse() {
        for (uint i = 0; i < length / 2; ++i) {
            swap(text[i], text[length - 1 - i]);
        }
    }

    void sort_asc() {
        for (uint i = 0; i < length; ++i) {
            for (uint j = 0; j < length - 1 - i; ++j) {
                if (text[j] > text[j + 1]) swap(text[j], text[j + 1]);
            }
        }
    }

    void sort_desc() {
        for (uint i = 0; i < length; ++i) {
            for (uint j = 0; j < length - 1 - i; ++j) {
                if (text[j] < text[j + 1]) swap(text[j], text[j + 1]);
            }
        }
    }

    void shuffle() {
        for (uint i = 0; i < length; ++i) {
            uint rand_idx = rand() % length;
            swap(text[i], text[rand_idx]);
        }
    }

    void random_fill(uint count, char min_char = 'a', char max_char = 'z') {
        ensure_capacity(count + 1);
        length = count;
        for (uint i = 0; i < count; ++i) {
            text[i] = min_char + (rand() % (max_char - min_char + 1));
        }
        text[length] = '\0';
    }

    bool equals(const String& other) const {
        if (length != other.length) return false;
        return strcmp(text, other.text) == 0;
    }

    String clone() const {
        return String(*this);
    }
};

int main() {
    srand(time(0));

    String a;
    a.print();

    String b("Alexei");
    b.print();

    String c(75);
    c.print();

    String d("Alexasdv", 20);
    d.print();

    String e = d;
    e.print();

    b.trim_to_size();
    b.print();

    b.append(" Value");
    b.push_back('!');
    b.print();

    b.prepend("Str: ");
    b.push_front('#');
    b.print();

    b.insert(5, "idk");
    b.print();

    b.erase_at(0);
    b.print();

    b.remove('l');
    b.print();

    b.pop_front();
    b.pop_back();
    b.print();

    cout << b.is_empty() << endl;
    cout << b.index_of('V') << endl;
    cout << b.last_index_of('e') << endl;
    cout << b.get_at(2) << endl;

    b.reverse();
    b.print();

    b.sort_asc();
    b.print();

    b.sort_desc();
    b.print();

    b.shuffle();
    b.print();

    String r;
    r.random_fill(5, 'a', 'z');
    r.print();

    cout << b.equals(e) << endl;

    String cl = b.clone();
    cl.print();

    String empty;
    empty.pop_front();
    empty.pop_back();
    empty.erase_at(5);
    empty.insert(10, "err");
    cout << (int)empty.get_at(0) << endl;

    return 0;
}