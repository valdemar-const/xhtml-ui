#pragma once

#include <cstdint>
#include <system_error>

#include <xhtml-ui/expected.hpp>

namespace xhtml
{

struct render_options
{
    std::uint32_t viewport_width  = 0;
    std::uint32_t viewport_height = 0;
};

class context;
class document;
class view;

[[nodiscard]] view layout_document(
    context& ctx,
    document const& doc,
    render_options options = {});

[[nodiscard]] expected<view, std::error_code> try_layout_document(
    context& ctx,
    document const& doc,
    render_options options = {}) noexcept;

} // namespace xhtml
