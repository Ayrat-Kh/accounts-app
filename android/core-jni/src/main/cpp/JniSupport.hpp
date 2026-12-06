#pragma once

// The JNI chores every native method needs: the current thread's JNIEnv,
// string conversion, global references that are released automatically, and
// a guard that keeps C++ exceptions out of the JVM.

#include <jni.h>

#include <exception>
#include <string>
#include <type_traits>

namespace receipts::jni {

// The JNIEnv of the current thread. Native calls arrive on threads Kotlin
// started, which are already attached to the VM.
JNIEnv *currentEnv();

// Kotlin strings are UTF-16; the core speaks UTF-8.
std::string toStdString(JNIEnv *env, jstring text);

// Only for ASCII text, such as JSON with every other character escaped:
// NewStringUTF expects "modified" UTF-8, which differs for emoji.
jstring toJString(JNIEnv *env, const std::string &ascii);

void throwIllegalState(JNIEnv *env, const char *message);

// Runs body and turns a C++ exception into a Kotlin IllegalStateException.
// An exception that escaped into the JVM would abort the process without a
// trace. The core reports expected failures in its states, so this is only
// for bugs.
template <class Body>
auto guarded(JNIEnv *env, Body &&body) -> std::invoke_result_t<Body> {
    try {
        return body();
    } catch (const std::exception &error) {
        throwIllegalState(env, error.what());
    } catch (...) {
        throwIllegalState(env, "unknown native error");
    }
    if constexpr (!std::is_void_v<std::invoke_result_t<Body>>) {
        return {}; // ignored: Kotlin sees the exception
    }
}

// Owns a JNI global reference, so a Kotlin object can be kept beyond one call.
class GlobalRef {
public:
    GlobalRef(JNIEnv *env, jobject object) : object_(env->NewGlobalRef(object)) {}
    ~GlobalRef() { currentEnv()->DeleteGlobalRef(object_); }
    GlobalRef(const GlobalRef &) = delete;
    GlobalRef &operator=(const GlobalRef &) = delete;

    jobject get() const { return object_; }

private:
    jobject object_;
};

} // namespace receipts::jni
