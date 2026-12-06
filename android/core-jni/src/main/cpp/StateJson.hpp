#pragma once

// How each screen's state crosses JNI: as JSON whose keys are the C++ field
// names. The @Serializable classes in UiState.kt mirror these structs one to
// one, so a field added here must be added there.

#include "receipts/ui/AppViewModel.hpp"

#include <nlohmann/json.hpp>

#include <string>

// nlohmann finds these functions by argument-dependent lookup, so they have to
// live in the states' own namespace.
namespace receipts::ui {

NLOHMANN_JSON_SERIALIZE_ENUM(Screen,
                             {{Screen::Setup, "Setup"}, {Screen::Receipts, "Receipts"}, {Screen::Failed, "Failed"}})
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_ONLY_SERIALIZE(AppState, startScreen, error)

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_ONLY_SERIALIZE(ReceiptRow, localId, title, date, amount)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_ONLY_SERIALIZE(MonthSection, month, total, receipts)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_ONLY_SERIALIZE(ReceiptListState, months, loading, error)

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_ONLY_SERIALIZE(ReviewState, scanning, amount, currency, date, merchant, unsure,
                                                  alternatives, saving, saved, error)

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_ONLY_SERIALIZE(ReceiptDetails, amount, merchant, date, imagePath)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_ONLY_SERIALIZE(ReceiptDetailState, loading, receipt, deleted, error)

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_ONLY_SERIALIZE(ModelsState, downloading, progress, progressText, ready, error)

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_ONLY_SERIALIZE(SettingsState, defaultCurrency)

} // namespace receipts::ui

namespace receipts::jni {

// Pure ASCII (every other character escaped), so toJString can carry it, and
// with invalid UTF-8 from OCR replaced instead of throwing.
template <class State>
std::string toJson(const State &state) {
    constexpr int compact = -1;
    constexpr bool asciiOnly = true;
    return nlohmann::json(state).dump(compact, ' ', asciiOnly, nlohmann::json::error_handler_t::replace);
}

} // namespace receipts::jni
