package com.airatkhisamiev.accounts.core

/**
 * The raw native methods (ViewModelsJni.cpp), one per C++ view model
 * operation. Handles are native pointers owned by [ReceiptsApp] and
 * [NativeViewModel]; states arrive as JSON (see UiState.kt).
 */
@Suppress("TooManyFunctions") // mirrors core/include/receipts/ui one to one
internal object NativeCore {
    init {
        System.loadLibrary("receipts_jni")
    }

    // The app (receipts::ui::AppViewModel)

    external fun createApp(
        dataDirectory: String,
        caCertificatesDirectory: String,
        decimalSeparator: String,
        groupingSeparator: String,
        symbolFirst: Boolean
    ): Long

    external fun appState(app: Long): String

    external fun destroyApp(app: Long)

    external fun receiptList(app: Long): Long

    external fun review(app: Long, photoPath: String): Long

    external fun receiptDetail(app: Long, localId: String): Long

    external fun models(app: Long): Long

    external fun settings(app: Long): Long

    // Every screen's view model

    external fun state(viewModel: Long): String

    external fun setListener(viewModel: Long, listener: StateListener)

    external fun destroy(viewModel: Long)

    // Screen actions

    external fun loadReceipts(viewModel: Long)

    external fun scan(viewModel: Long)

    external fun setAmount(viewModel: Long, text: String)

    external fun setCurrency(viewModel: Long, text: String)

    external fun setDate(viewModel: Long, text: String)

    external fun setMerchant(viewModel: Long, text: String)

    external fun chooseAlternative(viewModel: Long, index: Int)

    external fun save(viewModel: Long)

    external fun loadReceipt(viewModel: Long)

    external fun removeReceipt(viewModel: Long)

    external fun downloadModels(viewModel: Long)

    external fun setDefaultCurrency(viewModel: Long, text: String)
}

/** Native code calls [onChange] (by name) whenever a view model has new state. */
internal fun interface StateListener {
    fun onChange()
}
