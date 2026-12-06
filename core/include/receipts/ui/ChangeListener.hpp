#pragma once

// How a view model tells its screen that the state changed.
//
// A plain C function pointer plus the host object it belongs to, rather than
// std::function: Swift can hand C function pointers to C++, but not
// closures. Kotlin goes through JNI and doesn't mind either way.
//
// The callback runs on the thread that changed the state (often a
// background thread). It should only schedule a re-read of state() on the
// UI thread.

namespace receipts::ui {

using ChangeCallback = void (*)(void *context);

struct ChangeListener {
    void *context = nullptr;
    ChangeCallback callback = nullptr;

    void operator()() const {
        if (callback != nullptr) {
            callback(context);
        }
    }
};

} // namespace receipts::ui
