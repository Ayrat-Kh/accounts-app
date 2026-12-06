#pragma once

#include "receipts/Result.hpp"

#include <string>

namespace receipts::ui {

// A sentence for the user, for any failure a screen can run into.
std::string userMessage(const Error &error);

} // namespace receipts::ui
