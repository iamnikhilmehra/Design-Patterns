/*
A Singleton is a design pattern that ensures a class has only one instance throughout the lifetime of a program. The single instance is shared wherever it is needed, providing centralized control over object creation.

Prevents multiple instances of the same class from being created.
Simplifies the management of shared resources across an application.

*/
#include <iostream>
using namespace std;

class Singleton {

private:

    Singleton() {}

public:

    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;

    static Singleton& getInstance()
    {
        static Singleton instance;
        return instance;
    }

    void display()
    {
        cout << "Singleton Instance\n";
    }
};

int main()
{
    Singleton& s1 = Singleton::getInstance();
    Singleton& s2 = Singleton::getInstance();

    s1.display();

    cout << "Address of s1: " << &s1 << endl;
    cout << "Address of s2: " << &s2 << endl;
    /*
    Output:
    Singleton Instance
    Address of s1: 0x404192
    Address of s2: 0x404192
    */
    
    return 0;
}

/*
Applications
Singleton is useful whenever a single shared object is required across the application.

Managing application-wide configuration settings.
Implementing logging systems.
Managing database connections.
Creating cache managers.
Best Practices
Follow these recommendations while implementing a Singleton.

Prefer Meyers' Singleton in modern C++ applications.
Delete both the copy constructor and copy assignment operator.
Avoid manual memory management whenever possible.
Use Singleton only when a single shared instance is actually required.
*/