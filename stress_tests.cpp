#include <iostream>
#include <vector>
#include <chrono>
#include <memory>
#include <iomanip>
#include "UnqSequence.h"
#include "ShrdSequence.h"

#ifdef _WIN32
#include <windows.h>
#include <psapi.h>
#else
#include <sys/resource.h>
#endif

class MemoryMonitor
{
public:
    static size_t getCurrentMemoryKB()
    {
#ifdef _WIN32
        PROCESS_MEMORY_COUNTERS_EX pmc;
        if (GetProcessMemoryInfo(GetCurrentProcess(), (PROCESS_MEMORY_COUNTERS *)&pmc, sizeof(pmc)))
        {
            return pmc.WorkingSetSize / 1024;
        }
#else
        struct rusage usage;
        getrusage(RUSAGE_SELF, &usage);
        return usage.ru_maxrss; // Already in KB on Linux
#endif
        return 0;
    }
};

class PerformanceTest
{
private:
    std::string test_name;
    size_t initial_memory;
    std::chrono::high_resolution_clock::time_point start_time;

public:
    PerformanceTest(const std::string &name) : test_name(name)
    {
        initial_memory = MemoryMonitor::getCurrentMemoryKB();
        start_time = std::chrono::high_resolution_clock::now();
    }

    ~PerformanceTest()
    {
        auto end_time = std::chrono::high_resolution_clock::now();
        size_t final_memory = MemoryMonitor::getCurrentMemoryKB();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);

        std::cout << "┌─ " << test_name << std::endl;
        std::cout << "│  Время:  " << std::setw(6) << duration.count() << " мс" << std::endl;
        std::cout << "│  Память: " << std::setw(6) << (final_memory - initial_memory) << " KB" << std::endl;
        std::cout << "└──────────────────────────" << std::endl;
    }
};

void printComparisonHeader()
{
    std::cout << "\n"
              << std::string(50, '=') << std::endl;
    std::cout << "СРАВНЕНИЕ ПРОИЗВОДИТЕЛЬНОСТИ И ПАМЯТИ" << std::endl;
    std::cout << std::string(50, '=') << std::endl;
}

void testObjectCreationDestruction()
{
    std::cout << "\nТЕСТ 1: СОЗДАНИЕ И УДАЛЕНИЕ ОБЪЕКТОВ" << std::endl;
    std::cout << "(10000 объектов, размер 20)" << std::endl;

    const int OBJECT_COUNT = 10000;
    const int SIZE = 20;

    // Тест с обычными указателями
    {
        PerformanceTest test("Sequence (обычные указатели)");
        std::vector<Sequence *> objects;
        objects.reserve(OBJECT_COUNT);

        for (int i = 0; i < OBJECT_COUNT; ++i)
        {
            objects.push_back(new Sequence(SIZE));
        }

        // Использование объектов
        long long total = 0;
        for (auto obj : objects)
        {
            total += obj->sum();
        }

        // Ручное освобождение
        for (auto obj : objects)
        {
            delete obj;
        }
    }

    // Тест с UnqSequence
    {
        PerformanceTest test("UnqSequence (уникальные указатели)");
        std::vector<UnqSequence> objects;
        objects.reserve(OBJECT_COUNT);

        for (int i = 0; i < OBJECT_COUNT; ++i)
        {
            objects.emplace_back(SIZE);
        }

        // Использование объектов
        long long total = 0;
        for (auto &obj : objects)
        {
            total += obj.sum();
        }

        // Автоматическое освобождение при разрушении вектора
    }

    // Тест с ShrdSequence
    {
        PerformanceTest test("ShrdSequence (разделяемые указатели)");
        std::vector<ShrdSequence> objects;
        objects.reserve(OBJECT_COUNT);

        for (int i = 0; i < OBJECT_COUNT; ++i)
        {
            objects.emplace_back(SIZE);
        }

        // Использование объектов
        long long total = 0;
        for (auto &obj : objects)
        {
            total += obj.sum();
        }

        // Автоматическое освобождение при разрушении вектора
    }
}

void testCopyMoveOperations()
{
    std::cout << "\nТЕСТ 2: ОПЕРАЦИИ КОПИРОВАНИЯ И ПЕРЕМЕЩЕНИЯ" << std::endl;
    std::cout << "(5000 операций, размер 30)" << std::endl;

    const int OPERATIONS = 5000;
    const int SIZE = 30;

    // Тест перемещения UnqSequence
    {
        PerformanceTest test("UnqSequence (перемещение)");
        for (int i = 0; i < OPERATIONS; ++i)
        {
            UnqSequence seq1(SIZE);
            UnqSequence seq2 = std::move(seq1); // Перемещение
            volatile int sum = seq2.sum();      // Использование
        }
    }

    // Тест копирования ShrdSequence
    {
        PerformanceTest test("ShrdSequence (копирование)");
        for (int i = 0; i < OPERATIONS; ++i)
        {
            ShrdSequence seq1(SIZE);
            ShrdSequence seq2 = seq1;      // Копирование
            ShrdSequence seq3 = seq2;      // Еще копирование
            volatile int sum = seq3.sum(); // Использование
        }
    }

    // Тест перемещения ShrdSequence
    {
        PerformanceTest test("ShrdSequence (перемещение)");
        for (int i = 0; i < OPERATIONS; ++i)
        {
            ShrdSequence seq1(SIZE);
            ShrdSequence seq2 = std::move(seq1); // Перемещение
            volatile int sum = seq2.sum();       // Использование
        }
    }
}

void testMemoryManagementSafety()
{
    std::cout << "\nТЕСТ 3: БЕЗОПАСНОСТЬ УПРАВЛЕНИЯ ПАМЯТЬЮ" << std::endl;
    std::cout << "(с исключениями и сложными сценариями)" << std::endl;

    const int OBJECT_COUNT = 2000;
    const int SIZE = 25;

    // Тест с исключениями - обычные указатели
    size_t memory_before = MemoryMonitor::getCurrentMemoryKB();
    try
    {
        std::vector<Sequence *> objects;
        for (int i = 0; i < OBJECT_COUNT; ++i)
        {
            objects.push_back(new Sequence(SIZE));
            if (i == OBJECT_COUNT / 2)
            {
                throw std::runtime_error("Искусственное исключение!");
            }
        }

        // Очистка в нормальном случае
        for (auto obj : objects)
        {
            delete obj;
        }
    }
    catch (const std::exception &e)
    {
        // ПРОБЛЕМА: объекты созданные до исключения не удалены!
        // Это демонстрация утечки памяти
    }
    size_t memory_after = MemoryMonitor::getCurrentMemoryKB();
    std::cout << "Sequence с исключением: память " << (memory_after - memory_before) << " KB (утечка!)" << std::endl;

    // Тест с исключениями - умные указатели
    memory_before = MemoryMonitor::getCurrentMemoryKB();
    try
    {
        std::vector<UnqSequence> objects;
        for (int i = 0; i < OBJECT_COUNT; ++i)
        {
            objects.emplace_back(SIZE);
            if (i == OBJECT_COUNT / 2)
            {
                throw std::runtime_error("Искусственное исключение!");
            }
        }
    }
    catch (const std::exception &e)
    {
        // Умные указатели автоматически освободят всю память!
    }
    memory_after = MemoryMonitor::getCurrentMemoryKB();
    std::cout << "UnqSequence с исключением: память " << (memory_after - memory_before) << " KB (без утечек!)" << std::endl;
}

void testRealWorldScenario()
{
    std::cout << "\nТЕСТ 4: РЕАЛЬНЫЙ СЦЕНАРИЙ ИСПОЛЬЗОВАНИЯ" << std::endl;
    std::cout << "(работа с коллекциями объектов)" << std::endl;

    const int COLLECTION_SIZE = 1000;
    const int DATA_SIZE = 50;

    // Сценарий 1: Уникальное владение (UnqSequence)
    {
        PerformanceTest test("Сценарий: уникальное владение (UnqSequence)");
        std::vector<UnqSequence> data_pipeline;

        // Имитация обработки данных в конвейере
        for (int i = 0; i < COLLECTION_SIZE; ++i)
        {
            UnqSequence data(DATA_SIZE);
            // Обработка данных
            for (int j = 0; j < data.getSize(); ++j)
            {
                data.setValue(j, data.getValue(j) * 2);
            }
            // Передача владения
            data_pipeline.push_back(std::move(data));
        }

        // Финальная обработка
        long long total = 0;
        for (auto &data : data_pipeline)
        {
            total += data.sum();
        }
    }

    // Сценарий 2: Разделяемое владение (ShrdSequence)
    {
        PerformanceTest test("Сценарий: разделяемое владение (ShrdSequence)");
        std::vector<ShrdSequence> shared_data;
        ShrdSequence master_data(DATA_SIZE);

        // Создание множества представлений одних данных
        for (int i = 0; i < COLLECTION_SIZE; ++i)
        {
            shared_data.push_back(master_data);
        }

        // "Параллельная" обработка в разных модулях
        long long total1 = 0, total2 = 0;
        for (int i = 0; i < COLLECTION_SIZE / 2; ++i)
        {
            total1 += shared_data[i].sum();
        }
        for (int i = COLLECTION_SIZE / 2; i < COLLECTION_SIZE; ++i)
        {
            total2 += shared_data[i].sum();
        }

        std::cout << "  Счетчик ссылок: " << master_data.use_count() << std::endl;
    }
}

int main()
{
    std::cout << "НАГРУЗОЧНЫЕ ТЕСТЫ: СРАВНЕНИЕ УМНЫХ УКАЗАТЕЛЕЙ" << std::endl;
    std::cout << "=============================================" << std::endl;

    testObjectCreationDestruction();
    testCopyMoveOperations();
    testMemoryManagementSafety();
    testRealWorldScenario();

    return 0;
}
