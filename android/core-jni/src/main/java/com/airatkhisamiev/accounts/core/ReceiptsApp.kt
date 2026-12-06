package com.airatkhisamiev.accounts.core

import java.text.DecimalFormat
import java.text.NumberFormat
import java.util.Locale
import kotlinx.serialization.json.Json

/**
 * The C++ AppViewModel: created once per process, it opens the core, says
 * which screen comes first and creates each screen's view model.
 */
class ReceiptsApp(dataDirectory: String, moneyStyle: MoneyStyle = MoneyStyle.of(Locale.getDefault())) : AutoCloseable {
    private val handle =
        NativeCore.createApp(
            dataDirectory = dataDirectory,
            caCertificatesDirectory = ANDROID_CA_CERTIFICATES,
            decimalSeparator = moneyStyle.decimalSeparator,
            groupingSeparator = moneyStyle.groupingSeparator,
            symbolFirst = moneyStyle.symbolFirst
        )

    /** Decided at startup; it doesn't change while the app runs. */
    val state: AppState = Json.decodeFromString(NativeCore.appState(handle))

    fun receiptList() = ReceiptListViewModel(NativeCore.receiptList(handle))

    fun review(photoPath: String) = ReviewViewModel(NativeCore.review(handle, photoPath))

    fun receiptDetail(localId: String) = ReceiptDetailViewModel(NativeCore.receiptDetail(handle, localId))

    fun models() = ModelsViewModel(NativeCore.models(handle))

    fun settings() = SettingsViewModel(NativeCore.settings(handle))

    override fun close() = NativeCore.destroyApp(handle)

    private companion object {
        // Android's system trust store, in the hashed layout OpenSSL understands.
        const val ANDROID_CA_CERTIFICATES = "/system/etc/security/cacerts"
    }
}

/** How the user's locale writes amounts; the core formats every amount with it. */
data class MoneyStyle(val decimalSeparator: String, val groupingSeparator: String, val symbolFirst: Boolean) {
    companion object {
        fun of(locale: Locale): MoneyStyle {
            val format = NumberFormat.getCurrencyInstance(locale) as? DecimalFormat
            val symbols = format?.decimalFormatSymbols
            return MoneyStyle(
                decimalSeparator = (symbols?.monetaryDecimalSeparator ?: '.').toString(),
                groupingSeparator = (symbols?.groupingSeparator ?: ',').toString(),
                // "¤#,##0.00" has the symbol in its prefix, "#,##0.00 ¤" doesn't.
                symbolFirst = format?.positivePrefix?.isNotEmpty() ?: true
            )
        }
    }
}
