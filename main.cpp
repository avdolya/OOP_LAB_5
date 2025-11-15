#include <iostream>
#include "include/DoublyList.h"
#include "include/MemoryResource.h"
  

struct Person {
    int id;
    std::string name;
    double salary;
    
    Person(int i, std::string n, double s) : id(i), name(n), salary(s) {}
    
    friend std::ostream& operator<<(std::ostream& os, const Person& p) {
        return os << "[" << p.id << ", " << p.name << ", " << p.salary << "]";
    }
};


int main() {
    CustomMemoryResource mr;
    
    // Простые типы
    DoublyList<int> int_list(&mr);
    int_list.push_back(1);
    int_list.push_back(2);
    std::cout << "Добавлено 2 int\n";
    
    DoublyList<Person> person_list(&mr);
    person_list.push_back(Person(1, "Test", 100.0));
    std::cout << "Добавлен Person\n";
    return 0;
}