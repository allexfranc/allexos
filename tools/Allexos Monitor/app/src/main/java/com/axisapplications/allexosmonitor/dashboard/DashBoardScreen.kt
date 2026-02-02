package com.axisapplications.allexosmonitor.dashboard

import androidx.compose.foundation.border
import androidx.compose.foundation.layout.RowScope
import androidx.compose.foundation.layout.fillMaxHeight
import androidx.compose.foundation.layout.height
import androidx.compose.foundation.layout.padding
import androidx.compose.material3.NavigationBar
import androidx.compose.material3.NavigationBarItem
import androidx.compose.material3.NavigationBarItemDefaults
import androidx.compose.material3.Scaffold
import androidx.compose.material3.Text
import androidx.compose.material3.VerticalDivider
import androidx.compose.runtime.Composable
import androidx.compose.runtime.getValue
import androidx.compose.ui.Modifier
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.graphics.RectangleShape
import androidx.compose.ui.res.stringResource
import androidx.compose.ui.text.font.FontFamily
import androidx.compose.ui.text.font.FontWeight
import androidx.compose.ui.unit.dp
import androidx.compose.ui.unit.sp
import androidx.lifecycle.viewmodel.compose.viewModel
import androidx.navigation.NavDestination.Companion.hasRoute
import androidx.navigation.compose.NavHost
import androidx.navigation.compose.composable
import androidx.navigation.compose.currentBackStackEntryAsState
import androidx.navigation.compose.rememberNavController
import com.axisapplications.allexosmonitor.R
import com.axisapplications.allexosmonitor.core.navigation.extensions.navigateToTab
import com.axisapplications.allexosmonitor.core.ui.BorderGray
import com.axisapplications.allexosmonitor.core.ui.BackgroundGray
import com.axisapplications.allexosmonitor.core.ui.TerminalGreen
import com.axisapplications.allexosmonitor.core.ui.UnselectedGrey
import com.axisapplications.allexosmonitor.dashboard.cpu.ui.CpuMonitorScreen
import com.axisapplications.allexosmonitor.dashboard.memory.ui.MemoryMonitorScreen
import com.axisapplications.allexosmonitor.dashboard.navigation.DashboardRoute

@Composable
fun DashboardScreen(
    dashboardViewModel: DashboardViewModel = viewModel()
) {
    val dashboardNavController = rememberNavController()

    val navBackStackEntry by dashboardNavController.currentBackStackEntryAsState()
    val currentDestination = navBackStackEntry?.destination

    Scaffold(
        containerColor = Color.Black,
        bottomBar = {
            NavigationBar(
                containerColor = BackgroundGray,
                modifier = Modifier
                    .height(80.dp)
                    .border(
                        width = 1.dp,
                        color = BorderGray,
                        shape = RectangleShape
                    )
            ) {
                MonitorNavBarItem(
                    label = stringResource(R.string.cpu),
                    isSelected = currentDestination?.hasRoute<DashboardRoute.CpuMonitor>() == true,
                    onClick = {
                        dashboardNavController.navigateToTab(DashboardRoute.CpuMonitor)
                    }
                )

                VerticalDivider(
                    modifier = Modifier
                        .fillMaxHeight()
                        .padding(vertical = 12.dp),
                    thickness = 1.dp,
                    color = BorderGray
                )


                MonitorNavBarItem(
                    label = stringResource(R.string.memory),
                    isSelected = currentDestination?.hasRoute<DashboardRoute.MemoryMonitor>() == true,
                    onClick = {
                        dashboardNavController.navigateToTab(DashboardRoute.MemoryMonitor)
                    }
                )
            }
        }
    ) { innerPadding ->
        NavHost(
            navController = dashboardNavController,
            startDestination = DashboardRoute.CpuMonitor,
            modifier = Modifier.padding(innerPadding)
        ) {
            composable<DashboardRoute.CpuMonitor> {
                CpuMonitorScreen(dashboardViewModel)
            }

            composable<DashboardRoute.MemoryMonitor> {
                MemoryMonitorScreen(dashboardViewModel)
            }
        }
    }
}

@Composable
fun RowScope.MonitorNavBarItem(
    label: String,
    isSelected: Boolean,
    onClick: () -> Unit
) =
    NavigationBarItem(
        selected = isSelected,
        onClick = onClick,
        icon = { },
        label = {
            Text(
                label,
                fontSize = 14.sp,
                fontFamily = FontFamily.Monospace,
                fontWeight = FontWeight.Bold
            )
        },
        colors = NavigationBarItemDefaults.colors(
            selectedIconColor = TerminalGreen,
            selectedTextColor = TerminalGreen,
            indicatorColor = TerminalGreen,
            unselectedIconColor = UnselectedGrey,
            unselectedTextColor = UnselectedGrey
        )
    )
