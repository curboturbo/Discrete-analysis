# Дискретный анализ — Лабораторные работы

Реализации классических алгоритмов и структур данных на C++17. Каждая лабораторная включает бенчмарки и прогрессивные тесты (от 100 до 1 000 000+ элементов).

---

## Содержание

| №   | Тема                  | Алгоритм / структура данных   | Сложность             |
| --- | --------------------- | ----------------------------- | --------------------- |
| 1   | [Bucket Sort](#lab-1--bucket-sort) | Блочная сортировка | O(n + k)         |
| 2   | [AVL Tree](#lab-2--avl-tree)       | АВЛ-дерево         | O(log n)         |
| 3   | [Z-Function](#lab-3--z-function)   | Z-функция          | O(n + m)         |
| 4   | [Suffix Tree](#lab-4--suffix-tree) | Суффиксное дерево  | O(n) построение  |

---

## Lab 1 — Bucket Sort

**Файлы:** `lab1/lab1.cpp`, `lab1/benchmark.cpp`

Блочная сортировка для вещественных ключей в диапазоне `[-100, 100]`.

![Bucket Sort](assets/bucket_sort.svg)

- Структура `keyValue`: вещественный ключ + строковое значение
- 201 корзина; внутри каждой — сортировка вставками
- Адаптивный режим: количество корзин подстраивается под размер входа
- Шаблонный динамический массив `Array<T>` с удвоением ёмкости

**Тесты:** 100 · 1K · 10K · 1M · 5M элементов

---

## Lab 2 — AVL Tree

**Файлы:** `lab2/avl.h`, `lab2/avl.cpp`, `lab2/main.cpp`, `lab2/benchmark.cpp`

Самобалансирующееся BST на строковых ключах со значениями `unsigned long long`.

![AVL Tree](assets/avl_tree.svg)

- Операции: `Add`, `Delete`, `Find`
- Балансировка: одиночные и двойные повороты (LL / RR / LR / RL)
- Сериализация / десериализация дерева
- Бенчмарк против `std::map` (красно-чёрное дерево) и `std::unordered_map` (хэш-таблица)
- Профилирование через callgrind

**Тесты:** 10K · 100K · 1M операций

---

## Lab 3 — Z-Function

**Файлы:** `lab3/z.cpp`, `lab3/benchmark.cpp`

Линейный поиск слова-паттерна в многострочном тексте.

![Z-Function](assets/z_function.svg)

- `BuildZFunction()` — Z-массив за O(n)
- `BuildZ()` — работает на потоке токенов, а не символов
- Выдаёт номер строки и позицию слова для каждого вхождения
- Регистронезависимый поиск

**Тесты:** 100 · 1K · 10K · 100K · 1M элементов + sim-вариант

---

## Lab 4 — Suffix Tree

**Файлы:** `lab4/suffix_tree.h`, `lab4/suffix.cpp`, `lab4/contest.cpp`, `lab4/benchmark.cpp`

Суффиксное дерево по алгоритму Укконена (онлайн-построение за O(n)).

![Suffix Tree](assets/suffix_tree.svg)

- Класс `Node`: сжатые рёбра (`start`/`end`), суффиксные ссылки, индекс суффикса
- Класс `SuffixTrie`: активная точка (`activeNode / activeEdge / activeLength`), счётчик `remain`
- Метод `find()` — все вхождения паттерна, результат отсортирован

**Тесты:** те же уровни, что в lab3

---

## Вспомогательный модуль — Dynamic Array

**Файлы:** `dynamic_array/din.h`, `dynamic_array/din.cpp`

Шаблонный динамический массив общего назначения: перегруженные операторы, проверка границ, сохранение в файл. Используется как вспомогательный компонент в лабораторных.

---

## Сборка и запуск

Проект настроен для сборки через **CMake** (рекомендуется GCC 14).

```bash
# Клонирование и сборка
git clone <repo-url>
cd DA
cmake -B build
cmake --build build

# Запуск тестов (пример для lab1)
cd lab1
bash wrapper.sh
```

**Dev-контейнер (Docker):** репозиторий содержит `.devcontainer/` — достаточно открыть папку в VS Code с установленным расширением Dev Containers.

---

## Требования

| Инструмент | Версия    |
| ---------- | --------- |
| GCC        | ≥ 14      |
| CMake      | ≥ 3.20    |
| Python     | ≥ 3.x (для генераторов тестов) |
| Docker     | опционально (devcontainer)     |

---

## Структура репозитория

```
DA/
├── assets/             # SVG-диаграммы для README
├── .devcontainer/      # Docker + VS Code конфигурация
├── dynamic_array/      # Шаблонный динамический массив
├── lab1/               # Bucket Sort
│   ├── lab1.cpp
│   ├── benchmark.cpp
│   ├── generic.py
│   ├── wrapper.sh
│   └── progressive_test/
├── lab2/               # AVL Tree
│   ├── avl.h / avl.cpp
│   ├── main.cpp
│   ├── benchmark.cpp
│   ├── wrapper.sh
│   └── test/
├── lab3/               # Z-Function
│   ├── z.cpp
│   ├── benchmark.cpp
│   ├── wrapper.sh
│   └── test/
└── lab4/               # Suffix Tree (Ukkonen)
    ├── suffix_tree.h / suffix.cpp
    ├── contest.cpp
    ├── benchmark.cpp
    ├── wrapper.sh
    └── test/
```
