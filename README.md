# XHtml5 user interface c++ library

Библиотека проектируется как тонкое STL/Boost-подобное API поверх XHTML parsing/layout/rendering pipeline.
Текущий прототип публичного API задаёт явные стадии:
- parsing
- layout
- rendering

Приоритеты дизайна:
- минимальный и предсказуемый user-facing API
- явная передача объектов вместо hidden current state
- value/function oriented стиль с небольшим числом верхнеуровневых типов
- возможность расширять renderer/backend без протекания деталей реализации в ядро

## Public API prototype

[projects/lib/xhtml-ui/include/xhtml-ui/xhtml.hpp](projects/lib/xhtml-ui/include/xhtml-ui/xhtml.hpp) теперь выступает как umbrella-header и включает тематические заголовки:
- [projects/lib/xhtml-ui/include/xhtml-ui/context.hpp](projects/lib/xhtml-ui/include/xhtml-ui/context.hpp)
- [projects/lib/xhtml-ui/include/xhtml-ui/document.hpp](projects/lib/xhtml-ui/include/xhtml-ui/document.hpp)
- [projects/lib/xhtml-ui/include/xhtml-ui/view.hpp](projects/lib/xhtml-ui/include/xhtml-ui/view.hpp)
- [projects/lib/xhtml-ui/include/xhtml-ui/render.hpp](projects/lib/xhtml-ui/include/xhtml-ui/render.hpp)
- [projects/lib/xhtml-ui/include/xhtml-ui/error.hpp](projects/lib/xhtml-ui/include/xhtml-ui/error.hpp)

В них уже оформлены базовые сущности прототипа:
- `xhtml::context`
- `xhtml::document`
- `xhtml::view`
- `xhtml::renderer`
- `xhtml::context_options`
- `xhtml::parse_options`
- `xhtml::render_options`
- `xhtml::errc`
- `xhtml::parse_error`
- `xhtml::render_error`

и базовые операции:
- `xhtml::make_context`
- `xhtml::parse_document`
- `xhtml::try_parse_document`
- `xhtml::layout_document`
- `xhtml::try_layout_document`
- `xhtml::render`
- `xhtml::try_render`
- `xhtml::error_category`
- `xhtml::make_error_code`

Такой каркас задаёт ещё один уровень вложенности API без фиксации конкретной реализации DOM, layout engine и renderer backend.

## Example

```cpp
#include <xhtml-ui/xhtml-ui.hpp>
#include <xhtml-ui/renderer/opengl33.hpp>

#include <string_view>

const std::string_view doc_hello = R"XHTML(
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE html>
<html xmlns="http://www.w3.org/1999/xhtml" lang="ru" xml:lang="ru">

<head>
    <meta charset="utf-8" />
    <title>Пример</title>
</head>

<body>
    <p>Текст</p>
</body>

</html>
)XHTML";

int main(int argc, char* argv[]) {
    xhtml::context ctx        = xhtml::make_context();
    xhtml::renderer renderer  = xhtml::make_renderer_opengl33();

    xhtml::document doc       = xhtml::parse_document(ctx, doc_hello);
    xhtml::view document_view = xhtml::layout_document(ctx, doc, {
        .viewport_width = 1280,
        .viewport_height = 720,
    });

    xhtml::render(renderer, document_view);
    return 0;
}
```

## Design notes

- `context` — process/runtime-level services and shared resources.
- `document` — parsed XHTML document handle.
- `view` — layout result prepared for rendering.
- `renderer` — backend-facing rendering abstraction.
- `parse_*` и `layout_*` отделены от `render`, чтобы API оставался composable и testable.
- `*_options` закладывают место для дальнейшего расширения без ломки сигнатур.
- throwing API использует `parse_document` / `layout_document` / `render`.
- nothrow API использует `try_parse_document` / `try_layout_document` / `try_render` и возвращает `std::expected<..., std::error_code>`.
- модель ошибок унифицируется вокруг `xhtml::errc`, `xhtml::make_error_code` и exception-типов на базе `std::system_error`.

## Roadmap

Краткосрочные шаги:
- стабилизировать throwing/nothrow контракты вокруг [`parse_document()`](projects/lib/xhtml-ui/include/xhtml-ui/document.hpp:22), [`try_parse_document()`](projects/lib/xhtml-ui/include/xhtml-ui/document.hpp:27), [`layout_document()`](projects/lib/xhtml-ui/include/xhtml-ui/view.hpp:20), [`try_layout_document()`](projects/lib/xhtml-ui/include/xhtml-ui/view.hpp:25), [`render()`](projects/lib/xhtml-ui/include/xhtml-ui/render.hpp:15), [`try_render()`](projects/lib/xhtml-ui/include/xhtml-ui/render.hpp:20)
- оформить полноценную реализацию error domain за интерфейсами [`xhtml::error_category()`](projects/lib/xhtml-ui/include/xhtml-ui/error.hpp:31) и [`xhtml::make_error_code()`](projects/lib/xhtml-ui/include/xhtml-ui/error.hpp:32)
- определить минимальный контракт для backend entry points вроде `xhtml-ui/renderer/opengl33.hpp`

Среднесрочные шаги:
- развести layout result и paint/rendering IR более явно
- ввести промежуточную абстракцию `paint_command` или `display_list` между [`layout_document()`](projects/lib/xhtml-ui/include/xhtml-ui/view.hpp:20) и [`render()`](projects/lib/xhtml-ui/include/xhtml-ui/render.hpp:15)
- сохранить простой фасад [`render(renderer&, view const&, ...)`](projects/lib/xhtml-ui/include/xhtml-ui/render.hpp:15) для обычного пользовательского сценария
- позже добавить расширенный путь вида `build_display_list(view const&)` и `render(renderer&, display_list const&, ...)`

Долгосрочные шаги:
- уточнить модель partial redraw, batching и caching поверх display list/painter layer
- стабилизировать backend-agnostic rendering contract без протекания деталей layout internals в renderer
- при необходимости разнести публичный API дальше по слоям `dom`, `layout`, `paint`, `render`
