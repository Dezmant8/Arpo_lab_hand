# Лабораторная работа 1. Битонная сортировка

**Основная реализация для проверки** — [BitonicSort.c](Eco.Lab1/SourceFiles/BitonicSort.c) и [клиент EcoLab1.c](Eco.Lab1/UnitTestFiles/SourceFiles/EcoLab1.c). Сеть сортирует массив записей произвольного размера по переданному компаратору. На каждом этапе пары независимы. Клиент запрашивает у шины интерфейс сортировки. Он проверяет массив из пяти чисел с повтором и отрицательным значением, затем вызывает сортировку для пустого массива.

[IEcoSortAndSearch.h](Eco.Lab1/SharedFiles/IEcoSortAndSearch.h) определяет контракт для темы 64, [IdEcoLab1.h](Eco.Lab1/SharedFiles/IdEcoLab1.h) задаёт CID. [Класс](Eco.Lab1/SourceFiles/CEcoLab1.c) и [фабрика](Eco.Lab1/SourceFiles/CEcoLab1Factory.c) основаны на паре `CROOT.c` / `CROOTFactory.c` из Eco Wizard. Для буферов и копирования записей используется аллокатор Eco. [Demo.c](Demo.c) запускает сеть на четырёх потоках, [Benchmark.c](../client/Benchmark.c) сравнивает результат и время с `qsort`.

```sh
python3 scripts/lab.py test --lab 1
python3 scripts/lab.py demo --lab 1
python3 scripts/lab.py benchmark --lab 1
```

В Xcode откройте [EcoLab1UnitTest.xcodeproj](Eco.Lab1/AssemblyFiles/Mac/Xcode_v123/EcoLab1UnitTest.xcodeproj). Путь к распакованному SDK задаётся переменной сборки `ECO_FRAMEWORK`. По умолчанию проект ищет `.eco/Eco.Framework` в корне репозитория. [Собранный компонент](../artifacts/macos-arm64/lab1).
