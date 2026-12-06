package com.airatkhisamiev.accounts

import android.app.Application
import com.airatkhisamiev.accounts.core.ReceiptsApp

class AccountsApplication : Application() {
    /** The C++ core with its view models, opened once for the whole process. */
    lateinit var receipts: ReceiptsApp
        private set

    override fun onCreate() {
        super.onCreate()
        receipts = ReceiptsApp(dataDirectory = filesDir.resolve("receipts").absolutePath)
    }
}
