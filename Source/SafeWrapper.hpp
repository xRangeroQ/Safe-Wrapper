// Include Guard
#pragma once

// Include Libraries
#include <mutex>
#include <string>
#include <shared_mutex>

// Proxy
template <typename Type, typename LockType>
class LockedProxy
{
    private:
        Type& _data;
        LockType _lock;

    public:
        LockedProxy(Type& data, std::shared_mutex &lock) : _data(data), _lock(lock) { }
        LockedProxy(const LockedProxy&) = delete;
        LockedProxy& operator=(const LockedProxy&) = delete;

        Type* operator->()                 { return &_data; }
        Type& operator*()                  { return _data;  }
        Type& operator=(const Type& Value) { _data = Value; return _data; }
        operator Type&()                   { return _data;  }
};

// Safe Wrapper
template <typename Type>
class SafeWrapper
{
    private:
        Type data;
        mutable std::shared_mutex mutexLock;

    public:
        LockedProxy<Type, std::shared_lock<std::shared_mutex>> read() const { return { data, mutexLock }; }
        LockedProxy<Type, std::unique_lock<std::shared_mutex>> write()      { return { data, mutexLock }; }
};
