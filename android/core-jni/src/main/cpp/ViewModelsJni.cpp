// The native methods of com.airatkhisamiev.accounts.core.NativeCore: one per
// view model operation, each a straight call into receipts::ui. Handles are
// heap pointers that Kotlin owns and frees through destroyApp / destroy.

#include "BoundViewModel.hpp"
#include "JniSupport.hpp"
#include "StateJson.hpp"

#include "receipts/ui/AppViewModel.hpp"

#include <cstddef>
#include <utility>

using namespace receipts::jni;
using namespace receipts::ui;

namespace {

AppViewModel &appOf(jlong handle) {
    return *reinterpret_cast<AppViewModel *>(handle);
}

// Calls a view model action, e.g. perform(env, handle, &ReviewViewModel::scan).
template <class ViewModel, class... Parameters, class... Arguments>
void perform(JNIEnv *env, jlong handle, void (ViewModel::*action)(Parameters...), Arguments &&...arguments) {
    guarded(env, [&] { (viewModelOf<ViewModel>(handle).*action)(std::forward<Arguments>(arguments)...); });
}

} // namespace

// The JNI name of NativeCore's method `name`.
#define NATIVE(type, name) extern "C" JNIEXPORT type JNICALL Java_com_airatkhisamiev_accounts_core_NativeCore_##name

// --- The app --------------------------------------------------------------

NATIVE(jlong, createApp)(JNIEnv *env, jobject, jstring dataDirectory, jstring caCertificatesDirectory,
                         jstring decimalSeparator, jstring groupingSeparator, jboolean symbolFirst) {
    return guarded(env, [&] {
        AppConfig config;
        config.dataDirectory = toStdString(env, dataDirectory);
        config.caCertificatesDirectory = toStdString(env, caCertificatesDirectory);
        config.moneyStyle = {.decimalSeparator = toStdString(env, decimalSeparator),
                             .groupingSeparator = toStdString(env, groupingSeparator),
                             .symbolFirst = symbolFirst == JNI_TRUE};
        return reinterpret_cast<jlong>(new AppViewModel(std::move(config)));
    });
}

NATIVE(jstring, appState)(JNIEnv *env, jobject, jlong app) {
    return guarded(env, [&] { return toJString(env, toJson(appOf(app).state())); });
}

NATIVE(void, destroyApp)(JNIEnv *, jobject, jlong app) {
    delete &appOf(app);
}

NATIVE(jlong, receiptList)(JNIEnv *env, jobject, jlong app) {
    return guarded(env, [&] { return toHandle(appOf(app).receiptList()); });
}

NATIVE(jlong, review)(JNIEnv *env, jobject, jlong app, jstring photoPath) {
    return guarded(env, [&] { return toHandle(appOf(app).review(toStdString(env, photoPath))); });
}

NATIVE(jlong, receiptDetail)(JNIEnv *env, jobject, jlong app, jstring localId) {
    return guarded(env, [&] { return toHandle(appOf(app).receiptDetail(toStdString(env, localId))); });
}

NATIVE(jlong, models)(JNIEnv *env, jobject, jlong app) {
    return guarded(env, [&] { return toHandle(appOf(app).models()); });
}

NATIVE(jlong, settings)(JNIEnv *env, jobject, jlong app) {
    return guarded(env, [&] { return toHandle(appOf(app).settings()); });
}

// --- Every view model -----------------------------------------------------

NATIVE(jstring, state)(JNIEnv *env, jobject, jlong viewModel) {
    return guarded(env, [&] { return toJString(env, fromHandle(viewModel).stateJson()); });
}

NATIVE(void, setListener)(JNIEnv *env, jobject, jlong viewModel, jobject listener) {
    guarded(env, [&] { fromHandle(viewModel).setListener(env, listener); });
}

NATIVE(void, destroy)(JNIEnv *, jobject, jlong viewModel) {
    delete &fromHandle(viewModel);
}

// --- Screen actions -------------------------------------------------------

NATIVE(void, loadReceipts)(JNIEnv *env, jobject, jlong viewModel) {
    perform(env, viewModel, &ReceiptListViewModel::load);
}

NATIVE(void, scan)(JNIEnv *env, jobject, jlong viewModel) {
    perform(env, viewModel, &ReviewViewModel::scan);
}

NATIVE(void, setAmount)(JNIEnv *env, jobject, jlong viewModel, jstring text) {
    perform(env, viewModel, &ReviewViewModel::setAmount, toStdString(env, text));
}

NATIVE(void, setCurrency)(JNIEnv *env, jobject, jlong viewModel, jstring text) {
    perform(env, viewModel, &ReviewViewModel::setCurrency, toStdString(env, text));
}

NATIVE(void, setDate)(JNIEnv *env, jobject, jlong viewModel, jstring text) {
    perform(env, viewModel, &ReviewViewModel::setDate, toStdString(env, text));
}

NATIVE(void, setMerchant)(JNIEnv *env, jobject, jlong viewModel, jstring text) {
    perform(env, viewModel, &ReviewViewModel::setMerchant, toStdString(env, text));
}

NATIVE(void, chooseAlternative)(JNIEnv *env, jobject, jlong viewModel, jint index) {
    perform(env, viewModel, &ReviewViewModel::chooseAlternative, static_cast<std::size_t>(index));
}

NATIVE(void, save)(JNIEnv *env, jobject, jlong viewModel) {
    perform(env, viewModel, &ReviewViewModel::save);
}

NATIVE(void, loadReceipt)(JNIEnv *env, jobject, jlong viewModel) {
    perform(env, viewModel, &ReceiptDetailViewModel::load);
}

NATIVE(void, removeReceipt)(JNIEnv *env, jobject, jlong viewModel) {
    perform(env, viewModel, &ReceiptDetailViewModel::remove);
}

NATIVE(void, downloadModels)(JNIEnv *env, jobject, jlong viewModel) {
    perform(env, viewModel, &ModelsViewModel::download);
}

NATIVE(void, setDefaultCurrency)(JNIEnv *env, jobject, jlong viewModel, jstring text) {
    perform(env, viewModel, &SettingsViewModel::setDefaultCurrency, toStdString(env, text));
}
