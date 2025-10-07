#include "SmartPtr.h"
#include <cassert>
#include <iostream>
#include <vector>
#include <chrono>

class TestObject {
public:
    int value;
    static int created_count;
    static int destroyed_count;

    TestObject(int val = 0) : value(val) {
        created_count++;
    }

    ~TestObject() {
        destroyed_count++;
    }

    static void reset_counters() {
        created_count = 0;
        destroyed_count = 0;
    }
};

int TestObject::created_count = 0;
int TestObject::destroyed_count = 0;

class Base {
public:
    int base_value;
    Base(int val = 0) : base_value(val) {}
    virtual ~Base() = default;
};

class Derived : public Base {
public:
    int derived_value;
    Derived(int base_val = 0, int derived_val = 0) 
        : Base(base_val), derived_value(derived_val) {}
};

void test_basic_functionality() {
    std::cout << "Test 1: Base ";

    TestObject::reset_counters();

    {
        SmrtPtr<TestObject> ptr1 = make_smart<TestObject>(42);
        assert(ptr1.get() != nullptr);
        assert(ptr1->value == 42);
        assert((*ptr1).value == 42);
        assert(ptr1.use_count() == 1);
        assert(!ptr1.is_null());
        assert(ptr1);

        {
            SmrtPtr<TestObject> ptr2 = ptr1;
            assert(ptr1.use_count() == 2);
            assert(ptr2.use_count() == 2);
            assert(ptr1->value == ptr2->value);
            assert(ptr1 == ptr2);
            assert(!(ptr1 != ptr2));
        }
        assert(ptr1.use_count() == 1);
    }

    assert(TestObject::created_count == 1);
    assert(TestObject::destroyed_count == 1);

    std::cout << "DONE" << std::endl;
}

void test_assignment_operator() {
    std::cout << "Test 2: Operators ";

    TestObject::reset_counters();

    {
        SmrtPtr<TestObject> ptr1 = make_smart<TestObject>(100);
        SmrtPtr<TestObject> ptr2 = make_smart<TestObject>(200);

        assert(ptr1->value == 100);
        assert(ptr2->value == 200);
        assert(ptr1.use_count() == 1);
        assert(ptr2.use_count() == 1);

        ptr2 = ptr1;
        assert(ptr1.use_count() == 2);
        assert(ptr2.use_count() == 2);
        assert(ptr1->value == 100);
        assert(ptr2->value == 100);

        ptr1 = ptr1;
        assert(ptr1.use_count() == 2);
        assert(ptr1->value == 100);
    }

    assert(TestObject::created_count == 2);
    assert(TestObject::destroyed_count == 2);

    std::cout << "DONE" << std::endl;
}


void test_reset_functionality() {
    std::cout << "Test 3: Reset ";

    TestObject::reset_counters();

    {
        SmrtPtr<TestObject> ptr1 = make_smart<TestObject>(300);
        assert(ptr1.use_count() == 1);
        assert(ptr1->value == 300);

        SmrtPtr<TestObject> ptr2 = ptr1;
        assert(ptr1.use_count() == 2);

        ptr1.reset();
        assert(ptr1.is_null());
        assert(ptr1.use_count() == 0);
        assert(ptr2.use_count() == 1);
        assert(ptr2->value == 300);

        ptr1.reset(new TestObject(400));
        assert(ptr1->value == 400);
        assert(ptr1.use_count() == 1);
        assert(ptr2->value == 300);
        assert(ptr2.use_count() == 1);
    }

    assert(TestObject::created_count == 2);
    assert(TestObject::destroyed_count == 2);

    std::cout << "DONE" << std::endl;
}

void test_empty_pointer() {
    std::cout << "Test 4: Nullptr ";

    SmrtPtr<TestObject> empty_ptr;
    assert(empty_ptr.is_null());
    assert(empty_ptr.get() == nullptr);
    assert(empty_ptr.use_count() == 0);
    assert(!empty_ptr);

    SmrtPtr<TestObject> ptr1 = make_smart<TestObject>(500);
    empty_ptr = ptr1;
    assert(!empty_ptr.is_null());
    assert(empty_ptr->value == 500);
    assert(empty_ptr.use_count() == 2);

    SmrtPtr<TestObject> null_ptr;
    assert(null_ptr.get() == nullptr);

    std::cout << "DONE" << std::endl;
}

void test_multiple_copies() {
    std::cout << "Test 5: Copies ";

    TestObject::reset_counters();

    {
        SmrtPtr<TestObject> original = make_smart<TestObject>(777);
        std::vector<SmrtPtr<TestObject>> copies;

        for (int i = 0; i < 10; ++i) {
            copies.push_back(original);
        }

        assert(original.use_count() == 11);

        for (const auto& copy : copies) {
            assert(copy->value == 777);
            assert(copy.use_count() == 11);
            assert(copy.get() == original.get());
        }

        copies.erase(copies.begin(), copies.begin() + 5);
        assert(original.use_count() == 6);
    }

    assert(TestObject::created_count == 1);
    assert(TestObject::destroyed_count == 1);

    std::cout << "DONE" << std::endl;
}


int main() {
    std::cout << "======================================" << std::endl;
    std::cout << "Testing SmartPtr" << std::endl;
    std::cout << "======================================" << std::endl;

    try {
        test_basic_functionality();
        test_assignment_operator();
        test_reset_functionality();
        test_empty_pointer();
        test_multiple_copies();

        std::cout << "======================================" << std::endl;
        std::cout << "All tests have done successfully!" << std::endl;
        std::cout << "======================================" << std::endl;

    } catch (const std::exception& e) {
        std::cout << "Error in tests: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cout << "Unknown Error!" << std::endl;
        return 1;
    }

    return 0;
}
