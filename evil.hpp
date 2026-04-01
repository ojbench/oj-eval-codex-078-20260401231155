// Evil class implementation per problem statement
#ifndef EVIL_HPP
#define EVIL_HPP

#include <iostream>
using namespace std;

class Evil{
private:
    int st, ed, val;
    int *data;

public:
    // Default constructor
    Evil() : st(0), ed(0), val(0), data(nullptr) {
        data = new int[1];
        data[0] = 0;
    }

    // Parameterized constructor
    Evil(int s, int e, int v) : st(s), ed(e), val(v), data(nullptr) {
        int len = (ed - st + 1);
        if (len < 1) len = 1; // safety, though inputs should satisfy st<=ed
        data = new int[len];
        for (int i = 0; i < len; ++i) data[i] = 0;
    }

    // Copy constructor (deep copy)
    Evil(const Evil &other) : st(other.st), ed(other.ed), val(other.val), data(nullptr) {
        int len = (ed - st + 1);
        if (len < 1) len = 1;
        data = new int[len];
        for (int i = 0; i < len; ++i) data[i] = other.data[i];
    }

    // Subscript operator overload (non-const)
    int &operator[](int i) {
        int len = ed - st + 1;
        if (i < st || i > ed) {
            return data[0];
        }
        return data[i - st];
    }

    // Subscript operator overload (const) for reading
    const int &operator[](int i) const {
        if (i < st || i > ed) {
            return data[0];
        }
        return data[i - st];
    }

    // Assignment operator overload (deep copy)
    Evil &operator=(const Evil &other) {
        if (this == &other) return *this;
        // Free current data
        delete[] data;
        // Copy basics
        st = other.st;
        ed = other.ed;
        val = other.val;
        // Allocate and copy data
        int len = ed - st + 1;
        if (len < 1) len = 1;
        data = new int[len];
        for (int i = 0; i < len; ++i) data[i] = other.data[i];
        return *this;
    }

    // Prefix ++
    Evil &operator++() {
        ++val;
        return *this;
    }

    // Postfix ++
    Evil operator++(int) {
        Evil tmp(*this);
        ++val;
        return tmp;
    }

    // Output operator overload
    friend ostream &operator<<(ostream &os, const Evil &e) {
        os << e.val << " ";
        int len = e.ed - e.st + 1;
        if (len < 1) len = 1;
        for (int i = 0; i < len; ++i) {
            os << e.data[i] << " ";
        }
        os << '\n';
        return os;
    }

    // Destructor
    ~Evil() {
        delete[] data;
        data = nullptr;
    }

    void Print(){
        cout << val << " ";
        for(int i = 0;i < ed-st+1;++i)
            cout << data[i] <<" ";
        cout << endl;
    }
};

#endif//EVIL_HPP

