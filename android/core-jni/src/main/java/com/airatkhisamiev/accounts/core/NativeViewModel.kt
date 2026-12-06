package com.airatkhisamiev.accounts.core

import androidx.lifecycle.ViewModel
import kotlinx.coroutines.CoroutineDispatcher
import kotlinx.coroutines.CoroutineScope
import kotlinx.coroutines.Dispatchers
import kotlinx.coroutines.Job
import kotlinx.coroutines.SupervisorJob
import kotlinx.coroutines.flow.MutableStateFlow
import kotlinx.coroutines.flow.StateFlow
import kotlinx.coroutines.flow.asStateFlow
import kotlinx.coroutines.joinAll
import kotlinx.coroutines.launch
import kotlinx.serialization.KSerializer
import kotlinx.serialization.json.Json

/**
 * A C++ view model (core/include/receipts/ui) seen from Compose: its state
 * as a [StateFlow] that follows every change the core announces.
 *
 * Subclasses only forward user actions. Slow ones go through [inBackground];
 * instant ones (typing) are called directly, so a text field shows exactly
 * what the core accepted before the next key press.
 */
abstract class NativeViewModel<S> internal constructor(
    protected val handle: Long,
    private val serializer: KSerializer<S>,
    dispatcher: CoroutineDispatcher = Dispatchers.IO
) : ViewModel() {
    private val mutableState = MutableStateFlow(readState())
    val state: StateFlow<S> = mutableState.asStateFlow()

    // Not viewModelScope: that is cancelled when the screen goes away, but a
    // native call can't be interrupted and must finish before the handle is freed.
    private val work = CoroutineScope(SupervisorJob() + dispatcher)

    init {
        NativeCore.setListener(handle) { mutableState.value = readState() }
    }

    protected fun inBackground(action: () -> Unit) {
        work.launch { action() }
    }

    override fun onCleared() {
        val running = work.coroutineContext[Job]?.children?.toList().orEmpty()
        work.launch {
            running.joinAll()
            NativeCore.destroy(handle)
        }
    }

    private fun readState(): S = Json.decodeFromString(serializer, NativeCore.state(handle))
}
