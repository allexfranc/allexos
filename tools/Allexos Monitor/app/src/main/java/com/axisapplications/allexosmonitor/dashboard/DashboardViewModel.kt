package com.axisapplications.allexosmonitor.dashboard

import androidx.lifecycle.ViewModel
import androidx.lifecycle.viewModelScope
import com.axisapplications.allexosmonitor.core.domain.repository.IMonitorRepository
import com.axisapplications.allexosmonitor.core.data.repository.MonitorRepository
import com.axisapplications.allexosmonitor.core.domain.model.MonitorData
import com.axisapplications.allexosmonitor.core.domain.model.SchedulerMetrics
import com.axisapplications.allexosmonitor.core.domain.model.TaskMetrics
import com.axisapplications.allexosmonitor.dashboard.cpu.model.CpuUiState
import com.axisapplications.allexosmonitor.dashboard.cpu.model.TaskType
import com.axisapplications.allexosmonitor.dashboard.cpu.model.TaskUiModel
import com.axisapplications.allexosmonitor.dashboard.memory.model.MemoryUiState
import kotlinx.coroutines.Dispatchers
import kotlinx.coroutines.FlowPreview
import kotlinx.coroutines.flow.MutableStateFlow
import kotlinx.coroutines.flow.asStateFlow
import kotlinx.coroutines.flow.filterNotNull
import kotlinx.coroutines.flow.sample
import kotlinx.coroutines.flow.update
import kotlinx.coroutines.launch

class DashboardViewModel(private val monitorRepository: IMonitorRepository = MonitorRepository) :
    ViewModel() {

    init {
        collectMonitorData()
    }

    private val _cpuUiState = MutableStateFlow(CpuUiState())
    val cpuUiState = _cpuUiState.asStateFlow()

    private val _memoryUiState = MutableStateFlow(MemoryUiState())
    val memoryUiState = _memoryUiState.asStateFlow()

    private val taskTicksMap = mutableMapOf<Int, Int>()
    private val taskPercentageMap = mutableMapOf<Int, Float>()
    private var previousSystemTicks = 0

    val usageHistoryMap = mutableMapOf<TaskType, ArrayDeque<Float>>()

    val historyBufferSize = 20

    private var stressTaskToggle = false

    @OptIn(FlowPreview::class)
    private fun collectMonitorData() {
        viewModelScope.launch(Dispatchers.IO) {
            monitorRepository.monitorData
                .filterNotNull()
                .sample(1000)
                .collect { monitorData ->
                    extractSchedulerMetrics(monitorData.schedulerMetrics)
                    extractMemoryMetrics(monitorData)
                }
        }
    }

    private fun extractSchedulerMetrics(schedulerMetrics: SchedulerMetrics) {
        with(schedulerMetrics) {
            val currentSystemTicks = sysTicks
            val deltaSystemTicks = currentSystemTicks - previousSystemTicks

            tasks.forEach { taskMetrics ->
                calculatePercentages(deltaSystemTicks, taskMetrics)
                taskTicksMap[taskMetrics.id] = taskMetrics.totalTicks
            }

            updateUsageHistory(tasks)

            _cpuUiState.update { currentState ->
                currentState.copy(
                    sysTicks = currentSystemTicks,
                    contextSwitches = contextSwitches,
                    taskCount = taskCount,
                    tasks = tasks.map {
                        TaskUiModel.from(it, taskPercentageMap[it.id] ?: 0.0F)
                    }.sortedByDescending { it.usagePercentage.value },
                    history = usageHistoryMap.mapValues { entry -> entry.value.toList() }
                )
            }

            previousSystemTicks = currentSystemTicks
        }

    }

    private fun calculatePercentages(deltaSystemTicks: Int, taskMetrics: TaskMetrics) {
        val prevTaskTicks = taskTicksMap.getOrPut(taskMetrics.id) { 0 }
        val currentTaskTicks = taskMetrics.totalTicks
        val deltaTaskTicks = (currentTaskTicks - prevTaskTicks).coerceAtLeast(1)
        taskPercentageMap[taskMetrics.id] =
            (deltaTaskTicks.toFloat() / deltaSystemTicks.toFloat())
    }

    private fun updateUsageHistory(taskMetricsList: List<TaskMetrics>) {
        TaskType.entries.forEach { type ->
            val id = taskMetricsList.find { it.name == type.allexosName }?.id
            val usagePercentage = taskPercentageMap[id] ?: 0F

            val queue = usageHistoryMap.getOrPut(type) { ArrayDeque(historyBufferSize) }
            if (queue.size >= historyBufferSize) {
                queue.removeFirst()
            }
            queue.addLast(usagePercentage)

        }
    }

    fun stressTask() {
        stressTaskToggle = !stressTaskToggle
        val cmd = if (stressTaskToggle) "1" else "0"
        monitorRepository.sendRawCommand(cmd)
    }

    private fun extractMemoryMetrics(monitorData: MonitorData) {
        _memoryUiState.update { currentState ->
            currentState.copy(
                mainMemory = monitorData.heapStats,
                fastMemory = monitorData.fastHeapStats
            )

        }

    }

}


