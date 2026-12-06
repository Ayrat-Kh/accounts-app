import Foundation
import ReceiptsCore

/// Opens the core once at startup and creates each screen's model.
final class ReceiptsApp {
    private let core: receipts.ui.AppViewModel

    init(dataDirectory: URL, locale: Locale = .current) {
        var config = receipts.ui.AppConfig()
        config.dataDirectory = std.string(dataDirectory.path)
        config.moneyStyle = .of(locale)
        // caCertificatesDirectory stays empty: OpenSSL finds macOS's /etc/ssl/cert.pem.
        core = receipts.ui.AppViewModel(config)
    }

    var startScreen: receipts.ui.Screen { core.state().startScreen }
    var startupError: String? { core.state().error.value.map(String.init) }

    func receiptList() -> ReceiptListModel { ScreenModel(core.receiptList()) }
    func review(photoPath: String) -> ReviewModel { ScreenModel(core.review(std.string(photoPath))) }
    func receiptDetail(localId: String) -> ReceiptDetailModel { ScreenModel(core.receiptDetail(std.string(localId))) }
    func models() -> ModelsModel { ScreenModel(core.models()) }
    func settings() -> SettingsModel { ScreenModel(core.settings()) }
}

extension receipts.ui.MoneyStyle {
    /// How `locale` writes amounts, e.g. "1.234,56 €" in Germany.
    static func of(_ locale: Locale) -> Self {
        let currency = NumberFormatter()
        currency.locale = locale
        currency.numberStyle = .currency
        var style = Self()
        style.decimalSeparator = std.string(currency.decimalSeparator ?? ".")
        style.groupingSeparator = std.string(currency.groupingSeparator ?? ",")
        style.symbolFirst = !currency.positivePrefix.isEmpty
        return style
    }
}
