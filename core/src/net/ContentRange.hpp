#pragma once

#include <charconv>
#include <cstdint>
#include <optional>
#include <string_view>

namespace receipts::net {

// The full size of a ranged resource: "bytes 0-8388607/309855456" -> 309855456.
inline std::optional<std::uint64_t> totalSizeFromContentRange(std::string_view header) {
    const auto slash = header.rfind('/');
    std::uint64_t total = 0;
    if (slash == std::string_view::npos ||
        std::from_chars(header.data() + slash + 1, header.data() + header.size(), total).ec != std::errc{}) {
        return std::nullopt;
    }
    return total;
}

} // namespace receipts::net
