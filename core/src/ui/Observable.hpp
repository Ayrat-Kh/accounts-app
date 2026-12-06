#pragma once

#include "receipts/ui/ChangeListener.hpp"

#include <mutex>
#include <utility>

namespace receipts::ui {

// A view model's state: a snapshot behind a mutex, plus the listener to tell
// after each change. The listener runs outside the lock, so it may call
// get() straight away.
template <class State>
class Observable {
public:
    explicit Observable(State initial = {}) : state_(std::move(initial)) {}

    State get() const {
        std::lock_guard lock(mutex_);
        return state_;
    }

    void setListener(ChangeListener listener) {
        std::lock_guard lock(mutex_);
        listener_ = listener;
    }

    // Applies `change` to the state, then notifies the listener.
    template <class Change>
    void update(Change change) {
        ChangeListener listener;
        {
            std::lock_guard lock(mutex_);
            change(state_);
            listener = listener_;
        }
        listener();
    }

private:
    mutable std::mutex mutex_;
    State state_;
    ChangeListener listener_;
};

} // namespace receipts::ui
