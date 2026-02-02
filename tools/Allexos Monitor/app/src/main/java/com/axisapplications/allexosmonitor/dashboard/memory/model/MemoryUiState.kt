package com.axisapplications.allexosmonitor.dashboard.memory.model

import com.axisapplications.allexosmonitor.core.domain.model.HeapStats

data class MemoryUiState(
    val mainMemory: HeapStats = HeapStats(),
    val fastMemory: HeapStats = HeapStats()
)