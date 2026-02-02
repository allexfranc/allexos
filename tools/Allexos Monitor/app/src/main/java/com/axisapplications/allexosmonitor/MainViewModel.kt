package com.axisapplications.allexosmonitor

import androidx.lifecycle.ViewModel
import androidx.lifecycle.viewModelScope
import com.axisapplications.allexosmonitor.core.domain.repository.IMonitorRepository
import com.axisapplications.allexosmonitor.core.data.repository.MonitorRepository
import com.axisapplications.allexosmonitor.core.navigation.RootAppRoute
import kotlinx.coroutines.Dispatchers
import kotlinx.coroutines.delay
import kotlinx.coroutines.flow.MutableStateFlow
import kotlinx.coroutines.flow.SharingStarted
import kotlinx.coroutines.flow.StateFlow
import kotlinx.coroutines.flow.combine
import kotlinx.coroutines.flow.flow
import kotlinx.coroutines.flow.stateIn
import kotlinx.coroutines.launch

class MainViewModel(
    private val monitorRepository: IMonitorRepository = MonitorRepository
) : ViewModel() {

    private val isSplashTimeOver = MutableStateFlow(false)
    private val minSplashTime = 2000L


    init {
        viewModelScope.launch {
            delay(minSplashTime)
            isSplashTimeOver.value = true
        }
    }


    fun startConnection(){
        monitorRepository.startMonitoring()
    }


    val rootDestination: StateFlow<RootAppRoute> = combine(
        monitorRepository.isConnected,
        monitorRepository.monitorData,
        isSplashTimeOver
    ) { isConnected, data, timePassed ->
        val isReady = isConnected && data != null && timePassed
        if (isReady) RootAppRoute.Dashboard else RootAppRoute.Splash
    }.stateIn(
        scope = viewModelScope,
        started = SharingStarted.WhileSubscribed(5000),
        initialValue = RootAppRoute.Splash
    )

}

