# Лабораторная работа 3. События битонной сортировки

**Основная реализация для проверки — [Eco.Lab1](Eco.Lab1/SourceFiles/CEcoLab1.c).** Компонент сохраняет CID и интерфейс сортировки предыдущих работ. В контейнере точек подключения появился исходящий интерфейс с тремя событиями. В агрегированной конфигурации клиент получает контейнер от внешнего `Eco.Lab2`.

| Что открыть | Что проверить |
|---|---|
| [Клиент UnitTest](Eco.Lab1/UnitTestFiles/SourceFiles/EcoLab1.c) | В `EcoMain` клиент получает два сортировщика через шину и вызывает `Advise` у каждого из двух приёмников для каждого сортировщика. `check_sort` сортирует пару чисел и проверяет результат. После каждого запуска клиент проверяет счётчики событий, затем снимает четыре подписки. |
| [Приёмник UnitTest](Eco.Lab1/UnitTestFiles/SourceFiles/CEcoLab1Sink.c) | В [структуре приёмника](Eco.Lab1/UnitTestFiles/HeaderFiles/CEcoLab1Sink.h) находятся таблица событий и методы `Advise` и `Unadvise`. Приёмник хранит отдельный cookie и ссылку на управляющий `IEcoUnknown` каждого из двух источников. Перед освобождением объектов клиент снимает подписки. |
| [Сортирующая сеть](Eco.Lab1/SourceFiles/BitonicSort.c) | После всех сравнений этапа `run_network` вызывает `Fire_OnSortStage`. При параллельном запуске рабочие потоки к этому моменту закончили этап. |
| [Компонент](Eco.Lab1/SourceFiles/CEcoLab1.c) и [интерфейс событий](Eco.Lab1/SharedFiles/IEcoLab1Events.h) | `Fire_OnSortBegin`, `Fire_OnSortStage` и `Fire_OnSortEnd` вызывают метод каждого подписанного приёмника. |
| [Точка подключения](Eco.Lab1/SourceFiles/CEcoLab1ConnectionPoint.c), [перечислитель точек](Eco.Lab1/SourceFiles/CEcoLab1EnumConnectionPoints.c), [перечислитель подписок](Eco.Lab1/SourceFiles/CEcoLab1EnumConnections.c) | Подписка, снятие подписки и время жизни выданных интерфейсов. |
| [Фабрика](Eco.Lab1/SourceFiles/CEcoLab1Factory.c) и [структура экземпляра](Eco.Lab1/HeaderFiles/CEcoLab1.h) | Фабрика получает аллокатор у шины, копирует прототип, вызывает `Create` и `Init`, затем запрашивает интерфейс по IID. |
| [Демонстрация](Demo.c) | Два сортировщика и два приёмника. Первый источник работает в одном потоке, второй — в четырёх. Проверяются итоговые массивы и число событий у каждого приёмника после каждого запуска. |

## Запуск

На Mac с Apple Silicon подключите Eco.Framework и Eco.Education по [общей инструкции](../README.md). Для подписок нужен готовый компонент Eco.List1. В проверенной локальной копии SDK для macOS доступны только заголовки Eco.List1. Исполняемая библиотека для Linux arm64 входит в [поставку Eco v0.1.7](https://github.com/peerf-eco/eco-harness-releases/releases/tag/v0.1.7).

Для нативной сборки на Mac выполните `python3 scripts/lab.py build --lab 3`. При наличии динамического Eco.List1 в каталоге `Eco.List1/BuildFiles/Mac/arm64/DynamicRelease` нативный запуск использует библиотеку SDK. Отдельно полученную библиотеку можно положить в `.eco/components/53884AFC93C448ECAA929C8D3A562281.dylib`. Скрипт и схема `Static` в [проекте Xcode](Eco.Lab1/AssemblyFiles/Mac/Xcode_v123/EcoLab1UnitTest.xcodeproj) подхватывают его из этого каталога. В Xcode задайте `ECO_FRAMEWORK` и `ECO_EDUCATION`, если материалы лежат вне стандартных путей.

При наличии библиотеки macOS выполните команды из корня проекта.

```sh
python3 scripts/lab.py test --lab 3
python3 scripts/lab.py demo --lab 3
python3 scripts/lab.py benchmark --lab 3
```

Готовые библиотеки нашей работы: [Linux arm64](../artifacts/linux-arm64/lab3/7DCE6311C35A5497A9FCE0931F6192CF.so) и [macOS arm64](../artifacts/macos-arm64/lab3/7DCE6311C35A5497A9FCE0931F6192CF.dylib).

Если доступна только библиотека Linux arm64, подготовьте её и образ компилятора при запущенном Docker Desktop.

```sh
curl -fL https://github.com/peerf-eco/eco-harness-releases/releases/download/v0.1.7/marketplace_index.zip -o .eco/marketplace_index.zip
echo '4c15a9548d94f19362614602bf1a864152aca5dc3ad4bc1c1155d68d9f42d143  .eco/marketplace_index.zip' | shasum -a 256 -c - &&
  unzip -oq .eco/marketplace_index.zip 'marketplace_cache/*/SharedFiles/*' 'marketplace_cache/*/BuildFiles/Linux/arm64-v8a/DynamicRelease/*' -d .eco
docker pull --platform linux/arm64 gcc:14-bookworm
```

Затем выполните те же команды `test`, `demo` и `benchmark`. В варианте с Docker скрипт запускает [Makefile](Eco.Lab1/AssemblyFiles/Linux/gcc_v132/Makefile) в Linux arm64. Оба приёмника (`Receiver-1` и `Receiver-2`) при каждой из двух сортировок выводят `begin (2 elements)`, `span=2 stride=1: 1 0` и `end (0)`. Числа после двоеточия — исходные индексы. В демонстрации точка обозначает служебную позицию. Замеры сохраняются в `build/lab3/linux-arm64/benchmark.csv`.

На Linux arm64 и x86-64 выполнены UnitTest и демонстрация. На macOS arm64 собраны компонент и клиент. Для запуска нужен Eco.List1 под macOS. Для Windows x86 и x64 собраны DLL и проверен экспорт фабрики. Для запуска клиента нужен компоновщик, совместимый с библиотекой Eco.System1 из Visual C++ 2010. Для EcoOS AArch64 собрана статическая библиотека. Для запуска событий на EcoOS нужен образ с Eco.System1 и Eco.List1, а также вывод через консоль образа. Доступный компилятор для EcoOS останавливается на `<stdio.h>` в приёмнике UnitTest.

## Источники шаблонов

| Часть | Основа и адаптация |
|---|---|
| Фабрика и экземпляр компонента | Каркас проекта `COM` из учебного Eco Wizard 0.2.2. Экземпляр сохраняет интерфейс сортировки, агрегирование и [композицию второй работы](../lab2/Eco.Lab1/SourceFiles/CEcoLab1.c). |
| Точка подключения, перечислители и приёмник | Шаблоны `CROOTConnectionPoint`, `CROOTEnumConnectionPoints`, `CROOTEnumConnections` и `CROOTSink`. Для сравнения использован заполненный [пример Eco.Lab1](https://github.com/Zzzpize/EcoLab1/tree/a280d359dc680a1a0664a7ae9737054a3c1cbd49/Eco.Lab1). Точка запрашивает `CID_EcoList1` у шины. Перечислитель копирует текущие подписки в отдельный `IEcoList1` по шаблону Wizard. Каждый вызов `Fire_…` получает новый перечислитель. Снятие подписки изменяет рассылку со следующего события. |
| События и визуализация | Контракт и места вызовов заданы для битонной сети. Приёмник показывает индексы после каждого этапа. Один и тот же приёмник может подписаться на несколько экземпляров. |

Шаблоны точек подключения и приёмников — Copyright (c) 2016 Vladimir Bashev. Шаблоны перечислителей — Copyright (c) 2018 Vladimir Bashev. All rights reserved.
