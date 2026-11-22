# Лабораторная работа 3 События битонной сортировки

Это версия Eco.Lab1 из первой работы с поддержкой точек подключения. Клиент создаёт у Eco два экземпляра по одному CID и подключает к каждому двух приёмников. Сами приёмники различают источники по указателю, который приходит в обратном вызове.

## Запуск

Из корня репозитория после подключения Eco.Framework:

```sh
python3 scripts/lab.py test --lab 3
python3 scripts/lab.py demo --lab 3
python3 scripts/lab.py build --lab 3
```

Установка SDK описана в [общем README](../README.md). `test` проверяет сортировку и одну подписку с ASan и UBSan. `demo` запускает отдельный клиент с двумя источниками и двумя приёмниками. Он печатает состояния сети, имена отправителя и приёмника, итоговые статусы.

| Что проверить | Файл |
|---|---|
| Проверка событий одной подписки | [UnitTest.c](UnitTest.c) |
| Сценарий с двумя источниками и двумя приёмниками | [Demo.c](Demo.c) |
| Приёмник и вывод этапов | [TraceSink.c](TraceSink.c) |
| Получение точки подключения, подписка, рассылка | [SortEvents.c](SortEvents.c) |
| Перечисление точек и подписок | [SortEnumerators.c](SortEnumerators.c) |
| Исходящий интерфейс | [IEcoLab1Events.h](../include/IEcoLab1Events.h) |
| Источник событий и вычисление этапов | [CEcoLab1.c](../lab1/SourceFiles/CEcoLab1.c), [BitonicSort.c](../common/src/BitonicSort.c) |
| Общая фабрика, которую вызывает загрузчик Eco | [EcoFactory.c](../common/src/EcoFactory.c) |
| Готовая библиотека arm64 | [Eco.Lab1](../artifacts/macos-arm64/lab3/7DCE6311C35A5497A9FCE0931F6192CF.dylib) |

## Шаблоны АОМК

Исходные C-шаблоны взяты из `Eco.AI.Promts_20260920.zip`, каталог
`Eco.AI.Promts/Templates`. Те же заготовки можно
посмотреть в проекте, сгенерированном Eco Wizard 0.2.2 с опциями `cp,ut`.

| Файл в шаблоне | Где смотреть адаптацию |
|---|---|
| `CROOT.c` | [SortEvents.c](SortEvents.c) — поиск точки по IID и обход приёмников из `Fire_OnMyCallback`. |
| `CROOTConnectionPoint.c` | [SortEvents.c](SortEvents.c) — `GetConnectionInterface`, `GetConnectionPointContainer` и `Advise`. |
| `CROOTEnumConnections.c` | [SortEnumerators.c](SortEnumerators.c) — цикл `Next` по снимку подписок. |
| `CROOTEnumConnectionPoints.c` | [SortEnumerators.c](SortEnumerators.c) — исходные заглушки служат ориентиром для методов перечисления точек. |
| `IROOT.h`, `CROOTSink.c`, `ROOT.c` | [IEcoLab1Events.h](../include/IEcoLab1Events.h), [TraceSink.c](TraceSink.c), [Demo.c](Demo.c) — три события и четыре подписки по схеме из учебного примера. |

Уведомления об авторских правах из шаблонов сохранены здесь.
`CROOTConnectionPoint.c` и `CROOTSink.c`: Copyright (c) 2016 Vladimir Bashev. All rights reserved.
`CROOTEnumConnectionPoints.c` и `CROOTEnumConnections.c`: Copyright (c) 2018 Vladimir Bashev. All rights reserved.

В `GetConnectionInterface` IID копируется в выходной аргумент. `Advise` проверяет
выделение памяти и освобождает запись при отказе `QueryInterface`. `Next`
пишет каждую запись в свой элемент массива и выдаёт на неё отдельную ссылку.
Эти случаи проверены расширенными локальными тестами.

Поставка Eco.Framework 20260918 для macOS arm64 содержит заголовок `IEcoList1`.
Для списка подписок подставлено локальное хранение `EcoConnectionData` через аллокатор Eco,
поскольку в этой поставке отсутствует библиотека `Eco.List1` для arm64 macOS.
Точка, перечислители и приёмники используют публичные интерфейсы SDK.
Сортировка и существующая фабрика взяты из первой работы.

## Контракт

Клиент запрашивает `IEcoConnectionPointContainer` у сортировщика через `QueryInterface`. Контейнер выдаёт `IEcoConnectionPoint` для `IID_IEcoLab1Events`. Точка удерживает сильную ссылку на каждый приёмник до `Unadvise` или уничтожения источника. Cookie действует в пределах выдавшей его точки. Перечислитель хранит снимок связей и собственные ссылки. Элементы, выданные `Next`, освобождает клиент.

Приёмник получает `OnSortBegin` перед сортировкой, `OnSortStage` после завершения всех сравнений этапа и `OnSortEnd` со статусом. В `OnSortBegin` и `OnSortStage` метод `GetStatus` возвращает статус и статистику последнего завершённого запуска. В `OnSortEnd` уже доступны итоговые данные текущей сортировки. Массив индексов в событии заимствован до возврата из вызова. Служебная позиция обозначена `ECO_SORT_PADDING_INDEX`. При ошибке входных данных приходят начало и завершение с ошибкой. Если сортировщик не смог создать снимок подписок, `GetStatus` возвращает ошибку до первой рассылки.

Клиент вызывает методы одного экземпляра последовательно. Подписки меняются между запусками `Sort`. Во время сортировки `Advise`, `Unadvise` и `SetExecutor` возвращают ошибку, а вложенный `Sort` игнорируется. Обратные вызовы выполняются в вызывающем потоке. Все рабочие потоки к этому моменту завершили этап.
