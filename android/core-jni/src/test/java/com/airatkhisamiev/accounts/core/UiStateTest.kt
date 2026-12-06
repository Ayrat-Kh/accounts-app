package com.airatkhisamiev.accounts.core

import kotlinx.serialization.json.Json
import org.junit.Assert.assertEquals
import org.junit.Assert.assertNull
import org.junit.Test

/** The states decode from JSON exactly as StateJson.hpp writes it. */
class UiStateTest {
    @Test
    fun appStateUsesTheCppEnumNames() {
        val state = Json.decodeFromString<AppState>("""{"startScreen":"Setup","error":null}""")

        assertEquals(AppState(Screen.Setup, error = null), state)
    }

    @Test
    fun receiptListKeepsMonthsAndRowsInOrder() {
        val text =
            """{"months":[{"month":"2026-10","total":"£12.50","receipts":[""" +
                """{"localId":"a1","title":"Tesco","date":"2026-10-13","amount":"£12.50"}]}],""" +
                """"loading":false,"error":null}"""

        val state = Json.decodeFromString<ReceiptListState>(text)

        assertEquals("£12.50", state.months.single().total)
        assertEquals(ReceiptRow("a1", "Tesco", "2026-10-13", "£12.50"), state.months.single().receipts.single())
    }

    @Test
    fun detailWithoutAReceiptYetDecodesToNull() {
        val state =
            Json.decodeFromString<ReceiptDetailState>(
                """{"loading":true,"receipt":null,"deleted":false,"error":null}"""
            )

        assertNull(state.receipt)
    }

    @Test
    fun reviewFormKeepsWhatTheUserTyped() {
        val text =
            """{"scanning":false,"amount":"12.5","currency":"GBP","date":"2026-10-13","merchant":"",""" +
                """"unsure":true,"alternatives":["£3.00","£9.50"],"saving":false,"saved":false,""" +
                """"error":"Please enter an amount, a 3-letter currency and a date."}"""

        val state = Json.decodeFromString<ReviewState>(text)

        assertEquals("12.5", state.amount)
        assertEquals(listOf("£3.00", "£9.50"), state.alternatives)
        assertEquals(true, state.unsure)
    }
}
