#ifndef SHRDPTR_H
#define SHRDPTR_H

template <typename T>
class ShrdPtr
{
private:
    T *ptr;
    int *ref_count;

    // уменьшение счетчика
    void cleanup()
    {
        if (ref_count)
        {
            --(*ref_count);
            if (*ref_count == 0)
            {
                delete ptr;
                delete ref_count;
            }
        }
    }

public:
    // Конструкторы
    explicit ShrdPtr(T *p = nullptr) : ptr(p), ref_count(new int(1)) {}

    // Конструктор копирования
    ShrdPtr(const ShrdPtr &other) : ptr(other.ptr), ref_count(other.ref_count)
    {
        if (ref_count)
        {
            ++(*ref_count);
        }
    }

    // Конструктор перемещения
    ShrdPtr(ShrdPtr &&other) noexcept : ptr(other.ptr), ref_count(other.ref_count)
    {
        other.ptr = nullptr;
        other.ref_count = nullptr;
    }

    // Оператор присваивания копированием
    ShrdPtr &operator=(const ShrdPtr &other)
    {
        if (this != &other)
        {
            cleanup();
            ptr = other.ptr;
            ref_count = other.ref_count;
            if (ref_count)
            {
                ++(*ref_count);
            }
        }
        return *this;
    }

    // Оператор присваивания перемещением - передаем один ShrdPtr другому без копирования
    ShrdPtr &operator=(ShrdPtr &&other) noexcept
    {
        if (this != &other)
        {
            cleanup();
            ptr = other.ptr;
            ref_count = other.ref_count;
            other.ptr = nullptr;
            other.ref_count = nullptr;
        }
        return *this;
    }

    // Деструктор
    ~ShrdPtr()
    {
        cleanup();
    }

    // Операторы доступа
    T &operator*() const { return *ptr; }
    T *operator->() const { return ptr; }
    T *get() const { return ptr; }

    // Получение счетчика ссылок
    int use_count() const { return ref_count ? *ref_count : 0; }

    // Проверка на валидность
    explicit operator bool() const { return ptr != nullptr; }

    // Сброс указателя и взять новый
    void reset(T *p = nullptr)
    {
        cleanup();
        ptr = p;
        ref_count = p ? new int(1) : nullptr;
    }
};

#endif