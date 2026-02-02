package com.axisapplications.allexosmonitor.core.data.dto

import kotlinx.serialization.SerialName
import kotlinx.serialization.Serializable

@Serializable
data class MonitorResponseDTO(
    @SerialName("memory") val heap: HeapStatsDTO,
    @SerialName("fast_memory") val fastHeap: HeapStatsDTO,
    @SerialName("scheduler") val scheduler: SchedulerInfoDTO,
    @SerialName("tasks") val tasks: List<TaskDTO>
)

@Serializable
data class HeapStatsDTO(
    @SerialName("total_bytes") val totalSize: Int = 0,
    @SerialName("used_bytes") val usedSize: Int = 0,
    @SerialName("free_bytes") val freeSize: Int = 0,
    @SerialName("largest_free_block") val largestFreeBlock: Int = 0,
    @SerialName("free_blocks_count") val numFreeBlocks: Int = 0,
    @SerialName("used_blocks_count") val numUsedBlocks: Int = 0,
    @SerialName("fragmentation_percent") val fragmentation: Int = 0
)

@Serializable
data class SchedulerInfoDTO(
    @SerialName("context_switches") val ctxSwitches: Int,
    @SerialName("total_ticks") val sysTicks: Int
)

@Serializable
data class TaskDTO(
    val id: Int,
    val name: String,
    @SerialName("ticks") val ticks: Int
)

