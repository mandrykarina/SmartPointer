#ifndef UNQPTR_H
#define UNQPTR_H

template <typename T>
class UnqPtr
{
private:
    T *ptr;

public:
    // Конструкторы
    explicit UnqPtr(T *p = nullptr) : ptr(p) {}

    // Запрещаем копирование
    UnqPtr(const UnqPtr &) = delete;
    UnqPtr &operator=(const UnqPtr &) = delete;

    // Разрешаем перемещение
    UnqPtr(UnqPtr &&other) noexcept : ptr(other.ptr)
    {
        other.ptr = nullptr;
    }

    UnqPtr &operator=(UnqPtr &&other) noexcept
    {
        if (this != &other)
        {
            delete ptr;
            ptr = other.ptr;
            other.ptr = nullptr;
        }
        return *this;
    }

    // Деструктор
    ~UnqPtr()
    {
        delete ptr;
    }

    // Операторы доступа
    T &operator*() const { return *ptr; }
    T *operator->() const { return ptr; }
    T *get() const { return ptr; }

    // Отдает указатель и "забывает" о нем.
    T *release()
    {
        T *temp = ptr;
        ptr = nullptr;
        return temp;
    }

    // Удаляет старый объект и берет новый.
    void reset(T *p = nullptr)
    {
        delete ptr;
        ptr = p;
    }

    // Проверка на валидность
    explicit operator bool() const { return ptr != nullptr; }
};

#endif