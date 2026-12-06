#pragma once

#include "receipts/Types.hpp"
#include "receipts/ui/AppViewModel.hpp"

#include <vector>

namespace receipts::ui {

// Groups receipts by the month they were bought in, newest month first,
// keeping each month's receipts in the order given. A month's total is
// summed per currency: euros and dollars don't add up.
std::vector<MonthSection> groupByMonth(const std::vector<Receipt> &receipts, const MoneyStyle &style);

} // namespace receipts::ui
