package com.axisapplications.allexosmonitor.core.data.mapper

import com.axisapplications.allexosmonitor.core.domain.model.HeapStats
import com.axisapplications.allexosmonitor.core.domain.model.MonitorData
import com.axisapplications.allexosmonitor.core.domain.model.SchedulerMetrics
import com.axisapplications.allexosmonitor.core.domain.model.TaskMetrics
import com.axisapplications.allexosmonitor.core.data.dto.HeapStatsDTO
import com.axisapplications.allexosmonitor.core.data.dto.MonitorResponseDTO

fun MonitorResponseDTO.toDomain(): MonitorData {

    return MonitorData(
        heapStats = this.heap.toDomain(),
        fastHeapStats = this.fastHeap.toDomain(),
        schedulerMetrics = SchedulerMetrics(
            sysTicks = this.scheduler.sysTicks,
            contextSwitches = this.scheduler.ctxSwitches,
            taskCount = this.tasks.size,
            tasks = this.tasks.map { taskDto ->
                TaskMetrics(
                    id = taskDto.id,
                    name = taskDto.name,
                    totalTicks = taskDto.ticks,
                )
            },
        )
    )
}

fun HeapStatsDTO.toDomain() = HeapStats(
    totalSize = this.totalSize,
    usedSize = this.usedSize,
    freeSize = this.freeSize,
    largestFreeBlock = this.largestFreeBlock,
    numFreeBlocks = this.numFreeBlocks,
    numUsedBlocks =this.numUsedBlocks,
    fragmentation =this.fragmentation
)