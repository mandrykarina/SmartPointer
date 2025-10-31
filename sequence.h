#ifndef SEQUENCE_H
#define SEQUENCE_H

class Sequence
{
private:
    int *data;
    int size;

public:
    Sequence(int sz = 10) : size(sz)
    {
        data = new int[size];
        for (int i = 0; i < size; ++i)
        {
            data[i] = i + 1;
        }
    }

    // Конструктор копирования
    Sequence(const Sequence &other) : size(other.size)
    {
        data = new int[size];
        for (int i = 0; i < size; ++i)
        {
            data[i] = other.data[i];
        }
    }

    // Оператор присваивания
    Sequence &operator=(const Sequence &other)
    {
        if (this != &other)
        {
            delete[] data;
            size = other.size;
            data = new int[size];
            for (int i = 0; i < size; ++i)
            {
                data[i] = other.data[i];
            }
        }
        return *this;
    }

    // Деструктор
    ~Sequence()
    {
        delete[] data;
    }

    int getSize() const { return size; }
    int getValue(int index) const { return data[index]; }
    void setValue(int index, int value) { data[index] = value; }

    int sum() const
    {
        int total = 0;
        for (int i = 0; i < size; ++i)
        {
            total += data[i];
        }
        return total;
    }

    void print() const
    {
        for (int i = 0; i < size; ++i)
        {
            std::cout << data[i] << " ";
        }
        std::cout << std::endl;
    }
};

#endif