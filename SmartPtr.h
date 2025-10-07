#ifndef SMARTPTR_H
#define SMARTPTR_H

#include <unordered_map>
#include <memory>
#include <type_traits>

template<typename T>
class ObjectStorage {
private:
    static std::unordered_map<T*, size_t> reference_count;
    static std::unordered_map<T*, bool> is_managed;

public:
    static void add_object(T* ptr) {
        if (ptr != nullptr) {
            reference_count[ptr] = 1;
            is_managed[ptr] = true;
        }
    }

    static void add_reference(T* ptr) {
        if (ptr != nullptr && is_managed[ptr]) {
            reference_count[ptr]++;
        }
    }

    static void remove_reference(T* ptr) {
        if (ptr != nullptr && is_managed[ptr]) {
            reference_count[ptr]--;
            if (reference_count[ptr] == 0) {
                delete ptr;
                reference_count.erase(ptr);
                is_managed.erase(ptr);
            }
        }
    }

    static size_t get_count(T* ptr) {
        if (ptr != nullptr && is_managed.count(ptr)) {
            return reference_count[ptr];
        }
        return 0;
    }

    static bool is_object_managed(T* ptr) {
        return ptr != nullptr && is_managed.count(ptr) > 0;
    }
};

template<typename T>
std::unordered_map<T*, size_t> ObjectStorage<T>::reference_count;

template<typename T>
std::unordered_map<T*, bool> ObjectStorage<T>::is_managed;

template<typename T>
class SmrtPtr {
private:
    T* ptr;

public:
    SmrtPtr() : ptr(nullptr) {}

    explicit SmrtPtr(T* raw_ptr) : ptr(raw_ptr) {
        if (ptr != nullptr) {
            ObjectStorage<T>::add_object(ptr);
        }
    }

    SmrtPtr(const SmrtPtr& other) : ptr(other.ptr) {
        if (ptr != nullptr) {
            ObjectStorage<T>::add_reference(ptr);
        }
    }

    SmrtPtr& operator=(const SmrtPtr& other) {
        if (this != &other) {
            if (ptr != nullptr) {
                ObjectStorage<T>::remove_reference(ptr);
            }
            ptr = other.ptr;
            if (ptr != nullptr) {
                ObjectStorage<T>::add_reference(ptr);
            }
        }
        return *this;
    }

    ~SmrtPtr() {
        if (ptr != nullptr) {
            ObjectStorage<T>::remove_reference(ptr);
        }
    }

    T& operator*() const {
        return *ptr;
    }

    T* operator->() const {
        return ptr;
    }

    T* get() const {
        return ptr;
    }

    bool is_null() const {
        return ptr == nullptr;
    }

    operator bool() const {
        return ptr != nullptr;
    }

    size_t use_count() const {
        return ObjectStorage<T>::get_count(ptr);
    }

    void reset() {
        if (ptr != nullptr) {
            ObjectStorage<T>::remove_reference(ptr);
            ptr = nullptr;
        }
    }

    void reset(T* new_ptr) {
        if (ptr != nullptr) {
            ObjectStorage<T>::remove_reference(ptr);
        }
        ptr = new_ptr;
        if (ptr != nullptr) {
            ObjectStorage<T>::add_object(ptr);
        }
    }

    bool operator==(const SmrtPtr& other) const {
        return ptr == other.ptr;
    }

    bool operator!=(const SmrtPtr& other) const {
        return ptr != other.ptr;
    }
};

template<typename T, typename... Args>
SmrtPtr<T> make_smart(Args&&... args) {
    return SmrtPtr<T>(new T(std::forward<Args>(args)...));
}

#endif
