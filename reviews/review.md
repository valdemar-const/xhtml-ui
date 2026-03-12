# Design Review: XHtml5 UI C++ Library

**Дата:** 2026-03-12  
**Автор:** Architect Mode  
**Версия API:** prototype

---

## Общая оценка: **хороший, продуманный API**

Библиотека следует современным практикам C++ и имеет чистую архитектуру.

---

## ✅ Сильные стороны

### 1. Чистое разделение ответственности

Три явные стадии — parsing → layout → rendering — это классический pipeline, который:
- Позволяет кэшировать промежуточные результаты
- Упрощает тестирование каждого этапа изолированно
- Даёт пользователю контроль над жизненным циклом объектов

### 2. Dual error handling API

Паттерн `parse_document` / `try_parse_document` — отличный выбор:
- Throwing API для простых сценариев
- `std::expected` для кода, где исключения нежелательны
- Унификация через `std::error_code` и `xhtml::errc`

### 3. Extensible options pattern

Структуры `context_options`, `parse_options`, `render_options` с дефолтными значениями позволяют расширять API без ломки бинарной совместимости.

### 4. Value-oriented дизайн

Типы `document`, `view` — это handles/values, а не интерфейсы с методами. Это упрощает:
- Копирование и перемещение
- Тестирование
- Сериализацию состояния

### 5. Umbrella-header

`xhtml.hpp` включает все необходимые заголовки — удобно для быстрого старта.

---

## ⚠️ Замечания и вопросы

### 1. Несоответствие в примере

В README пример использует:
```cpp
#include <xhtml-ui/xhtml-ui.hpp>
```
Но umbrella-header называется `xhtml.hpp`. Нужно либо переименовать файл, либо исправить пример.

**Рекомендация:** Исправить путь в примере на `#include <xhtml-ui/xhtml.hpp>`

### 2. Именование `render_options`

Структура `render_options` определена в `view.hpp`, но используется и в `render()`. Это создаёт путаницу:
- `render_options` содержит `viewport_width/height` — это скорее **layout options**
- Для рендеринга могут понадобиться другие опции (antialiasing, clear color, etc.)

**Рекомендация:** Переименовать в `layout_options` или разделить на два типа.

### 3. Роль `context` в `layout_document`

Зачем `context` нужен при layout? Если он нужен только для аллокаций — это ок. Если для доступа к shared resources (fonts, images) — стоит явно задокументировать.

### 4. `expected<void, std::error_code>`

В `try_render()` используется `expected<void, ...>`. Это работает, но есть альтернативы:
- `std::error_code` напрямую (проще)
- Специальный тип `result<void>` с монадическими операциями

### 5. Детализация ошибок парсинга

`errc::malformed_document` — слишком грубо. Для реального использования нужны:
- Позиция ошибки (line, column)
- Контекст (snippet)
- Конкретная причина

**Рекомендация:** Расширить `parse_error` или добавить `parse_error_info`.

### 6. Отсутствие `display_list`

В roadmap упомянут `paint_command` / `display_list` — это правильное направление. Сейчас `view` совмещает layout result и rendering IR, что затрудняет:
- Partial redraw
- Batching
- Caching

---

## 📋 Рекомендации

| Приоритет | Задача | Файлы |
|-----------|--------|-------|
| High | Исправить путь в примере | `README.md` |
| Medium | Разделить `render_options` → `layout_options` + `render_options` | `view.hpp`, `render.hpp` |
| Medium | Добавить source location в ошибки парсинга | `error.hpp` |
| Low | Рассмотреть `result<T>` alias | `expected.hpp` |
| Low | Документировать инварианты `view` после изменения `document` | Документация |

---

## Архитектурная диаграмма

```mermaid
flowchart LR
    subgraph Input
        SRC[XHTML Source]
    end
    
    subgraph Pipeline
        PARSE[parsing] --> LAYOUT[layout] --> RENDER[rendering]
    end
    
    subgraph Output
        DOC[document] --> VIEW[view] --> FRAME[Frame Buffer]
    end
    
    SRC --> PARSE
    PARSE --> DOC
    LAYOUT --> VIEW
    RENDER --> FRAME
    
    CTX[context] -.-> PARSE
    CTX -.-> LAYOUT
    
    RND[renderer] -.-> RENDER
```

---

## Заключение

API библиотеки демонстрирует хороший дизайн с правильным разделением ответственности. Основные замечания касаются именования и детализации ошибок. Roadmap содержит правильные направления развития (display_list, partial redraw).
