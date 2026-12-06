#pragma once

// A screen's view model as Kotlin holds it: on the heap behind a jlong handle,
// together with the Kotlin StateListener it notifies of new state.

#include "JniSupport.hpp"
#include "StateJson.hpp"

#include <optional>
#include <string>
#include <utility>

namespace receipts::jni {

// What the natives shared by every screen (state, setListener, destroy) need,
// whatever the view model's type.
class BoundViewModel {
public:
    virtual ~BoundViewModel() = default;
    virtual std::string stateJson() const = 0;
    virtual void setListener(JNIEnv *env, jobject listener) = 0;
};

template <class ViewModel>
class Bound final : public BoundViewModel {
public:
    explicit Bound(ViewModel viewModel) : viewModel_(std::move(viewModel)) {}

    // Kotlin destroys a view model only after its actions have finished, so
    // no notification can be in flight while the listener goes away.
    ~Bound() override { viewModel_.setListener(nullptr, nullptr); }

    std::string stateJson() const override { return toJson(viewModel_.state()); }

    // Called once, right after creation and before any action runs.
    void setListener(JNIEnv *env, jobject listener) override {
        listener_.emplace(env, listener);
        jclass listenerClass = env->GetObjectClass(listener);
        onChange_ = env->GetMethodID(listenerClass, "onChange", "()V");
        env->DeleteLocalRef(listenerClass);
        viewModel_.setListener(this, &Bound::notify);
    }

    ViewModel &viewModel() { return viewModel_; }

private:
    // Runs on the thread of the action that changed the state.
    static void notify(void *context) {
        const auto *self = static_cast<const Bound *>(context);
        currentEnv()->CallVoidMethod(self->listener_->get(), self->onChange_);
    }

    ViewModel viewModel_;
    std::optional<GlobalRef> listener_;
    jmethodID onChange_ = nullptr;
};

template <class ViewModel>
jlong toHandle(ViewModel viewModel) {
    BoundViewModel *bound = new Bound<ViewModel>(std::move(viewModel));
    return reinterpret_cast<jlong>(bound);
}

inline BoundViewModel &fromHandle(jlong handle) {
    return *reinterpret_cast<BoundViewModel *>(handle);
}

// Each screen's Kotlin class only passes handles of its own view model type.
template <class ViewModel>
ViewModel &viewModelOf(jlong handle) {
    return static_cast<Bound<ViewModel> &>(fromHandle(handle)).viewModel();
}

} // namespace receipts::jni
