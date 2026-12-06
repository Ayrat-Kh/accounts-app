import ReceiptsCore

// Each screen's actions, forwarded to its core view model. Whether an
// action runs in the background follows the comments in the core's headers.

typealias ReceiptListModel = ScreenModel<receipts.ui.ReceiptListViewModel>
typealias ReviewModel = ScreenModel<receipts.ui.ReviewViewModel>
typealias ReceiptDetailModel = ScreenModel<receipts.ui.ReceiptDetailViewModel>
typealias ModelsModel = ScreenModel<receipts.ui.ModelsViewModel>
typealias SettingsModel = ScreenModel<receipts.ui.SettingsViewModel>

extension ScreenModel where ViewModel == receipts.ui.ReceiptListViewModel {
    func load() { performInBackground { $0.load() } }
}

extension ScreenModel where ViewModel == receipts.ui.ReviewViewModel {
    func scan() { performInBackground { $0.scan() } }
    func setAmount(_ text: String) { perform { $0.setAmount(std.string(text)) } }
    func setCurrency(_ text: String) { perform { $0.setCurrency(std.string(text)) } }
    func setDate(_ text: String) { perform { $0.setDate(std.string(text)) } }
    func setMerchant(_ text: String) { perform { $0.setMerchant(std.string(text)) } }
    func chooseAlternative(_ index: Int) { perform { $0.chooseAlternative(index) } }
    func save() { performInBackground { $0.save() } }
}

extension ScreenModel where ViewModel == receipts.ui.ReceiptDetailViewModel {
    func load() { performInBackground { $0.load() } }
    func remove() { performInBackground { $0.remove() } }
}

extension ScreenModel where ViewModel == receipts.ui.ModelsViewModel {
    func download() { performInBackground { $0.download() } }
}

extension ScreenModel where ViewModel == receipts.ui.SettingsViewModel {
    func setDefaultCurrency(_ text: String) { perform { $0.setDefaultCurrency(std.string(text)) } }
}
