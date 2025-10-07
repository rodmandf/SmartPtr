#include "SmartPtr.h"
#include <iostream>
#include <vector>

class Person {
public:
    std::string name;
    int age;

    Person(const std::string& n, int a) : name(n), age(a) {
        std::cout << "Made a Person: " << name << ", " << age << " years" << std::endl;
    }

    ~Person() {
        std::cout << "Person deleted: " << name << std::endl;
    }

    void introduce() {
        std::cout << "Hi! I am " << name << ", I'm " << age << " years old." << std::endl;
    }
};

template<typename T>
class SimpleList {
private:
    struct Node {
        T data;
        SmrtPtr<Node> next;

        Node(const T& value) : data(value), next() {}
    };

    SmrtPtr<Node> head;
    size_t size;

public:
    SimpleList() : head(), size(0) {}

    void push_front(const T& value) {
        SmrtPtr<Node> new_node = make_smart<Node>(value);
        new_node->next = head;
        head = new_node;
        size++;
    }

    void print() const {
        SmrtPtr<Node> current = head;
        std::cout << "List: ";
        while (current) {
            std::cout << current->data << " ";
            current = current->next;
        }
        std::cout << std::endl;
    }

    size_t get_size() const { return size; }
    bool empty() const { return size == 0; }
};

int main() {
    std::cout << "=== SmrtPtr Usage Example ===" << std::endl;

    {
        std::cout << "1. Creating and using smart pointers:" << std::endl;

        SmrtPtr<Person> person1 = make_smart<Person>("Alice", 25);
        person1->introduce();

        std::cout << "Reference count for person1: " << person1.use_count() << std::endl;

        {
            SmrtPtr<Person> person2 = person1;
            std::cout << "Reference count after copying: " << person1.use_count() << std::endl;

            person2->introduce();
        }

        std::cout << "Reference count after person2 destruction: " << person1.use_count() << std::endl;
    }

    {
        std::cout << "2. Using with container:" << std::endl;

        SimpleList<int> list;
        list.push_front(10);
        list.push_front(20);
        list.push_front(30);

        list.print();
        std::cout << "List size: " << list.get_size() << std::endl;
    }

    {
        std::cout << "3. Array of smart pointers:" << std::endl;

        std::vector<SmrtPtr<Person>> people;
        people.push_back(make_smart<Person>("Bob", 30));
        people.push_back(make_smart<Person>("Charlie", 35));
        people.push_back(make_smart<Person>("Dave", 28));

        std::cout << "People introduction:" << std::endl;
        for (const auto& person : people) {
            person->introduce();
        }
    }
    std::cout << "=== Example completed ===" << std::endl;
    return 0;
}