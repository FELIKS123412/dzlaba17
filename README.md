# Мини-проект «Arrays» (`dzlaba17`, вариант 7)

Консольная программа на языке Си для работы с одномерными динамическими массивами (`malloc`, `realloc`, `free`) в компактном модульном оформлении (Практическая работа 17, вариант 7 + ДЗ 13, 14, 17).

## 1. Структура проекта

```text
dzlaba17/
├── dzlaba17/
│   ├── src/
│   │   ├── arrays.h
│   │   ├── arrays.c
│   │   └── main.c
│   ├── dzlaba17.vcxproj
│   └── dzlaba17.vcxproj.filters
├── tests/
│   ├── test_arrays.c
│   └── run_tests.sh
├── Makefile
├── dzlaba17.sln
├── .gitignore
└── README.md
```

## 2. Реализованные задания (вариант 7)

- **Лаб. 8 (зад. 4, вар. 7):** `calculate(x)` — вычисление `y = x − 3·cos²(1.04·x)` на отрезке `[0; 2]`.
- **Лаб. 13 (зад. 1, вар. 7):** `calc_elements()` — создание нового массива с уменьшением каждого элемента на `1.0`.
- **Лаб. 17 (зад. 1):** `full_elements()`, `put_elements()`, выделение `malloc` и освобождение `free`.
- **ДЗ 13 (вар. 7):** `get_min_pos()` — поиск индекса первого минимального элемента (число элементов до него).
- **ДЗ 14 (вар. 7):** `copyArray()` — копирование `dst` последних элементов в начало массива через указатели, если они больше исходных.
- **Лаб. 17 (зад. 2.1–2.3, вар. 7):** `sum_elements()`, `find_element()`, `min_in_value_range()` (минимум среди значений в интервале `[A, B]`).
- **Лаб. 17 (зад. 3.1–3.2, вар. 7):** `delete_k()`, `delete_min_and_max()` (удаление min и max со сжатием `realloc`), `insert_around_min()` (вставка `-999` до и после минимального элемента через `realloc`).
- **ДЗ 17 (вар. 7):** `slice_from_first_local_max()` — пошаговое формирование хвоста массива через безопасный `realloc` (с временным указателем) начиная с первого локального максимума; при отсутствии локального максимума возвращает `NULL` и размер `0`.

## 3. Сборка и запуск

### Visual Studio
Откройте [dzlaba17.sln](dzlaba17.sln) в Visual Studio и запустите сборку (`Ctrl+F5`).

### MSVC (Developer Command Prompt)
```bat
cl /nologo /W4 /utf-8 /std:c11 /Idzlaba17\src dzlaba17\src\main.c dzlaba17\src\arrays.c /Fe:arrays.exe
cl /nologo /W4 /utf-8 /std:c11 /Idzlaba17\src tests\test_arrays.c dzlaba17\src\arrays.c /Fe:test_arrays.exe
test_arrays.exe
arrays.exe
```

### Make / GCC
```bash
make
make test
make run
```

## 4. Информация о разработчике

- **ФИО:** `Губский Данил Максимович`
- **Группа:** `бОТИ-261`
- **Вариант:** `7`
