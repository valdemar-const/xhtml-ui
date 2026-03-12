#pragma once

#include <system_error>

namespace xhtml
{

enum class errc
{
    success = 0,
    invalid_argument,
    invalid_encoding,
    malformed_document,
    unsupported_feature,
    layout_failure,
    render_failure,
};

class parse_error : public std::system_error
{
public:
    using std::system_error::system_error;
};

class render_error : public std::system_error
{
public:
    using std::system_error::system_error;
};

[[nodiscard]] std::error_category const& error_category() noexcept;
[[nodiscard]] std::error_code make_error_code(errc code) noexcept;

} // namespace xhtml

namespace std
{

template <>
struct is_error_code_enum<xhtml::errc> : true_type
{
};

} // namespace std
