# Лабораторная работа 4. Компонент UART для Raspberry Pi 3B

Тема № 7 из «Списка заданий (часть 2)». Компонент Eco.Uart1Lab управляет портом UART0 (PL011) через регистры BCM2837. Клиент для Eco OS получает частоту через Mailbox, открывает порт через шину Eco, выводит результат самопроверки через Virtual FrameBuffer и возвращает в последовательный терминал каждый принятый байт.

[Готовый образ для QEMU](../artifacts/ecoos-arm64/lab4/kernel8.img) · [Сборка компонента для Eco OS AArch64](../artifacts/ecoos-arm64/lab4/libABEAF60061DB4BD99069992F52B8C41D.a)

## Запуск готового образа

Ветка `lab4-uart` содержит образ гостевой Eco OS со статически подключённым компонентом UART. С установленным `qemu-system-aarch64` (в Windows — `qemu-system-aarch64.exe`) выполните из корня репозитория

```sh
qemu-system-aarch64 -M raspi3b -kernel artifacts/ecoos-arm64/lab4/kernel8.img -serial stdio
```

В окне эмулятора появится сообщение о самопроверке компонента. После приглашения `UART ready` введите текст в терминале и проверьте, что гость возвращает введённые байты. Для запуска без графического окна добавьте `-display none`. Для автоматической проверки готового образа выполните `python3 lab4/tests/serial_echo.py artifacts/ecoos-arm64/lab4/kernel8.img` (в Windows — `python`).

## Сборка из исходников

Целевая плата для всех сборок — Raspberry Pi 3B (Eco OS, AArch64). Нужны GNU Make и кросс-компилятор преподавателя для той ОС, на которой запускается сборка. Содержимое `Eco.Lab4_20261202.zip` распакуйте в `.eco/lab4/Template/`, а `Eco.Framework_20261201.zip` — в `.eco/lab4/Eco.Framework/`. В таблице приведены имена каталогов компилятора, которые используют декабрьские Makefile. Внутри каждого каталога должен находиться `bin`. [Поставка преподавателя](https://1drv.ms/f/c/1fbab0790ec5f450/ElD0xQ55sLoggB8pTAAAAAABDFPTxRzN5_Nk3Q7fsAlX1A?e=7MQgOy)

| Где запускается Make | Каталог внутри `ECO_TOOLCHAIN` |
|---|---|
| Windows x86_64, командная строка cmd | `eco-aarch64-none-elf-gcc-13.2.0-windows-x86_64` |
| Linux или WSL, x86_64 | `eco-aarch64-none-elf-gcc-13.2.0-linux-x86_64` |
| macOS, Intel (каталог предусмотрен шаблоном, архив в папке преподавателя на 06.12.2026 отсутствовал) | `eco-aarch64-none-elf-gcc-13.2.0-macos-x86_64` |
| macOS, Apple Silicon | `eco-aarch64-none-elf-gcc-13.2.0-macos-arm64` |

По умолчанию `ECO_TOOLCHAIN` указывает на `.eco/lab4` от корня репозитория. При другой раскладке задайте абсолютные пути в `ECO_TOOLCHAIN` (родитель каталога из таблицы), `ECO_FRAMEWORK` и `ECO_LAB4_TEMPLATE`. Используйте пути без пробелов, поскольку Makefile поставки передают их компилятору без кавычек. Название каталога проекта `aarch64_gcc_13_2_1` сохранено из шаблона, версия компилятора в декабрьской поставке — 13.2.0.

В корне репозитория выполните:

```sh
make -C lab4
make -C lab4 run
```

Первая команда собирает статический компонент, затем образ `lab4/MySimpleEcoOS/AssemblyFiles/EcoOS/aarch64_gcc_13_2_1/kernel8.img` через цель `Pi3-64`. Для второй команды нужен `qemu-system-aarch64` в PATH (в Windows — `qemu-system-aarch64.exe`). Make выбирает [run.bat](MySimpleEcoOS/AssemblyFiles/EcoOS/aarch64_gcc_13_2_1/run.bat) для Windows и [run.sh](MySimpleEcoOS/AssemblyFiles/EcoOS/aarch64_gcc_13_2_1/run.sh) для macOS и Linux. В обоих скриптах используется `-M raspi3b -serial stdio`. В macOS скрипт выбирает Cocoa, в Linux — доступный графический интерфейс QEMU. После строки `UART ready` вводите текст в запустившем QEMU терминале. Гость возвращает введённые байты, а окно QEMU показывает видеобуфер.

Для отладочной сборки выполните `make -C lab4 DEBUG=1`. При компоновке образа используется UART из `StaticDebug`, для обычной сборки — из `StaticRelease`. Готовые библиотеки Eco.Framework в обоих случаях берутся из `StaticRelease`.

Для отдельной сборки компонента задайте `ECO_TOOLCHAIN` и `ECO_FRAMEWORK`, перейдите в каталог его [Makefile](Eco.Uart1Lab/AssemblyFiles/EcoOS/aarch64_gcc_13_2_1/Makefile) и запустите штатный [build.sh](Eco.Uart1Lab/AssemblyFiles/EcoOS/aarch64_gcc_13_2_1/build.sh) (StaticDebug) или [build.bat](Eco.Uart1Lab/AssemblyFiles/EcoOS/aarch64_gcc_13_2_1/build.bat) (StaticRelease и StaticDebug).

Для автоматических проверок выполните `make -C lab4 test`. Дополнительно нужны системный компилятор C (по умолчанию `cc`, в Windows — `gcc` для Windows) и Python 3 (`python3`, в Windows — `python`). Их команды можно задать переменными `HOST_CC` и `PYTHON`. Проверки запускают эмулятор без окна.

### Проверенные сборки

| Среда сборки | StaticRelease и StaticDebug |
|---|---|
| macOS, Apple Silicon | Обе конфигурации собраны GCC преподавателя. В каждой прошли 19 проверок регистров и 4 проверки эха в QEMU 11.1.4. |
| Debian, x86_64 в Docker | Обе конфигурации собраны Linux-версией того же GCC. В каждой прошли 19 проверок регистров и 4 проверки эха в QEMU 10.0.13. |
| Windows x86_64 через Wine | Windows-версии GNU Make 4.4.1 и GCC преподавателя собрали обе конфигурации через `cmd`. Каждый образ прошёл 4 проверки эха в QEMU для Linux. Запуск QEMU в самой Windows отдельно не проверялся. |

## Исходники и проверки

| Что посмотреть | Файл |
|---|---|
| Контракт UART и идентификатор компонента | [IEcoUart1.h](Eco.Uart1Lab/SharedFiles/IEcoUart1.h), [IdEcoUart1Lab.h](Eco.Uart1Lab/SharedFiles/IdEcoUart1Lab.h) |
| Реализация ACOM и фабрики | [CEcoUart1Lab.c](Eco.Uart1Lab/SourceFiles/CEcoUart1Lab.c), [CEcoUart1LabFactory.c](Eco.Uart1Lab/SourceFiles/CEcoUart1LabFactory.c) |
| Настройка делителя, приём и передача байта | [Pl011.c](Eco.Uart1Lab/SourceFiles/Pl011.c) |
| Инициализация служб Eco и эхо-клиент | [MySimpleEcoOS.c](MySimpleEcoOS/SourceFiles/MySimpleEcoOS.c) |
| Проверки интерфейсов, ссылок, повторного открытия и ошибок аргументов внутри гостя | [UartCases.c](tests/UartCases.c) |
| Граничные значения делителя, состояния очередей и четыре ошибки приёма | [registers.c](tests/registers.c) |
| Побайтовое сравнение ответа запущенной гостевой ОС | [serial_echo.py](tests/serial_echo.py) |

В проверенном запуске QEMU 11.1.4 прошли 19 проверок регистров и четыре сценария эха. Гость вернул 519 байт, включая нулевой байт и два прохода по всем 256 значениям. Регистры делителя при частоте 3 МГц содержали 1 и 40. Результаты относятся к эмулятору Raspberry Pi 3B.

Основой послужили фабрика из Eco.Mutex1Lab, статический экземпляр по образцу Eco.MemoryManager1Lab и проект MySimpleEcoOS. Загрузочный файл `entry.S` и сценарий компоновки `startup.ld` берутся при сборке прямо из архива, распакованного в `ECO_LAB4_TEMPLATE`. Makefile основаны на декабрьском шаблоне. Скрипты запуска адаптированы из его `run.sh` и `run.bat` с учётом примера Zzzpize для Raspberry Pi 3B. Для сравнения с четвёртой работой по теме № 16 рассматривалась её функция диагностической передачи `UartPut`. В этой работе у UART собственный интерфейс, настройка скорости, обработка ошибок и тесты приёма и передачи. [Фрагмент примера Zzzpize](https://github.com/Zzzpize/EcoLab1/blob/c2169cdebae86b37430004f0936c9373688738cb/MySimpleEcoOS/SourceFiles/MySimpleEcoOS.c#L49-L53)
