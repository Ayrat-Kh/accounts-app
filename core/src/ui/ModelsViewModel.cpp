#include "receipts/ui/ModelsViewModel.hpp"

#include "ui/Observable.hpp"
#include "ui/Session.hpp"
#include "ui/UserMessage.hpp"

namespace receipts::ui {

namespace {

constexpr std::uint64_t bytesPerMegabyte = 1024 * 1024;

std::string megabytes(std::uint64_t done, std::uint64_t total) {
    return std::to_string(done / bytesPerMegabyte) + " / " + std::to_string(total / bytesPerMegabyte) + " MB";
}

} // namespace

struct ModelsViewModel::Impl : ProgressListener {
    std::shared_ptr<Session> session;
    Observable<ModelsState> state;

    explicit Impl(std::shared_ptr<Session> shared) : session(std::move(shared)) {}

    void onProgress(std::uint64_t bytesDone, std::uint64_t bytesTotal) override {
        state.update([&](ModelsState &models) {
            models.progress = bytesTotal > 0 ? static_cast<double>(bytesDone) / static_cast<double>(bytesTotal) : 0;
            models.progressText = megabytes(bytesDone, bytesTotal);
        });
    }
};

ModelsViewModel::ModelsViewModel(std::shared_ptr<Session> session)
    : impl_(std::make_shared<Impl>(std::move(session))) {}

ModelsState ModelsViewModel::state() const {
    return impl_->state.get();
}

void ModelsViewModel::setListener(void *context, ChangeCallback callback) {
    impl_->state.setListener({context, callback});
}

void ModelsViewModel::download() {
    impl_->state.update([](ModelsState &state) {
        state.downloading = true;
        state.error.reset();
    });
    const auto downloaded = impl_->session->service->downloadModels(impl_.get());
    impl_->state.update([&](ModelsState &state) {
        state.downloading = false;
        if (downloaded) {
            state.ready = true;
        } else {
            state.error = userMessage(downloaded.error());
        }
    });
}

} // namespace receipts::ui
