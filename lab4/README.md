# Лабораторная работа 4. Компонент UART для Raspberry Pi 3B

Тема № 7, раздел «Задачи ARM (Raspberry)». Компонент [Eco.Uart1Lab](Eco.Uart1Lab) управляет UART0 (PL011). Клиент [MySimpleEcoOS.c](MySimpleEcoOS/SourceFiles/MySimpleEcoOS.c) получает компонент через шину Eco, проверяет его интерфейсы и возвращает в терминал принятые байты.

## Запуск

Готовый [kernel8.img](MySimpleEcoOS/AssemblyFiles/EcoOS/aarch64_gcc_13_2_1/kernel8.img) лежит рядом с `run.sh` и `run.bat`. Установите QEMU с `qemu-system-aarch64` в PATH. Из корня репозитория выполните

```sh
cd lab4/MySimpleEcoOS/AssemblyFiles/EcoOS/aarch64_gcc_13_2_1
```

Запустите `bash run.sh` на macOS или Linux, `run.bat` в Windows. Скрипты выбирают `-M raspi3b`. На экране гостя появится результат самопроверки. После строки `UART ready` вводите текст в терминале для проверки эха.

## Сборка из исходников

Нужны GNU Make, GCC 13.2.0 преподавателя для вашей ОС и библиотеки из `Eco.Framework_20261201.zip`. Проекты основаны на `Eco.Lab4_20261202.zip`. Укажите абсолютные пути без пробелов. `ECO_TOOLCHAIN` — родитель каталога `eco-aarch64-none-elf-gcc-13.2.0-…`, а `ECO_FRAMEWORK` — каталог с `Eco.Core1`, `Eco.IPCC.Mailbox1` и `Eco.VFB1`. [Поставка преподавателя](https://1drv.ms/f/c/1fbab0790ec5f450/ElD0xQ55sLoggB8pTAAAAAABDFPTxRzN5_Nk3Q7fsAlX1A?e=7MQgOy)

Пример для macOS и Linux

```sh
export ECO_TOOLCHAIN=/path/to/toolchains
export ECO_FRAMEWORK=/path/to/Eco.Framework
```

Пример для Windows cmd

```bat
set "ECO_TOOLCHAIN=C:\Eco\Toolchains"
set "ECO_FRAMEWORK=C:\Eco\Eco.Framework"
```

Из корня репозитория соберите сначала компонент, затем гостевую ОС

```sh
make -C lab4/Eco.Uart1Lab/AssemblyFiles/EcoOS/aarch64_gcc_13_2_1
make -C lab4/MySimpleEcoOS/AssemblyFiles/EcoOS/aarch64_gcc_13_2_1 Pi3-64
```

Для отладочной сборки добавьте `DEBUG=1` к обеим командам. Обычная сборка сохраняет [библиотеку компонента](Eco.Uart1Lab/BuildFiles/EcoOS/arm64-v8a/StaticRelease/libABEAF60061DB4BD99069992F52B8C41D.a) в `StaticRelease`, отладочная — в `StaticDebug`. Образ ОС в обоих случаях записывается рядом со скриптами запуска.

## Проверки

При загрузке гостевой клиент проверяет получение `IEcoUart1` через `IEcoUnknown`, время жизни порта, открытие несколькими клиентами и ошибки аргументов. [Клиент и примеры](MySimpleEcoOS/SourceFiles/MySimpleEcoOS.c)

[registers.c](Eco.Uart1Lab/UnitTestFiles/SourceFiles/registers.c) проверяет делитель скорости, состояния FIFO и четыре флага ошибок PL011. Пример запуска из каталога `lab4` на macOS или Linux

```sh
cc -std=c89 -DECO_OS -isystem "$ECO_FRAMEWORK/Eco.Core1/SharedFiles" -IEco.Uart1Lab/HeaderFiles -IEco.Uart1Lab/SharedFiles Eco.Uart1Lab/UnitTestFiles/SourceFiles/registers.c Eco.Uart1Lab/SourceFiles/Pl011.c -o /tmp/eco-uart-registers
/tmp/eco-uart-registers
```

[serial_echo.py](Eco.Uart1Lab/UnitTestFiles/SourceFiles/serial_echo.py) загружает готовый образ в QEMU и сравнивает отправленные и принятые байты. Выполните из каталога `lab4` (в Windows используйте `python`)

```sh
python3 Eco.Uart1Lab/UnitTestFiles/SourceFiles/serial_echo.py MySimpleEcoOS/AssemblyFiles/EcoOS/aarch64_gcc_13_2_1/kernel8.img
```

Фабрика основана на Eco.Mutex1Lab, статический экземпляр порта — на примере Eco.MemoryManager1Lab. Регистры PL011 описаны в `Doc/BCM2837-ARM-Peripherals.pdf` из шаблона, § 13.4. В работе по теме № 16 для сравнения использована функция диагностической передачи символа. [Пример Zzzpize](https://github.com/Zzzpize/EcoLab1/blob/c2169cdebae86b37430004f0936c9373688738cb/MySimpleEcoOS/SourceFiles/MySimpleEcoOS.c#L49-L53)
