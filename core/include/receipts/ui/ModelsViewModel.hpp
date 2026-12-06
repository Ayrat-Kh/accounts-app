#pragma once

#include "receipts/ui/ChangeListener.hpp"

#include <memory>
#include <optional>
#include <string>

namespace receipts::ui {

struct Session;

struct ModelsState {
    bool downloading = false;
    double progress = 0;      // 0..1
    std::string progressText; // "120 / 350 MB"
    bool ready = false;       // done: the app can move on to the receipts
    std::optional<std::string> error;
};

// One-time setup: downloads the OCR and embedding models (~350 MB).
// Interrupted downloads resume where they stopped.
class ModelsViewModel {
public:
    explicit ModelsViewModel(std::shared_ptr<Session> session);

    ModelsState state() const;
    void setListener(void *context, ChangeCallback callback);

    // Takes minutes and reports progress through the listener. Call it off
    // the UI thread.
    void download();

private:
    struct Impl;
    std::shared_ptr<Impl> impl_;
};

} // namespace receipts::ui
