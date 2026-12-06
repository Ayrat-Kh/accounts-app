package com.airatkhisamiev.accounts.ui

import android.net.Uri
import androidx.compose.runtime.Composable
import androidx.lifecycle.viewmodel.compose.viewModel
import androidx.navigation.NavHostController
import androidx.navigation.compose.NavHost
import androidx.navigation.compose.composable
import androidx.navigation.compose.rememberNavController
import com.airatkhisamiev.accounts.core.ReceiptsApp
import com.airatkhisamiev.accounts.core.Screen
import com.airatkhisamiev.accounts.feature.detail.ReceiptDetailScreen
import com.airatkhisamiev.accounts.feature.models.ModelsScreen
import com.airatkhisamiev.accounts.feature.receipts.ReceiptListScreen
import com.airatkhisamiev.accounts.feature.review.ReviewScreen
import com.airatkhisamiev.accounts.feature.scan.ScanScreen
import com.airatkhisamiev.accounts.feature.settings.SettingsScreen
import com.airatkhisamiev.accounts.feature.startup.StartupFailedScreen

/** Every screen of the app, and how they connect. */
private object Routes {
    const val MODELS = "models"
    const val RECEIPTS = "receipts"
    const val SCAN = "scan"
    const val REVIEW = "review/{photo}"
    const val DETAIL = "detail/{localId}"
    const val SETTINGS = "settings"

    fun review(photoPath: String) = "review/${Uri.encode(photoPath)}"

    fun detail(localId: String) = "detail/$localId"
}

@Composable
fun AppNavigation(app: ReceiptsApp) {
    val startDestination =
        when (app.state.startScreen) {
            Screen.Setup -> Routes.MODELS
            Screen.Receipts -> Routes.RECEIPTS
            Screen.Failed -> return StartupFailedScreen(app.state.error)
        }

    val navController = rememberNavController()
    NavHost(navController, startDestination = startDestination) {
        composable(Routes.MODELS) {
            ModelsScreen(viewModel { app.models() }) {
                navController.replaceAllWith(Routes.RECEIPTS)
            }
        }
        composable(Routes.RECEIPTS) {
            ReceiptListScreen(
                viewModel = viewModel { app.receiptList() },
                onScan = { navController.navigate(Routes.SCAN) },
                onOpen = { localId -> navController.navigate(Routes.detail(localId)) },
                onSettings = { navController.navigate(Routes.SETTINGS) }
            )
        }
        composable(Routes.SCAN) {
            ScanScreen { photo ->
                navController.navigate(Routes.review(photo.absolutePath)) { popUpTo(Routes.RECEIPTS) }
            }
        }
        composable(Routes.REVIEW) { entry ->
            val photoPath = requireNotNull(entry.arguments?.getString("photo"))
            ReviewScreen(
                viewModel = viewModel { app.review(photoPath) },
                photoPath = photoPath,
                onSaved = { navController.popBackStack(Routes.RECEIPTS, inclusive = false) }
            )
        }
        composable(Routes.DETAIL) { entry ->
            val localId = requireNotNull(entry.arguments?.getString("localId"))
            ReceiptDetailScreen(viewModel { app.receiptDetail(localId) }) {
                navController.popBackStack()
            }
        }
        composable(Routes.SETTINGS) {
            SettingsScreen(viewModel { app.settings() })
        }
    }
}

/** Navigates to [route] and forgets the history, so Back doesn't return to setup. */
private fun NavHostController.replaceAllWith(route: String) = navigate(route) { popUpTo(graph.id) { inclusive = true } }
