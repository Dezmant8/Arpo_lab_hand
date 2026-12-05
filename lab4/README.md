# Лабораторная работа 4. Компонент UART для Raspberry Pi 3B

Тема № 7 из «Списка заданий (часть 2)». Компонент Eco.Uart1Lab управляет портом UART0 (PL011) через регистры BCM2837. Клиент для Eco OS получает частоту через Mailbox, открывает порт через шину Eco, выводит результат самопроверки через Virtual FrameBuffer и возвращает в последовательный терминал каждый принятый байт.

[Отчёт в Word](report.docx) · [Сборка компонента для Eco OS AArch64](../artifacts/ecoos-arm64/lab4/libABEAF60061DB4BD99069992F52B8C41D.a)

## Сборка и запуск на macOS Apple Silicon

Нужны make, Python 3, системный компилятор C для теста регистров и QEMU с командой `qemu-system-aarch64`. В таблице приведены пути от корня репозитория. Содержимое каждого архива преподавателя распаковывается непосредственно в указанную папку.

| Архив | Куда распаковать |
|---|---|
| `Eco.Lab4_20261202.zip` | `.eco/lab4/Template/` |
| `Eco.Framework_20261201.zip` | `.eco/lab4/Eco.Framework/` |
| `eco-aarch64-none-elf-gcc-13.2.0-macos-arm64.zip` | `.eco/lab4/eco-aarch64-none-elf-gcc-13.2.0-macos-arm64/` |

Для другого расположения можно задать абсолютные пути в переменных `ECO_LAB4_TEMPLATE`, `ECO_FRAMEWORK` и `ECO_TOOLCHAIN`. Последняя указывает на каталог, внутри которого лежит папка `eco-aarch64-none-elf-gcc-13.2.0-macos-arm64`. Makefile преподавателя использует в названии каталога сборки `aarch64_gcc_13_2_1`, а фактическая версия компилятора в поставке — 13.2.0. [Папка с поставкой](https://1drv.ms/f/c/1fbab0790ec5f450/ElD0xQ55sLoggB8pTAAAAAABDFPTxRzN5_Nk3Q7fsAlX1A?e=7MQgOy)

Из корня репозитория:

```sh
make -C lab4 test
make -C lab4 run
```

Первая команда собирает компонент и образ, проверяет логику регистров и запускает эмулятор без окна. Вторая использует `run.sh` из шаблона преподавателя с `-M raspi3b -serial stdio` и окном Cocoa. После строки `UART ready` вводите текст в запустившем QEMU терминале. Гость возвращает введённые байты, а окно QEMU показывает состояние видеобуфера. Для сборки без запуска используйте `make -C lab4`. Образ появится в `lab4/MySimpleEcoOS/AssemblyFiles/EcoOS/aarch64_gcc_13_2_1/kernel8.img`.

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

Основой послужили фабрика из Eco.Mutex1Lab, статический экземпляр по образцу Eco.MemoryManager1Lab и проект MySimpleEcoOS. Загрузочный файл `entry.S`, сценарий компоновки `startup.ld` и скрипт `run.sh` берутся из архива преподавателя при сборке и запуске. Для сравнения с четвёртой работой по теме № 16 рассматривалась её функция диагностической передачи `UartPut`. В этой работе у UART собственный интерфейс, настройка скорости, обработка ошибок и тесты приёма и передачи. [Фрагмент примера Zzzpize](https://github.com/Zzzpize/EcoLab1/blob/c2169cdebae86b37430004f0936c9373688738cb/MySimpleEcoOS/SourceFiles/MySimpleEcoOS.c#L49-L53)
