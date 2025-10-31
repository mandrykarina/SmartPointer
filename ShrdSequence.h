#ifndef SHRDSEQUENCE_H
#define SHRDSEQUENCE_H

#include "ShrdPtr.h"
#include "sequence.h"

class ShrdSequence
{
private:
    ShrdPtr<Sequence> sequence;

public:
    ShrdSequence(int size = 10) : sequence(new Sequence(size)) {}

    // Конструктор копирования
    ShrdSequence(const ShrdSequence &other) = default;

    // Оператор присваивания
    ShrdSequence &operator=(const ShrdSequence &other) = default;

    // Конструктор перемещения
    ShrdSequence(ShrdSequence &&other) = default;

    Sequence *get() const { return sequence.get(); }
    Sequence *operator->() const { return sequence.get(); }
    Sequence &operator*() const { return *sequence; }

    int use_count() const { return sequence.use_count(); }

    int getSize() const { return sequence->getSize(); }
    int getValue(int index) const { return sequence->getValue(index); }
    void setValue(int index, int value) { sequence->setValue(index, value); }
    int sum() const { return sequence->sum(); }
    void print() const { sequence->print(); }
};

#endif