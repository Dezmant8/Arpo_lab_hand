# Лабораторная работа 3. События битонной сортировки

Один экземпляр [Eco.Lab1](Eco.Lab1/SourceFiles/CEcoLab1.c) уведомляет два приёмника. В основе — сортировка из первой работы и проект Eco Wizard 0.2.2 с точками подключения. CID компонента и интерфейс сортировки сохранены.

## Что проверить

| Файл | Назначение |
|---|---|
| [EcoLab1.c](Eco.Lab1/UnitTestFiles/SourceFiles/EcoLab1.c) | Клиент запрашивает один сортировщик через шину, находит точку подключения через `IEcoConnectionPointContainer` и подписывает два приёмника через `Advise`. Проверяет сортировку `[3, 1, 4, 2]` и снимает обе подписки через `Unadvise`. |
| [CEcoLab1Sink.c](Eco.Lab1/UnitTestFiles/SourceFiles/CEcoLab1Sink.c) | Приёмник выводит начало, этапы и завершение сортировки. Адрес после `Sink` позволяет различить два экземпляра. Номера подписок в UnitTest хранит клиент в `cAdvise`. |
| [IEcoLab1Events.h](Eco.Lab1/SharedFiles/IEcoLab1Events.h) и [CEcoLab1.c](Eco.Lab1/SourceFiles/CEcoLab1.c) | События `OnSortBegin`, `OnSortStage` и `OnSortEnd`. Начало и завершение вызываются в `Sort`. |
| [BitonicSort.c](Eco.Lab1/SourceFiles/BitonicSort.c) | В `run_network` после завершения всех сравнений этапа вызывается `Fire_OnSortStage`. |
| [Точка подключения](Eco.Lab1/SourceFiles/CEcoLab1ConnectionPoint.c), [перечислитель точек](Eco.Lab1/SourceFiles/CEcoLab1EnumConnectionPoints.c), [перечислитель подписок](Eco.Lab1/SourceFiles/CEcoLab1EnumConnections.c) | Создание и снятие подписок, перечисление текущих подключений. |
| [Фабрика](Eco.Lab1/SourceFiles/CEcoLab1Factory.c) и [структура экземпляра](Eco.Lab1/HeaderFiles/CEcoLab1.h) | Копирование прототипа, вызовы `Create`, `Init` и запрос интерфейса по IID. |
| [Demo.c](Demo.c) | Проверка количества событий на четырёх потоках. Оба приёмника получают шесть этапов, после отключения первого только второй получает следующие три. Здесь используются методы `Advise` и `Unadvise` самого приёмника. |

## Запуск

На Mac с Apple Silicon подключите Eco.Framework по [общей инструкции](../README.md). Для подписок нужен готовый компонент Eco.List1. В проверенной локальной копии SDK для macOS доступны только заголовки Eco.List1. Исполняемая библиотека для Linux arm64 входит в [поставку Eco v0.1.7](https://github.com/peerf-eco/eco-harness-releases/releases/tag/v0.1.7).

Для нативной сборки на Mac выполните `python3 scripts/lab.py build --lab 3`. При наличии динамического Eco.List1 в каталоге `Eco.List1/BuildFiles/Mac/arm64/DynamicRelease` нативный запуск использует библиотеку SDK. Отдельно полученную библиотеку можно положить в `.eco/components/53884AFC93C448ECAA929C8D3A562281.dylib`. Скрипт и схема `Static` в [проекте Xcode](Eco.Lab1/AssemblyFiles/Mac/Xcode_v123/EcoLab1UnitTest.xcodeproj) подхватывают его из этого каталога. Путь к SDK в Xcode задаётся через `ECO_FRAMEWORK`.

Команды из корня проекта для обоих вариантов запуска приведены ниже.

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

Затем выполните те же команды `test`, `demo` и `benchmark`. В варианте с Docker скрипт запускает [Makefile](Eco.Lab1/AssemblyFiles/Linux/gcc_v132/Makefile) в Linux arm64. В UnitTest оба приёмника выводят начало, три этапа и `end (0)`. Числа после `indices` — исходные индексы. Последний порядок `1 3 0 2` даёт значения `1 2 3 4`. В демонстрации точкой отмечена служебная позиция. Замеры без вывода событий сохраняются в `build/lab3/linux-arm64/benchmark.csv`.

## Источники шаблонов

В Eco Wizard выбраны проект COM на C, точки подключения и UnitTest. Использованы шаблоны `CROOT`, `CROOTFactory`, `CROOTConnectionPoint`, `CROOTEnumConnectionPoints`, `CROOTEnumConnections` и `CROOTSink`. Для сравнения использован [пример Eco.Lab1](https://github.com/Zzzpize/EcoLab1/tree/a280d359dc680a1a0664a7ae9737054a3c1cbd49/Eco.Lab1).

Шаблоны точек подключения и приёмников — Copyright (c) 2016 Vladimir Bashev. Шаблоны перечислителей — Copyright (c) 2018 Vladimir Bashev. All rights reserved.
