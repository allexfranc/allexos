package com.axisapplications.allexosmonitor

import android.os.Bundle
import androidx.activity.ComponentActivity
import androidx.activity.compose.setContent
import androidx.activity.enableEdgeToEdge
import androidx.activity.viewModels
import androidx.compose.runtime.Composable
import androidx.compose.runtime.DisposableEffect
import androidx.compose.runtime.LaunchedEffect
import androidx.compose.runtime.getValue
import androidx.lifecycle.Lifecycle
import androidx.lifecycle.LifecycleEventObserver
import androidx.lifecycle.compose.LocalLifecycleOwner
import androidx.lifecycle.compose.collectAsStateWithLifecycle
import androidx.navigation.compose.NavHost
import androidx.navigation.compose.composable
import androidx.navigation.compose.rememberNavController
import com.axisapplications.allexosmonitor.core.navigation.RootAppRoute
import com.axisapplications.allexosmonitor.core.ui.AllexosMonitorTheme
import com.axisapplications.allexosmonitor.dashboard.DashboardScreen
import com.axisapplications.allexosmonitor.splash.SplashScreen

class MainActivity : ComponentActivity() {
    val mainViewModel: MainViewModel by viewModels()

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        enableEdgeToEdge()
        setContent {
            val currentRoute by mainViewModel.rootDestination.collectAsStateWithLifecycle()

            AllexosMonitorTheme {
                AllexosMonitor(currentRoute, mainViewModel)
            }
        }
    }

}

@Composable
fun AllexosMonitor(destination: RootAppRoute, mainViewModel: MainViewModel) {
    val navController = rememberNavController()

    val lifecycleOwner = LocalLifecycleOwner.current

    DisposableEffect(lifecycleOwner) {
        val observer = LifecycleEventObserver { _, event ->
            if (event == Lifecycle.Event.ON_RESUME) {
                mainViewModel.startConnection()
            }
        }

        lifecycleOwner.lifecycle.addObserver(observer)

        onDispose {
            lifecycleOwner.lifecycle.removeObserver(observer)
        }
    }

    LaunchedEffect(destination) {
        navController.navigate(destination) {
            popUpTo(0)
        }
    }

    NavHost(
        navController = navController,
        startDestination = RootAppRoute.Splash
    ) {
        composable<RootAppRoute.Splash> {
            SplashScreen()
        }

        composable<RootAppRoute.Dashboard> {
            DashboardScreen()
        }
    }

}