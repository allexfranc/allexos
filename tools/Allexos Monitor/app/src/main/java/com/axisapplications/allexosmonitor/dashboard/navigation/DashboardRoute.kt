package com.axisapplications.allexosmonitor.dashboard.navigation

import kotlinx.serialization.Serializable

sealed interface DashboardRoute{
    @Serializable
    data object CpuMonitor: DashboardRoute

    @Serializable
    data object MemoryMonitor: DashboardRoute
}