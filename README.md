# Лабораторные работы по АОМК

Работы 1–3 посвящены теме 64 — параллельной битонной сортировке. Работа 4 посвящена теме 7 — компоненту UART для Raspberry Pi 3B.

| Работа | Основная реализация | Клиент для проверки |
|---|---|---|
| [1. Сортировка](lab1/README.md) | [Алгоритм](lab1/Eco.Lab1/SourceFiles/BitonicSort.c), [компонент](lab1/Eco.Lab1/SourceFiles/CEcoLab1.c) | [EcoLab1.c](lab1/Eco.Lab1/UnitTestFiles/SourceFiles/EcoLab1.c) |
| [2. Включение и агрегирование](lab2/README.md) | [Внешний Eco.Lab2](lab2/Eco.Lab2/SourceFiles/CEcoLab2.c), [вложенный Eco.Lab1](lab2/Eco.Lab1/SourceFiles/CEcoLab1.c) | [EcoLab2.c](lab2/Eco.Lab2/UnitTestFiles/SourceFiles/EcoLab2.c) |
| [3. Точки подключения](lab3/README.md) | [Компонент с событиями](lab3/Eco.Lab1/SourceFiles/CEcoLab1.c), [точка подключения](lab3/Eco.Lab1/SourceFiles/CEcoLab1ConnectionPoint.c) | [UnitTest](lab3/Eco.Lab1/UnitTestFiles/SourceFiles/EcoLab1.c), [один сортировщик и два приёмника](lab3/Demo.c) |
| [4. UART для Raspberry Pi 3B](lab4/README.md) | [Компонент UART](lab4/Eco.Uart1Lab/SourceFiles/CEcoUart1Lab.c), [драйвер PL011](lab4/Eco.Uart1Lab/SourceFiles/Pl011.c) | [MySimpleEcoOS.c](lab4/MySimpleEcoOS/SourceFiles/MySimpleEcoOS.c) |

Для работы 4 см. [запуск готового образа в QEMU](lab4/README.md#запуск) и [сборку из исходников](lab4/README.md#сборка-из-исходников). Разделы ниже относятся к работам 1–3.

## Запуск на Mac с Apple Silicon

```sh
python3 scripts/lab.py setup --framework "/путь/к/распакованному/Eco.Framework"
python3 scripts/lab.py test --lab 1

# Только для работы 2
git clone https://github.com/peerf-eco/Eco.Education.git .eco/Eco.Education
git -C .eco/Eco.Education checkout --detach 7f1664b0489bcea6d5b211807ea5cb0ce0e1068e
python3 scripts/lab.py test --lab 2
```

Можно передать и архив через `setup --archive "/путь/к/Eco.Framework_20260918.zip"`. Для работы 1 достаточно SDK и Apple Clang. Для работы 2 скрипт собирает калькуляторы из InsideACOM. Для работы 3 нужны SDK и Eco.List1. Eco.Education требуется только для работы 2. [Запуск работы 3](lab3/README.md#запуск).

В проверенной поставке Eco для macOS arm64 нет исполняемой библиотеки `Eco.ThreadManager1`: шина возвращает `ERR_ECO_COMPONENT_NOTFOUND` (−23). Поэтому для параллельной сортировки клиент передаёт пул потоков через `SetExecutor`. По умолчанию сортировка однопоточная.

## Сборочные проекты преподавателя

В `AssemblyFiles` каждого компонента лежат проекты Eco Wizard 0.2.2. Для второй работы сначала соберите вложенный Eco.Lab1, затем Eco.Lab2. UnitTest принадлежит внешнему компоненту. [Работа 1](lab1/Eco.Lab1/AssemblyFiles), [работа 2, Eco.Lab1](lab2/Eco.Lab1/AssemblyFiles), [работа 2, Eco.Lab2](lab2/Eco.Lab2/AssemblyFiles), [работа 3](lab3/Eco.Lab1/AssemblyFiles).

| Платформа | Что проверено |
|---|---|
| macOS, `Mac/Xcode_v123` | На Apple Silicon компоненты и клиенты собраны Apple Clang. Прошли UnitTest работы 1 и все 24 раскладки работы 2. Работа 3 собрана для macOS, события проверены в Linux из-за отсутствия macOS-библиотеки Eco.List1 в местном SDK. |
| Linux, `Linux/gcc_v132` | На ARM64 и x86-64 собраны статические и динамические версии четырёх серверов. Все три UnitTest запущены с динамическими библиотеками, работа 2 — в раскладке BDE. |
| Windows, `Windows/VS_2022`, `Windows/MSVC_v140`, `Windows/gcc_v132` | MinGW собрал библиотеки x86 и x64, проверены имена экспортируемых фабрик. Для клиентского EXE с поставленным Eco.System1.lib нужен совместимый линкер. GNU ld в проверке отклонил эту библиотеку. Проекты Visual Studio проверены по составу файлов и конфигурациям. |
| EcoOS, `EcoOS/gcc_v132` | Учебным `aarch64-none-elf-gcc` 13.2 собраны четыре статические библиотеки. Запуск UnitTest на целевой плате не проверялся. |

Для сборки укажите в `ECO_FRAMEWORK` каталог SDK с библиотеками целевой платформы, для работы 2 — также путь к InsideACOM в `ECO_EDUCATION` (корень репозитория `Eco.Education`). Например, для Linux x86-64 в каталоге `AssemblyFiles/Linux/gcc_v132` выполните `make TARGET=0 ARCH=x86_64`, затем `make -f MakefileExe TARGET=0 ARCH=x86_64` в проекте с клиентом. Для проверенной поставки Linux ARM64 передайте обеим командам `ARCH=aarch64 ARCH_TARGET=arm64-v8a`. Клиент запускается из каталога `BuildFiles/Linux/<архитектура>/DynamicRelease` командой `LD_LIBRARY_PATH=. ./EcoLab1` или `./EcoLab2` с тем же `LD_LIBRARY_PATH`. Перед запуском положите туда динамические библиотеки среды, а для работы 2 — также обе лабораторные библиотеки и выбранные калькуляторы. Для работы 3 нужен Eco.List1. В Windows используйте одинаковую разрядность SDK, компонента и клиента. Для MinGW x64 компилятор `x86_64-w64-mingw32-gcc` должен быть в `PATH`.

## Шаблоны и адаптация

Основой служат C-проект Eco Wizard 0.2.2 и [уроки InsideACOM](https://github.com/peerf-eco/Eco.Education/tree/7f1664b0489bcea6d5b211807ea5cb0ce0e1068e/Eco.Pro.Training/001.InsideACOM/Lessons). Каждый сервер содержит `HeaderFiles`, `SharedFiles`, `SourceFiles` и `AssemblyFiles`. Клиенты расположены в `UnitTestFiles`. Имя класса содержит последние восемь цифр CID. Алгоритм, компаратор, выполнение независимых сравнений на нескольких потоках и события этапов относятся к теме 64. Типизированный `IEcoUnknown`, вычисление адреса объекта через `offsetof` и проверка результатов создания обеспечивают корректные вызовы через каждый интерфейс.

Структура сверена с версиями лабораторных Zzzpize. В том проекте решают систему ОДУ, в теме 64 события показывают этапы битонной сети. [Работа 1](https://github.com/Zzzpize/EcoLab1/tree/e811c5a01e96d3c77869c3f3a9d8e0d4bcef97fd), [работа 2](https://github.com/Zzzpize/EcoLab1/tree/57d07171c5c92b492ac3f1fd48b93ce2155dd67c), [работа 3](https://github.com/Zzzpize/EcoLab1/tree/a280d359dc680a1a0664a7ae9737054a3c1cbd49).

Готовые библиотеки компонентов находятся в [artifacts](artifacts). [Скрипт](scripts/lab.py) собирает код и подбирает библиотеки для каждого запуска. Для демонстрации или сравнения с `qsort` замените `test` на `demo` или `benchmark`.
