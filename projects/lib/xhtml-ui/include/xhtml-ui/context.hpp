#pragma once

namespace xhtml
{

struct context_options
{
    void* memory_resource = nullptr;
};

class context;

[[nodiscard]] context make_context(context_options options = {});

} // namespace xhtml
