package com.axisapplications.allexosmonitor.dashboard.cpu.model

import com.axisapplications.allexosmonitor.core.domain.model.TaskMetrics
import kotlin.math.floor

data class CpuUiState(
    val sysTicks: Int = 0,
    val contextSwitches: Int = 0,
    val taskCount: Int = 0,
    val tasks: List<TaskUiModel> = emptyList(),
    val history: Map<TaskType, List<Float>> = emptyMap()
)

data class TaskUiModel(
    val id: Int,
    val name: String,
    val usagePercentage: CpuUsagePercentage
) {
    companion object {
        fun from(metrics: TaskMetrics, percentage: Float): TaskUiModel {
            return TaskUiModel(
                id = metrics.id,
                name = metrics.name,
                usagePercentage = CpuUsagePercentage(percentage)
            )
        }
    }
}

@JvmInline
value class CpuUsagePercentage(val value: Float) {
    val formatted: String
        get() {
            val percentage = value * 100
            val truncated = floor(percentage * 100) / 100

            return if (percentage < 0.1f) {
                "0.00%"
            } else {
                String.format(java.util.Locale.US, "%.2f%%", truncated)
            }
        }
}