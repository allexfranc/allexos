package com.axisapplications.allexosmonitor.core.domain.repository

import com.axisapplications.allexosmonitor.core.domain.model.MonitorData
import kotlinx.coroutines.flow.StateFlow

interface IMonitorRepository{
    val isConnected: StateFlow<Boolean>
    val monitorData : StateFlow<MonitorData?>
    fun startMonitoring()
    fun stopMonitoring()
    fun sendRawCommand(cmd: String)
}