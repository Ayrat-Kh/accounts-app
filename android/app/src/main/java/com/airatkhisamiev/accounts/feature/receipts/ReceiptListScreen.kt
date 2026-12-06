package com.airatkhisamiev.accounts.feature.receipts

import androidx.compose.foundation.clickable
import androidx.compose.foundation.layout.Arrangement
import androidx.compose.foundation.layout.Box
import androidx.compose.foundation.layout.Row
import androidx.compose.foundation.layout.fillMaxSize
import androidx.compose.foundation.layout.fillMaxWidth
import androidx.compose.foundation.layout.padding
import androidx.compose.foundation.lazy.LazyColumn
import androidx.compose.foundation.lazy.items
import androidx.compose.material.icons.Icons
import androidx.compose.material.icons.filled.CameraAlt
import androidx.compose.material.icons.filled.Settings
import androidx.compose.material3.ExperimentalMaterial3Api
import androidx.compose.material3.ExtendedFloatingActionButton
import androidx.compose.material3.HorizontalDivider
import androidx.compose.material3.Icon
import androidx.compose.material3.IconButton
import androidx.compose.material3.ListItem
import androidx.compose.material3.MaterialTheme
import androidx.compose.material3.Scaffold
import androidx.compose.material3.Text
import androidx.compose.material3.TopAppBar
import androidx.compose.runtime.Composable
import androidx.compose.runtime.LaunchedEffect
import androidx.compose.runtime.getValue
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.unit.dp
import androidx.lifecycle.compose.collectAsStateWithLifecycle
import com.airatkhisamiev.accounts.core.MonthSection
import com.airatkhisamiev.accounts.core.ReceiptListViewModel
import com.airatkhisamiev.accounts.core.ReceiptRow

@OptIn(ExperimentalMaterial3Api::class)
@Composable
fun ReceiptListScreen(
    viewModel: ReceiptListViewModel,
    onScan: () -> Unit,
    onOpen: (localId: String) -> Unit,
    onSettings: () -> Unit
) {
    val state by viewModel.state.collectAsStateWithLifecycle()
    // Runs again whenever the screen comes back, e.g. after saving a receipt.
    LaunchedEffect(Unit) { viewModel.load() }

    Scaffold(
        topBar = {
            TopAppBar(
                title = { Text("Receipts") },
                actions = {
                    IconButton(onClick = onSettings) { Icon(Icons.Default.Settings, contentDescription = "Settings") }
                }
            )
        },
        floatingActionButton = {
            ExtendedFloatingActionButton(
                onClick = onScan,
                icon = { Icon(Icons.Default.CameraAlt, contentDescription = null) },
                text = { Text("Scan") }
            )
        }
    ) { padding ->
        LazyColumn(Modifier.padding(padding).fillMaxSize()) {
            state.error?.let { error ->
                item { Text(error, Modifier.padding(16.dp), color = MaterialTheme.colorScheme.error) }
            }
            state.months.forEach { month ->
                item(key = month.month) { MonthHeader(month) }
                items(month.receipts, key = { it.localId }) { receipt -> ReceiptRowItem(receipt, onOpen) }
            }
        }
        if (state.months.isEmpty() && !state.loading && state.error == null) {
            Box(Modifier.padding(padding).fillMaxSize(), contentAlignment = Alignment.Center) {
                Text("No receipts yet. Tap Scan to add one.")
            }
        }
    }
}

@Composable
private fun MonthHeader(month: MonthSection) {
    Row(
        modifier = Modifier.fillMaxWidth().padding(horizontal = 16.dp, vertical = 12.dp),
        horizontalArrangement = Arrangement.SpaceBetween
    ) {
        Text(month.month, style = MaterialTheme.typography.titleMedium)
        Text(month.total, style = MaterialTheme.typography.titleMedium)
    }
    HorizontalDivider()
}

@Composable
private fun ReceiptRowItem(receipt: ReceiptRow, onOpen: (localId: String) -> Unit) {
    ListItem(
        modifier = Modifier.clickable { onOpen(receipt.localId) },
        headlineContent = { Text(receipt.title) },
        supportingContent = { Text(receipt.date) },
        trailingContent = { Text(receipt.amount) }
    )
}
