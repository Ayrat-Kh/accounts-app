package com.airatkhisamiev.accounts.core

import kotlinx.serialization.Serializable

// What each screen renders, decoded from the JSON that StateJson.hpp writes.
// Field names and types mirror the C++ structs in core/include/receipts/ui;
// the texts are already formatted for display.

@Serializable
enum class Screen { Setup, Receipts, Failed }

@Serializable
data class AppState(val startScreen: Screen, val error: String?)

@Serializable
data class ReceiptRow(val localId: String, val title: String, val date: String, val amount: String)

@Serializable
data class MonthSection(val month: String, val total: String, val receipts: List<ReceiptRow>)

@Serializable
data class ReceiptListState(val months: List<MonthSection>, val loading: Boolean, val error: String?)

@Serializable
data class ReviewState(
    val scanning: Boolean,
    val amount: String,
    val currency: String,
    val date: String,
    val merchant: String,
    val unsure: Boolean,
    val alternatives: List<String>,
    val saving: Boolean,
    val saved: Boolean,
    val error: String?
)

@Serializable
data class ReceiptDetails(val amount: String, val merchant: String, val date: String, val imagePath: String?)

@Serializable
data class ReceiptDetailState(
    val loading: Boolean,
    val receipt: ReceiptDetails?,
    val deleted: Boolean,
    val error: String?
)

@Serializable
data class ModelsState(
    val downloading: Boolean,
    val progress: Double,
    val progressText: String,
    val ready: Boolean,
    val error: String?
)

@Serializable
data class SettingsState(val defaultCurrency: String)
