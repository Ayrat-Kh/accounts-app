package com.airatkhisamiev.accounts.core

// One class per screen, each forwarding user actions to its C++ view model.
// Created by ReceiptsApp; the logic behind every call lives in the core.

/** Home: every receipt, grouped by month. */
class ReceiptListViewModel internal constructor(handle: Long) :
    NativeViewModel<ReceiptListState>(handle, ReceiptListState.serializer()) {
    /** Call whenever the screen appears: other screens may have changed the list. */
    fun load() = inBackground { NativeCore.loadReceipts(handle) }
}

/** The form after taking a photo. Scanning starts as soon as it is created. */
class ReviewViewModel internal constructor(handle: Long) :
    NativeViewModel<ReviewState>(handle, ReviewState.serializer()) {
    init {
        inBackground { NativeCore.scan(handle) }
    }

    fun setAmount(text: String) = NativeCore.setAmount(handle, text)

    fun setCurrency(text: String) = NativeCore.setCurrency(handle, text)

    fun setDate(text: String) = NativeCore.setDate(handle, text)

    fun setMerchant(text: String) = NativeCore.setMerchant(handle, text)

    fun chooseAlternative(index: Int) = NativeCore.chooseAlternative(handle, index)

    fun save() = inBackground { NativeCore.save(handle) }
}

/** One stored receipt. Loads as soon as it is created. */
class ReceiptDetailViewModel internal constructor(handle: Long) :
    NativeViewModel<ReceiptDetailState>(handle, ReceiptDetailState.serializer()) {
    init {
        inBackground { NativeCore.loadReceipt(handle) }
    }

    fun remove() = inBackground { NativeCore.removeReceipt(handle) }
}

/** One-time download of the OCR and embedding models. */
class ModelsViewModel internal constructor(handle: Long) :
    NativeViewModel<ModelsState>(handle, ModelsState.serializer()) {
    fun download() = inBackground { NativeCore.downloadModels(handle) }
}

class SettingsViewModel internal constructor(handle: Long) :
    NativeViewModel<SettingsState>(handle, SettingsState.serializer()) {
    fun setDefaultCurrency(text: String) = NativeCore.setDefaultCurrency(handle, text)
}
