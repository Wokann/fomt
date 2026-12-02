#ifndef SMART_PTR_HH
#define SMART_PTR_HH

#include "prelude.h"

// this is just your traditional std::auto_ptr
// (std::auto_ptr was removed from modern standards in favor of std::unique_ptr)

// TODO: make sure this is correct

template <typename T>
struct SmartPtr
{
    typedef T element_type;

    explicit SmartPtr(T * ptr = nullptr)
        : inner(ptr)
    {
    }

    SmartPtr & operator=(T * ptr)
    {
        T * previous = inner;
        if (ptr != previous)
            delete previous;
        inner = ptr;
        return *this;
    }

    ~SmartPtr() { delete inner; }

    T & operator*() const { return *inner; }

    T * operator->() const { return inner; }

    T * Get() const { return inner; }

    T * Move()
    {
        T * tmp = inner;
        inner = nullptr;
        return tmp;
    }

public:
    SmartPtr(SmartPtr & other) : inner(other.Move()) {}

    SmartPtr & operator=(SmartPtr & other)
    {
        return operator=(other.Move());
    }

private:
    /* +00 */ T * inner;
};

#endif // SMART_PTR_HH
