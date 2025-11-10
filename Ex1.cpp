#include <iostream>
#include <stdexcept>
#include <string>
using namespace std;

template<typename T>
class ArrayDyn {
    T* data;
    size_t taille;
    size_t capacite;

    void resize(size_t newCap) {
        T* newData = new T[newCap];
        for(size_t i=0;i<taille;i++) newData[i]=data[i];
        delete[] data;
        data=newData;
        capacite=newCap;
    }

public:
    ArrayDyn(size_t cap=10) : data(new T[cap]), taille(0), capacite(cap) {}
    ArrayDyn(const ArrayDyn& other) : data(new T[other.capacite]), taille(other.taille), capacite(other.capacite) {
        for(size_t i=0;i<taille;i++) data[i]=other.data[i];
    }
    ArrayDyn& operator=(const ArrayDyn& other){
        if(this==&other) return *this;
        delete[] data;
        capacite=other.capacite;
        taille=other.taille;
        data=new T[capacite];
        for(size_t i=0;i<taille;i++) data[i]=other.data[i];
        return *this;
    }
    ~ArrayDyn(){ delete[] data; }

    void push_back(const T& val){
        if(taille==capacite) resize(capacite*2);
        data[taille++]=val;
    }
    void pop_back(){ if(taille>0) taille--; }
    T& operator[](size_t index){
        if(index>=taille) throw out_of_range("Index invalide");
        return data[index];
    }
    const T& operator[](size_t index) const{
        if(index>=taille) throw out_of_range("Index invalide");
        return data[index];
    }
    size_t size() const { return taille; }

    class Iterator {
        T* ptr;
    public:
        Iterator(T* p) : ptr(p) {}
        T& operator*() { return *ptr; }
        Iterator& operator++(){ ++ptr; return *this; }
        Iterator& operator--(){ --ptr; return *this; }
        bool operator!=(const Iterator& other) const { return ptr!=other.ptr; }
    };
    Iterator begin() { return Iterator(data); }
    Iterator end() { return Iterator(data+taille); }
};

int main(){
    ArrayDyn<int> arr;
    arr.push_back(1); arr.push_back(2); arr.push_back(3);
    for(auto &e : arr) cout << e << " ";
    ArrayDyn<string> sarr;
    sarr.push_back("Hello"); sarr.push_back("World");
    for(auto &e : sarr) cout << e << " ";
}
