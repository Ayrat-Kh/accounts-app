#include "JniSupport.hpp"

#include <string_view>

namespace receipts::jni {

namespace {

JavaVM *storedVm = nullptr;

bool isHighSurrogate(char32_t unit) {
    return unit >= 0xD800 && unit <= 0xDBFF;
}

bool isLowSurrogate(char32_t unit) {
    return unit >= 0xDC00 && unit <= 0xDFFF;
}

void appendUtf8(std::string &out, char32_t codePoint) {
    if (codePoint < 0x80) {
        out += static_cast<char>(codePoint);
    } else if (codePoint < 0x800) {
        out += static_cast<char>(0xC0 | (codePoint >> 6));
        out += static_cast<char>(0x80 | (codePoint & 0x3F));
    } else if (codePoint < 0x10000) {
        out += static_cast<char>(0xE0 | (codePoint >> 12));
        out += static_cast<char>(0x80 | ((codePoint >> 6) & 0x3F));
        out += static_cast<char>(0x80 | (codePoint & 0x3F));
    } else {
        out += static_cast<char>(0xF0 | (codePoint >> 18));
        out += static_cast<char>(0x80 | ((codePoint >> 12) & 0x3F));
        out += static_cast<char>(0x80 | ((codePoint >> 6) & 0x3F));
        out += static_cast<char>(0x80 | (codePoint & 0x3F));
    }
}

std::string utf8FromUtf16(std::u16string_view text) {
    std::string out;
    out.reserve(text.size());
    for (std::size_t i = 0; i < text.size(); ++i) {
        char32_t codePoint = text[i];
        if (isHighSurrogate(codePoint) && i + 1 < text.size() && isLowSurrogate(text[i + 1])) {
            codePoint = 0x10000 + ((codePoint - 0xD800) << 10) + (text[++i] - 0xDC00);
        } else if (isHighSurrogate(codePoint) || isLowSurrogate(codePoint)) {
            codePoint = 0xFFFD; // a lone half of a pair: not a character
        }
        appendUtf8(out, codePoint);
    }
    return out;
}

} // namespace

JNIEnv *currentEnv() {
    JNIEnv *env = nullptr;
    if (storedVm->GetEnv(reinterpret_cast<void **>(&env), JNI_VERSION_1_6) == JNI_EDETACHED) {
        storedVm->AttachCurrentThread(&env, nullptr);
    }
    return env;
}

std::string toStdString(JNIEnv *env, jstring text) {
    if (text == nullptr) {
        return {};
    }
    std::u16string utf16(static_cast<std::size_t>(env->GetStringLength(text)), u'\0');
    env->GetStringRegion(text, 0, static_cast<jsize>(utf16.size()), reinterpret_cast<jchar *>(utf16.data()));
    return utf8FromUtf16(utf16);
}

jstring toJString(JNIEnv *env, const std::string &ascii) {
    return env->NewStringUTF(ascii.c_str());
}

void throwIllegalState(JNIEnv *env, const char *message) {
    jclass exceptionClass = env->FindClass("java/lang/IllegalStateException");
    env->ThrowNew(exceptionClass, message);
    env->DeleteLocalRef(exceptionClass);
}

} // namespace receipts::jni

extern "C" JNIEXPORT jint JNI_OnLoad(JavaVM *vm, void *) {
    receipts::jni::storedVm = vm;
    return JNI_VERSION_1_6;
}
