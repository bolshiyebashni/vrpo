# Документация VRPO

**Источник:** [bolshiyebashni/vrpo](https://github.com/bolshiyebashni/vrpo)  
**Ветка:** `main`  
**Базовый коммит:** `d54d3dd14a12257de032f9e890df94efba6c8913`  
**Язык и стандарт:** C++20, project toolset `v145`  
**Дата локальной проверки:** 30.12.2026

Этот каталог содержит локальный документационный пакет по требованиям из приложенного PDF. Ничего не опубликовано в GitHub Wiki/Releases и не отправлено в репозиторий.

## С чего начать

1. [Полный отчёт по лабораторной работе](report.md) — все разделы PDF в одном документе.
2. [HTML с блок-схемами](index.html) — автономный просмотр существующих алгоритмов.
3. [План тестирования и тест-кейсы](docs/test_cases.md) — фактические результаты локальной проверки.

## Состав пакета

| Документ | Содержание |
|---|---|
| [report.md](report.md) | Концепция, цели, ТЗ, команда, backlog, Sprint1, Release1, тестирование, анализ и решение о продолжении |
| [docs/product_backlog.md](docs/product_backlog.md) | Product Backlog, User Stories, приоритеты и критерии приёмки |
| [docs/use_cases.md](docs/use_cases.md) | Общая и модульные диаграммы вариантов использования, сценарии |
| [docs/architecture.md](docs/architecture.md) | Модульная схема, интерфейсы, зависимости, алгоритмы и запуск |
| [docs/modules.md](docs/modules.md) | Для каждого модуля: истории, use case, блок-схема, код и тесты |
| [docs/sprint1.md](docs/sprint1.md) | Sprint Backlog, Kanban, Definition of Done и состояние Release1 |
| [docs/test_cases.md](docs/test_cases.md) | План тестирования, позитивные/негативные сценарии и результаты |

## Диаграммы

- Модульная схема: [module_scheme.svg](diagrams/module_scheme.svg).
- Общая use case диаграмма: [use_case_system.svg](diagrams/use_case_system.svg).
- Модульные use case диаграммы: [bindec](diagrams/use_case_bindec.svg), [clock](diagrams/use_case_clock.svg), [schedule](diagrams/use_case_schedule.svg), [timer](diagrams/use_case_timer.svg), [calendar](diagrams/use_case_calendar.svg).
- Блок-схемы алгоритмов: [общая](diagrams/00-general.svg), [bindec](diagrams/01-bindec.svg), [clock](diagrams/02-clock.svg), [schedule](diagrams/03-schedule.svg), [операции schedule](diagrams/03-schedule-helpers.svg), [timer](diagrams/04-timer.svg), [calendar](diagrams/05-calendar.svg).

## Состояние проверки

Локально выполнено **38 проверок**: **33 успешны**, **3 завершились с ошибкой относительно ожидаемых требований**, **2 заблокированы**. Ошибки относятся к валидации `bindec` и переходом от таймера к календарю. Сборка Visual Studio/MSVC заблокирована, потому что в Linux-окружении MSVC отсутствует.


