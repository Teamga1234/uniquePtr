#include <iostream>
#include <stdexcept>

class uniquePtr {
    int* ptr = nullptr;

public:
    explicit uniquePtr(int* p = nullptr) : ptr(p) {}
    explicit uniquePtr(int value) : ptr(new int(value)) {}

    ~uniquePtr() {
        delete ptr;
    }

    uniquePtr(const uniquePtr&) = delete;
    uniquePtr& operator=(const uniquePtr&) = delete;

    uniquePtr(uniquePtr&& other) noexcept : ptr(other.ptr) {
        other.ptr = nullptr;
    }

    uniquePtr& operator=(uniquePtr&& other) noexcept {
        if (this != &other) {
            delete ptr;
            ptr = other.ptr;
            other.ptr = nullptr;
        }
        return *this;
    }

    bool isValid() const {
        return ptr != nullptr;
    }

    explicit operator bool() const {
        return ptr != nullptr;
    }

    int* get() const {
        return ptr;
    }

    int& operator*() const {
        if (!ptr)
            throw std::runtime_error("null dereference");
        return *ptr;
    }

    int* operator->() const {
        if (!ptr)
            throw std::runtime_error("null access");
        return ptr;
    }

    void reset(int* p = nullptr) {
        if (ptr != p) {
            delete ptr;
            ptr = p;
        }
    }

    int* release() {
        int* tmp = ptr;
        ptr = nullptr;
        return tmp;
    }
};

class SharedPtrInt {
    int* ptr;
    size_t* count;

public:
    SharedPtrInt() : ptr(nullptr), count(nullptr) {}

    explicit SharedPtrInt(int* p) : ptr(p) {
        count = p ? new size_t(1) : nullptr;
    }

    explicit SharedPtrInt(int value) : ptr(new int(value)), count(new size_t(1)) {}

    ~SharedPtrInt() {
        release();
    }

    void release() {
        if (count) {
            --(*count);
            if (*count == 0) {
                delete ptr;
                delete count;
            }
        }
        ptr = nullptr;
        count = nullptr;
    }

    SharedPtrInt(const SharedPtrInt& other) : ptr(other.ptr), count(other.count) {
        if (count)
            ++(*count);
    }

    SharedPtrInt& operator=(const SharedPtrInt& other) {
        if (this != &other) {
            release();
            ptr = other.ptr;
            count = other.count;
            if (count)
                ++(*count);
        }
        return *this;
    }

    SharedPtrInt(SharedPtrInt&& other) noexcept : ptr(other.ptr), count(other.count) {
        other.ptr = nullptr;
        other.count = nullptr;
    }

    SharedPtrInt& operator=(SharedPtrInt&& other) noexcept {
        if (this != &other) {
            release();
            ptr = other.ptr;
            count = other.count;
            other.ptr = nullptr;
            other.count = nullptr;
        }
        return *this;
    }

    bool isValid() const {
        return ptr != nullptr;
    }

    explicit operator bool() const {
        return ptr != nullptr;
    }

    int* get() const {
        return ptr;
    }

    int& operator*() const {
        return *ptr;
    }

    int* operator->() const {
        return ptr;
    }

    size_t useCount() const {
        return count ? *count : 0;
    }
};

int main() {
    uniquePtr u1(new int(10));
    std::cout << *u1 << std::endl;

    *u1 = 25;
    std::cout << *u1 << std::endl;

    uniquePtr u2(std::move(u1));
    if (!u1)
        std::cout << "u1 empty" << std::endl;

    std::cout << *u2 << std::endl;

    u2.reset(new int(50));
    std::cout << *u2 << std::endl;

    int* raw = u2.release();
    std::cout << *raw << std::endl;
    delete raw;

    SharedPtrInt s1(new int(100));
    std::cout << *s1 << " " << s1.useCount() << std::endl;

    SharedPtrInt s2 = s1;
    std::cout << *s2 << " " << s2.useCount() << std::endl;

    SharedPtrInt s3(std::move(s2));
    std::cout << *s3 << " " << s3.useCount() << std::endl;

    return 0;
}
