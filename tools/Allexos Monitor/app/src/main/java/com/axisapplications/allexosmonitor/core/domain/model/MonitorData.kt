package com.axisapplications.allexosmonitor.core.domain.model

import kotlinx.serialization.Serializable

@Serializable
data class MonitorData (
    val heapStats: HeapStats,
    val fastHeapStats: HeapStats,
    val schedulerMetrics: SchedulerMetrics
)

@Serializable
data class HeapStats(
    val totalSize: Int = 0,
    val usedSize: Int = 0,
    val freeSize: Int = 0,
    val largestFreeBlock: Int = 0,
    val numFreeBlocks: Int = 0,
    val numUsedBlocks: Int = 0,
    val fragmentation: Int = 0
)

@Serializable
data class SchedulerMetrics(
    val sysTicks: Int,
    val contextSwitches: Int,
    val taskCount: Int,
    val tasks: List<TaskMetrics>
)

@Serializable
data class TaskMetrics(
    val id: Int,
    val name: String,
    val totalTicks: Int
)