package com.axisapplications.allexosmonitor.core.navigation

import kotlinx.serialization.Serializable

sealed interface RootAppRoute {
    @Serializable
    data object Splash: RootAppRoute

    @Serializable
    data object Dashboard: RootAppRoute
}