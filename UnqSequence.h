#ifndef UNQSEQUENCE_H
#define UNQSEQUENCE_H

#include "UnqPtr.h"
#include "sequence.h"

class UnqSequence
{
private:
    UnqPtr<Sequence> sequence;

public:
    UnqSequence(int size = 10) : sequence(new Sequence(size)) {}

    // Запрещаем копирование
    UnqSequence(const UnqSequence &) = delete;
    UnqSequence &operator=(const UnqSequence &) = delete;

    // Разрешаем перемещение
    UnqSequence(UnqSequence &&other) = default;
    UnqSequence &operator=(UnqSequence &&other) = default;

    Sequence *get() const { return sequence.get(); }
    Sequence *operator->() const { return sequence.get(); }
    Sequence &operator*() const { return *sequence; }

    int getSize() const { return sequence->getSize(); }
    int getValue(int index) const { return sequence->getValue(index); }
    void setValue(int index, int value) { sequence->setValue(index, value); }
    int sum() const { return sequence->sum(); }
    void print() const { sequence->print(); }
};

#endif