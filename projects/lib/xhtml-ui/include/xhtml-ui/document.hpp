#pragma once

#include <system_error>
#include <string_view>

#include <xhtml-ui/expected.hpp>

namespace xhtml
{

struct parse_options
{
    bool validate_namespaces = true;
    bool preserve_whitespace = false;
};

class context;
class document;
class parse_error;

[[nodiscard]] document parse_document(
    context& ctx,
    std::string_view source,
    parse_options options = {});

[[nodiscard]] expected<document, std::error_code> try_parse_document(
    context& ctx,
    std::string_view source,
    parse_options options = {}) noexcept;

} // namespace xhtml
