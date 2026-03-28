# Safe-Wrapper 🛡️

**Safe-Wrapper** is a modern, lightweight C++ template utility designed to provide thread-safe access to any data type using RAII principles. It ensures memory safety and prevents race conditions in multi-threaded environments.

## 🚀 What is it?

In multi-threaded applications, accessing shared data simultaneously from different threads can lead to data corruption or crashes. **Safe-Wrapper** wraps your data and manages synchronization automatically. By using a **Proxy Pattern**, it grants temporary access to the underlying data while ensuring the necessary mutex locks are held.

## ✨ Key Features

- **Read-Write Separation:** Leverages `std::shared_mutex` to allow multiple concurrent readers (`read()`) while ensuring exclusive access for writers (`write()`).
- **RAII-Based Locking:** No manual `lock()` or `unlock()` calls. The data is locked when you acquire the proxy and automatically unlocked when the proxy object goes out of scope.
- **Transparent Access:** Overloaded operators like `->`, `*`, and implicit type conversion make the wrapper feel like the original object itself.
- **Deadlock Prevention:** By strictly managing the scope of locks through temporary proxy objects, it eliminates common manual locking errors.

## 🛠️ How it Works

The system consists of two main components:

1. **SafeWrapper<T>**: The container that holds your data and a `mutable std::shared_mutex`.
2. **LockedProxy**: A temporary "guard" object returned by the wrapper.
    - Calling `.read()` returns a proxy with a `shared_lock` (Multiple threads can read at once).
    - Calling `.write()` returns a proxy with a `unique_lock` (Only one thread can write, blocking others).

The lock is tied to the lifetime of the `LockedProxy`. Once the proxy is destroyed (at the end of the code block), the lock is released immediately.
