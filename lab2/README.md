# Лабораторная работа 2. Включение и агрегирование

**Основная реализация** — [внешний компонент Eco.Lab2](Eco.Lab2/SourceFiles/CEcoLab2.c), [подключение A–E внутри Eco.Lab1](Eco.Lab1/SourceFiles/CEcoLab1.c) и [клиент EcoLab2.c](Eco.Lab2/UnitTestFiles/SourceFiles/EcoLab2.c). Клиент запрашивает у шины один компонент. Интерфейс сортировки и оба интерфейса калькулятора получает через QueryInterface.

## Откуда берутся интерфейсы

- Eco.Lab2 агрегирует [Eco.Lab1](Eco.Lab1/SourceFiles/CEcoLab1.c). При создании он передаёт внутреннему компоненту свой управляющий Unknown и запрашивает у него неделегирующий Unknown. Клиент получает сортировку внутреннего Lab1. Если установлен E, Eco.Lab2 включает его для арифметики. Иначе X и Y предоставляет агрегированный Lab1.
- [Eco.Lab1](Eco.Lab1/SourceFiles/CEcoLab1.c) агрегирует B для X. Если B отсутствует, Lab1 включает A или совместимый с ним C. Для Y он использует D, затем E, затем запрашивает Y у компонента с CID A. Этот интерфейс поддерживает C.
- A–E собираются из исходников [InsideACOM, уроки 02, 03, 05, 06 и 07](https://github.com/peerf-eco/Eco.Education/tree/7f1664b0489bcea6d5b211807ea5cb0ce0e1068e/Eco.Pro.Training/001.InsideACOM/Lessons). Для X и Y клиент и наши компоненты подключают исходные заголовки урока 05. CID берутся из заголовков соответствующих калькуляторов. A и C используют один учебный CID. Скрипт подставляет их по очереди. Для сборки старых уроков с новым SDK компилятору задаётся соответствие прежнего имени константы успеха современному.

Фабрики создают экземпляры через аллокатор Eco и возвращают интерфейс по IID. [Фабрика Lab1](Eco.Lab1/SourceFiles/CEcoLab1Factory.c), [фабрика Lab2](Eco.Lab2/SourceFiles/CEcoLab2Factory.c).

## Проверка

```sh
python3 scripts/lab.py test --lab 2
```

[Скрипт](../scripts/lab.py) один раз собирает клиент, расширенный Lab1 и Lab2. Каждый запуск получает отдельную папку с теми же бинарными файлами клиента и обеих лабораторных, системными библиотеками и выбранными калькуляторами. Папка удаляется после запуска.

Для места A/C есть три возможности (пусто, A, C). B, D и E можно независимо поставить или убрать. Получаются 24 раскладки. В 13 из них доступны X и Y и выполнены зависимости установленных компонентов. В остальных 11 ожидается отказ запроса Eco.Lab2. Скрипт различает отказ при создании и неверный результат уже вызванного метода. В `build/lab2/dynamic-test/result.json` записаны состав, ожидаемый исход, код завершения каждого запуска и SHA-256 общего клиента.

Для одного рабочего примера с B, D и E выполните `python3 scripts/lab.py demo --lab 2`. Публичные контракты доступны в [Sort](Eco.Lab1/SharedFiles/IEcoSortAndSearch.h), [X](https://github.com/peerf-eco/Eco.Education/blob/7f1664b0489bcea6d5b211807ea5cb0ce0e1068e/Eco.Pro.Training/001.InsideACOM/Lessons/Lesson05/Eco.CalculatorC/SharedFiles/IEcoCalculatorX.h), [Y](https://github.com/peerf-eco/Eco.Education/blob/7f1664b0489bcea6d5b211807ea5cb0ce0e1068e/Eco.Pro.Training/001.InsideACOM/Lessons/Lesson05/Eco.CalculatorC/SharedFiles/IEcoCalculatorY.h) и [Lab2](Eco.Lab2/SharedFiles/IEcoLab2.h).

Для Xcode подготовьте калькуляторы командой `python3 scripts/lab.py build --lab 2`, затем откройте [EcoLab2UnitTest.xcodeproj](Eco.Lab2/AssemblyFiles/Mac/Xcode_v123/EcoLab2UnitTest.xcodeproj). Две зависимости цели собирают Lab1 и Lab2. В настройках `ECO_FRAMEWORK` и `ECO_EDUCATION` укажите пути к учебным материалам. [Собранные компоненты](../artifacts/macos-arm64/lab2).
