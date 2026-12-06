#include "receipts/ui/AppViewModel.hpp"

#include "platform/SystemLogger.hpp"
#include "ui/Session.hpp"
#include "ui/UserMessage.hpp"

#include <filesystem>
#include <map>
#include <mutex>

namespace receipts::ui {

namespace {

// Offline, the core stores no secrets (they are sign-in tokens and model
// server keys). Kept in memory until a platform store is needed.
class MemorySecureStore : public SecureStore {
public:
    std::optional<std::string> read(const std::string &key) override {
        std::lock_guard lock(mutex_);
        const auto found = values_.find(key);
        return found == values_.end() ? std::nullopt : std::optional(found->second);
    }
    void write(const std::string &key, const std::string &value) override {
        std::lock_guard lock(mutex_);
        values_[key] = value;
    }
    void remove(const std::string &key) override {
        std::lock_guard lock(mutex_);
        values_.erase(key);
    }

private:
    std::mutex mutex_;
    std::map<std::string, std::string> values_;
};

CoreConfig coreConfig(const AppConfig &config) {
    CoreConfig core;
    core.dataDirectory = config.dataDirectory;
    core.apiBaseUrl = config.apiBaseUrl;
    core.modelOrigin = config.modelOrigin;
    core.ocrLanguages = config.ocrLanguages;
    if (!config.caCertificatesDirectory.empty()) {
        core.caCertificatesDirectory = config.caCertificatesDirectory;
    }
    // Left empty on purpose: the review screen fills in the user's current
    // default, so changing the setting takes effect at once.
    core.defaultCurrency = "";
    return core;
}

} // namespace

AppViewModel::AppViewModel(AppConfig config)
    : AppViewModel(std::move(config), std::make_shared<MemorySecureStore>(),
                   std::make_shared<platform::SystemLogger>()) {}

AppViewModel::AppViewModel(AppConfig config, std::shared_ptr<SecureStore> secureStore, std::shared_ptr<Logger> logger) {
    auto service = ReceiptsService::create(coreConfig(config), std::move(secureStore), std::move(logger));
    if (!service) {
        state_ = {.startScreen = Screen::Failed, .error = userMessage(service.error())};
        return;
    }
    const bool modelsReady = (*service)->modelsReady();
    session_ = std::make_shared<Session>(
        std::move(*service), std::filesystem::path(config.dataDirectory) / "preferences.json", config.moneyStyle);
    state_ = {.startScreen = modelsReady ? Screen::Receipts : Screen::Setup, .error = std::nullopt};
}

AppState AppViewModel::state() const {
    return state_;
}

ReceiptListViewModel AppViewModel::receiptList() const {
    return ReceiptListViewModel(session_);
}

ReviewViewModel AppViewModel::review(std::string photoPath) const {
    return {session_, std::move(photoPath)};
}

ReceiptDetailViewModel AppViewModel::receiptDetail(std::string localId) const {
    return {session_, std::move(localId)};
}

ModelsViewModel AppViewModel::models() const {
    return ModelsViewModel(session_);
}

SettingsViewModel AppViewModel::settings() const {
    return SettingsViewModel(session_);
}

} // namespace receipts::ui
