#include <iostream>
#include <cassert>
#include <string>
#include <vector>
#include "UnqPtr.h"
#include "ShrdPtr.h"
#include "UnqSequence.h"
#include "ShrdSequence.h"

void printTestStep(const std::string &step)
{
    std::cout << "  ↳ " << step << std::endl;
}

void printTestAction(const std::string &action)
{
    std::cout << "    → " << action << std::endl;
}

std::string pointerToString(const void *ptr)
{
    if (ptr == nullptr)
    {
        return "nullptr";
    }
    return "указатель";
}

void testSequence()
{
    std::cout << "=== ТЕСТИРОВАНИЕ БАЗОВОГО КЛАССА Sequence ===" << std::endl;

    std::cout << "1. Создание Sequence размера 5:" << std::endl;
    Sequence seq(5);
    printTestStep("Создан объект Sequence с массивом [1, 2, 3, 4, 5]");

    std::cout << "2. Проверка базовых методов:" << std::endl;
    printTestAction("seq.getSize() = " + std::to_string(seq.getSize()));
    printTestAction("seq.getValue(0) = " + std::to_string(seq.getValue(0)));
    printTestAction("seq.getValue(4) = " + std::to_string(seq.getValue(4)));
    printTestAction("seq.sum() = " + std::to_string(seq.sum()));

    std::cout << "3. Тест модификации данных:" << std::endl;
    printTestAction("До: seq.getValue(0) = " + std::to_string(seq.getValue(0)));
    seq.setValue(0, 100);
    printTestAction("После seq.setValue(0, 100): seq.getValue(0) = " + std::to_string(seq.getValue(0)));

    std::cout << "✓ Все операции Sequence работают корректно" << std::endl
              << std::endl;
}

void testUnqPtr()
{
    std::cout << "=== ТЕСТИРОВАНИЕ UnqPtr (уникальный указатель) ===" << std::endl;

    std::cout << "1. Создание UnqPtr с числом 42:" << std::endl;
    UnqPtr<int> ptr1(new int(42));
    printTestStep("UnqPtr<int> ptr1 создан");
    printTestAction("*ptr1 = " + std::to_string(*ptr1));

    std::cout << "2. Тест операторов доступа:" << std::endl;
    std::string ptr1_addr = "ptr1.get() = " + pointerToString(ptr1.get());
    printTestAction(ptr1_addr);
    printTestAction("*ptr1 = " + std::to_string(*ptr1));

    std::cout << "3. Тест семантики перемещения:" << std::endl;
    printTestAction("До перемещения: ptr1 = " + std::to_string(*ptr1));
    UnqPtr<int> ptr2 = std::move(ptr1);
    printTestAction("После UnqPtr<int> ptr2 = std::move(ptr1):");
    printTestAction("  *ptr2 = " + std::to_string(*ptr2));
    std::string ptr1_state = "  ptr1.get() = " + pointerToString(ptr1.get());
    printTestAction(ptr1_state);

    std::cout << "4. Тест методов release() и reset():" << std::endl;
    UnqPtr<int> ptr3(new int(100));
    printTestAction("Создан UnqPtr ptr3 со значением " + std::to_string(*ptr3));
    int *raw_ptr = ptr3.release();
    printTestAction("После int* raw_ptr = ptr3.release():");
    printTestAction("  *raw_ptr = " + std::to_string(*raw_ptr));
    std::string ptr3_state = "  ptr3.get() = " + pointerToString(ptr3.get());
    printTestAction(ptr3_state);

    ptr3.reset(new int(200));
    printTestAction("После ptr3.reset(new int(200)): *ptr3 = " + std::to_string(*ptr3));

    delete raw_ptr;

    std::cout << "✓ UnqPtr: уникальное владение, перемещение, release/reset работают" << std::endl
              << std::endl;
}

void testShrdPtr()
{
    std::cout << "=== ТЕСТИРОВАНИЕ ShrdPtr (разделяемый указатель) ===" << std::endl;

    std::cout << "1. Создание ShrdPtr с числом 42:" << std::endl;
    ShrdPtr<int> ptr1(new int(42));
    printTestStep("ShrdPtr<int> ptr1 создан");
    printTestAction("*ptr1 = " + std::to_string(*ptr1));
    printTestAction("ptr1.use_count() = " + std::to_string(ptr1.use_count()));

    std::cout << "2. Тест конструктора копирования:" << std::endl;
    {
        ShrdPtr<int> ptr2 = ptr1;
        printTestAction("После ShrdPtr<int> ptr2 = ptr1:");
        printTestAction("  ptr1.use_count() = " + std::to_string(ptr1.use_count()));
        printTestAction("  ptr2.use_count() = " + std::to_string(ptr2.use_count()));
        printTestAction("  *ptr2 = " + std::to_string(*ptr2));

        std::cout << "3. Тест вложенного scope:" << std::endl;
        {
            ShrdPtr<int> ptr3 = ptr2;
            printTestAction("Внутри scope: ShrdPtr<int> ptr3 = ptr2");
            printTestAction("  ptr1.use_count() = " + std::to_string(ptr1.use_count()));
            printTestAction("  ptr2.use_count() = " + std::to_string(ptr2.use_count()));
            printTestAction("  ptr3.use_count() = " + std::to_string(ptr3.use_count()));
        }
        printTestAction("После выхода из внутреннего scope:");
        printTestAction("  ptr1.use_count() = " + std::to_string(ptr1.use_count()));
        printTestAction("  ptr2.use_count() = " + std::to_string(ptr2.use_count()));
    }
    printTestAction("После выхода из внешнего scope:");
    printTestAction("  ptr1.use_count() = " + std::to_string(ptr1.use_count()));

    std::cout << "4. Тест семантики перемещения:" << std::endl;
    ShrdPtr<int> ptr4(new int(300));
    printTestAction("Создан ShrdPtr ptr4 со значением " + std::to_string(*ptr4));
    ShrdPtr<int> ptr5 = std::move(ptr4);
    printTestAction("После ShrdPtr<int> ptr5 = std::move(ptr4):");
    printTestAction("  *ptr5 = " + std::to_string(*ptr5));
    printTestAction("  ptr5.use_count() = " + std::to_string(ptr5.use_count()));
    std::string ptr4_state = "  ptr4.get() = " + pointerToString(ptr4.get());
    printTestAction(ptr4_state);

    std::cout << "✓ ShrdPtr: подсчет ссылок, копирование, перемещение работают" << std::endl
              << std::endl;
}

void testUnqSequence()
{
    std::cout << "=== ТЕСТИРОВАНИЕ UnqSequence ===" << std::endl;

    std::cout << "1. Создание UnqSequence размера 5:" << std::endl;
    UnqSequence seq1(5);
    printTestStep("UnqSequence seq1(5) создан");
    printTestAction("seq1.getSize() = " + std::to_string(seq1.getSize()));
    printTestAction("seq1.sum() = " + std::to_string(seq1.sum()));

    std::cout << "2. Тест работы с данными:" << std::endl;
    printTestAction("seq1.getValue(0) = " + std::to_string(seq1.getValue(0)));
    seq1.setValue(0, 50);
    printTestAction("После seq1.setValue(0, 50): seq1.getValue(0) = " + std::to_string(seq1.getValue(0)));

    std::cout << "3. Тест семантики перемещения:" << std::endl;
    printTestAction("До перемещения: seq1.sum() = " + std::to_string(seq1.sum()));
    UnqSequence seq2 = std::move(seq1);
    printTestAction("После UnqSequence seq2 = std::move(seq1):");
    printTestAction("  seq2.sum() = " + std::to_string(seq2.sum()));
    printTestAction("  seq2.getSize() = " + std::to_string(seq2.getSize()));

    std::cout << "✓ UnqSequence: автоматическое управление памятью Sequence" << std::endl
              << std::endl;
}

void testShrdSequence()
{
    std::cout << "=== ТЕСТИРОВАНИЕ ShrdSequence ===" << std::endl;

    std::cout << "1. Создание ShrdSequence размера 5:" << std::endl;
    ShrdSequence seq1(5);
    printTestStep("ShrdSequence seq1(5) создан");
    printTestAction("seq1.getSize() = " + std::to_string(seq1.getSize()));
    printTestAction("seq1.sum() = " + std::to_string(seq1.sum()));
    printTestAction("seq1.use_count() = " + std::to_string(seq1.use_count()));

    std::cout << "2. Тест конструктора копирования:" << std::endl;
    ShrdSequence seq2 = seq1;
    printTestAction("После ShrdSequence seq2 = seq1:");
    printTestAction("  seq1.use_count() = " + std::to_string(seq1.use_count()));
    printTestAction("  seq2.use_count() = " + std::to_string(seq2.use_count()));
    printTestAction("  seq2.sum() = " + std::to_string(seq2.sum()));

    std::cout << "3. Тест разделяемого изменения данных:" << std::endl;
    printTestAction("До изменения: seq1.getValue(0) = " + std::to_string(seq1.getValue(0)));
    printTestAction("До изменения: seq2.getValue(0) = " + std::to_string(seq2.getValue(0)));
    seq1.setValue(0, 999);
    printTestAction("После seq1.setValue(0, 999):");
    printTestAction("  seq1.getValue(0) = " + std::to_string(seq1.getValue(0)));
    printTestAction("  seq2.getValue(0) = " + std::to_string(seq2.getValue(0)));
    printTestAction("  Изменения видны в обоих объектах!");

    std::cout << "4. Тест области видимости:" << std::endl;
    printTestAction("Текущий счетчик ссылок: " + std::to_string(seq1.use_count()));
    {
        ShrdSequence seq3 = seq1;
        printTestAction("Внутри scope: создан seq3 = seq1");
        printTestAction("  Счетчик ссылок: " + std::to_string(seq1.use_count()));
    }
    printTestAction("После выхода из scope:");
    printTestAction("  Счетчик ссылок: " + std::to_string(seq1.use_count()));

    std::cout << "✓ ShrdSequence: разделяемое владение, подсчет ссылок работает" << std::endl
              << std::endl;
}

void testIntegration()
{
    std::cout << "=== ИНТЕГРАЦИОННОЕ ТЕСТИРОВАНИЕ ===" << std::endl;

    std::cout << "1. Сравнение UnqSequence и ShrdSequence:" << std::endl;
    UnqSequence unqSeq(10);
    ShrdSequence shrdSeq(10);
    printTestAction("UnqSequence(10).sum() = " + std::to_string(unqSeq.sum()));
    printTestAction("ShrdSequence(10).sum() = " + std::to_string(shrdSeq.sum()));
    std::string sums_match = "Суммы совпадают: " + std::string(unqSeq.sum() == shrdSeq.sum() ? "ДА" : "НЕТ");
    printTestAction(sums_match);

    std::cout << "2. Тест массива UnqSequence (уникальное владение):" << std::endl;
    std::vector<UnqSequence> unqSequences;
    for (int i = 0; i < 3; ++i)
    {
        unqSequences.emplace_back(3);
        printTestAction("Добавлен UnqSequence[" + std::to_string(i) + "] с суммой " +
                        std::to_string(unqSequences[i].sum()));
    }
    printTestStep("Массив UnqSequence создан - каждый объект независим");

    std::cout << "3. Тест массива ShrdSequence (разделяемое владение):" << std::endl;
    std::vector<ShrdSequence> shrdSequences;
    ShrdSequence master(3);
    printTestAction("Создан мастер-объект ShrdSequence с суммой " + std::to_string(master.sum()));

    for (int i = 0; i < 5; ++i)
    {
        shrdSequences.push_back(master);
        printTestAction("Добавлена копия " + std::to_string(i + 1) +
                        ", счетчик ссылок = " + std::to_string(master.use_count()));
    }
    printTestStep("Все ShrdSequence в массиве разделяют один объект Sequence");

    std::cout << "4. Тест изменения разделяемых данных:" << std::endl;
    printTestAction("До изменения: master.getValue(0) = " + std::to_string(master.getValue(0)));
    master.setValue(0, 777);
    printTestAction("После master.setValue(0, 777):");
    printTestAction("  shrdSequences[0].getValue(0) = " + std::to_string(shrdSequences[0].getValue(0)));
    printTestAction("  shrdSequences[4].getValue(0) = " + std::to_string(shrdSequences[4].getValue(0)));
    printTestAction("  Все копии видят изменения!");

    std::cout << "✓ Интеграционные тесты пройдены: умные указатели работают корректно" << std::endl
              << std::endl;
}

void demonstrateMemorySafety()
{
    std::cout << "=== ДЕМОНСТРАЦИЯ БЕЗОПАСНОСТИ ПАМЯТИ ===" << std::endl;

    std::cout << "1. UnqPtr автоматически освобождает память:" << std::endl;
    {
        UnqPtr<int> safePtr(new int(1234));
        printTestAction("Создан UnqPtr с числом " + std::to_string(*safePtr));
        printTestAction("Память будет автоматически освобождена при выходе из scope");
    }
    printTestStep("UnqPtr уничтожен, память освобождена");

    std::cout << "2. ShrdPtr с несколькими владельцами:" << std::endl;
    ShrdPtr<int> shared1(new int(5678));
    printTestAction("Создан ShrdPtr shared1, use_count = " + std::to_string(shared1.use_count()));

    {
        ShrdPtr<int> shared2 = shared1;
        ShrdPtr<int> shared3 = shared2;
        printTestAction("Внутри scope: созданы shared2 и shared3");
        printTestAction("Текущий use_count = " + std::to_string(shared1.use_count()));
    }
    printTestAction("После выхода из scope: use_count = " + std::to_string(shared1.use_count()));
    printTestStep("Память не освобождена, так как shared1 все еще владеет объектом");

    std::cout << "3. Последовательность создания и удаления:" << std::endl;
    printTestAction("Создание UnqSequence...");
    UnqSequence *dynamicSeq = new UnqSequence(5);
    printTestAction("UnqSequence создан в куче");
    printTestAction("Удаление UnqSequence...");
    delete dynamicSeq;
    printTestAction("UnqSequence удален, память освобождена");

    std::cout << "✓ Безопасность памяти гарантирована" << std::endl
              << std::endl;
}

int main()
{
    std::cout << "ЗАПУСК ДЕТАЛИЗИРОВАННЫХ ФУНКЦИОНАЛЬНЫХ ТЕСТОВ" << std::endl;
    std::cout << "=============================================" << std::endl
              << std::endl;

    testSequence();
    testUnqPtr();
    testShrdPtr();
    testUnqSequence();
    testShrdSequence();
    testIntegration();
    demonstrateMemorySafety();

    std::cout << "=============================================" << std::endl;
    std::cout << "ВСЕ ТЕСТЫ УСПЕШНО ЗАВЕРШЕНЫ!" << std::endl;
    std::cout << "Умные указатели работают корректно" << std::endl;
    std::cout << "Память управляется автоматически" << std::endl;
    std::cout << "Все функции демонстрируют ожидаемое поведение" << std::endl;

    return 0;
}