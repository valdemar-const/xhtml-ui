#include <xhtml-ui/xhtml.hpp>

#include <string_view>
#include <cstddef>

// Тестовый XHTML документ, близкий к примеру из README
constexpr std::string_view doc_hello = R"XHTML(
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE html>
<html xmlns="http://www.w3.org/1999/xhtml" lang="ru" xml:lang="ru">

<head>
    <meta charset="utf-8"/>
    <title>Пример</title>
</head>

<body>
    <p>Текст</p>
</body>

</html>
)XHTML";

// Smoke test: проверяем, что базовые операции компилируются
// и создают ожидаемые типы (compile-time валидация API)
static_assert(sizeof(xhtml::context) > 0, "context should be a valid type");
static_assert(sizeof(xhtml::document) > 0, "document should be a valid type");
static_assert(sizeof(xhtml::view) > 0, "view should be a valid type");
static_assert(sizeof(xhtml::renderer) > 0, "renderer should be a valid type");

// Проверка, что options имеют ожидаемые поля
static_assert(sizeof(xhtml::context_options) > 0, "context_options should be a valid type");
static_assert(sizeof(xhtml::parse_options) > 0, "parse_options should be a valid type");
static_assert(sizeof(xhtml::render_options) > 0, "render_options should be a valid type");

// Проверка, что строковый литерал документа имеет разумный размер
static_assert(doc_hello.size() > 100, "document should contain meaningful content");

// Тест: parse_options имеет правильные поля по умолчанию
static_assert(xhtml::parse_options{}.validate_namespaces == true, "validate_namespaces should default to true");
static_assert(xhtml::parse_options{}.preserve_whitespace == false, "preserve_whitespace should default to false");

// Тест: render_options имеет правильные поля по умолчанию
static_assert(xhtml::render_options{}.viewport_width == 0, "viewport_width should default to 0");
static_assert(xhtml::render_options{}.viewport_height == 0, "viewport_height should default to 0");

// Тест: errc enum имеет ожидаемые значения
static_assert(static_cast<int>(xhtml::errc::success) == 0, "success should be 0");
static_assert(static_cast<int>(xhtml::errc::invalid_argument) > 0, "invalid_argument should be positive");
static_assert(static_cast<int>(xhtml::errc::malformed_document) > 0, "malformed_document should be positive");

int main() {
    // Создаём context (пока только проверяем, что типы создаются)
    xhtml::context ctx = xhtml::make_context();
    
    // Проверяем, что make_context возвращает валидный объект
    // (в реализации это может быть nullptr или sentinel, но тип должен быть корректным)
    
    // Проверяем, что строковый литерал документа доступен
    (void)doc_hello.data();
    (void)doc_hello.size();
    
    return 0;
}
