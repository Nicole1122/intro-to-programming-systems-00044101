#include <stdio.h>
#include <iostream>
using namespace std;


struct C {
    int c;
    //C() { cout << "C::C()" << endl; }
    C(const int& c) : c(c) { cout << "A::A(C&)" << endl; }
    ~C() { cout << "C::~C()" << endl; }

};

struct D : public C {
    D() { cout << "D::D()" << endl; }
    ~D() { cout << "D::~D()" << endl; }
};

struct A {
    C c;
    //A() { cout << "A::A()" << endl; }
    A(const C& c) : c(c) { cout << "A::A(C&)" << endl; }
    virtual ~A() { cout << "A::~A()" << endl; }
};

struct B : public A {
    //A* a;
    B() { cout << "B::B()" << endl; }
    //B(const C& c) : A(c) { cout << "B::B(C&)" << endl; }
    ~B() { cout << "B::~B()" << endl; }
};

int main() {
    C* c = new D();
    cout << "----" << endl;
   // B* b = new B(*c);
    cout << "----" << endl;
   //delete b;
    cout << "----" << endl;
    delete c;
}

