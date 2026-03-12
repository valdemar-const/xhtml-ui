#pragma once

#include <system_error>

#include <xhtml-ui/expected.hpp>
#include <xhtml-ui/view.hpp>

namespace xhtml
{

class renderer;
class render_error;
class view;

void render(
    renderer& out,
    view const& document_view,
    render_options options = {});

[[nodiscard]] expected<void, std::error_code> try_render(
    renderer& out,
    view const& document_view,
    render_options options = {}) noexcept;

} // namespace xhtml
