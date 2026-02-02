package com.axisapplications.allexosmonitor.core.data

import com.axisapplications.allexosmonitor.core.domain.model.HeapStats
import com.axisapplications.allexosmonitor.core.domain.repository.IMonitorRepository
import com.axisapplications.allexosmonitor.core.domain.model.MonitorData
import com.axisapplications.allexosmonitor.core.domain.model.SchedulerMetrics
import com.axisapplications.allexosmonitor.core.domain.model.TaskMetrics
import kotlinx.coroutines.DelicateCoroutinesApi
import kotlinx.coroutines.GlobalScope
import kotlinx.coroutines.delay
import kotlinx.coroutines.flow.MutableStateFlow
import kotlinx.coroutines.flow.asStateFlow
import kotlinx.coroutines.launch
import kotlin.random.Random

object MonitorRepositoryMock : IMonitorRepository {

    private val _isConnected = MutableStateFlow(false)
    override val isConnected = _isConnected.asStateFlow()

    private val _monitorData = MutableStateFlow<MonitorData?>(null)

    override val monitorData = _monitorData.asStateFlow()

    private var isSimulating = false
    private var counterSim = 10

    @OptIn(DelicateCoroutinesApi::class)
    override fun startMonitoring() {
        GlobalScope.launch {
            _isConnected.value = true
            isSimulating = true

            while (isSimulating) {

                _monitorData.emit(getMockData())

                counterSim++
                delay(1000)
            }
        }

    }

    override fun stopMonitoring() {
        isSimulating = false
        _isConnected.value = false
    }

    override fun sendRawCommand(cmd: String) {

    }

    private fun getMockData(): MonitorData {

        val heapStats = HeapStats(
            totalSize = 1,
            usedSize = 1,
            freeSize = 1,
            largestFreeBlock = 1,
            numFreeBlocks = 1,
            numUsedBlocks = 1,
            fragmentation = 1
        )

        val fastHeapStats = HeapStats(
            totalSize = 1,
            usedSize = 1,
            freeSize = 1,
            largestFreeBlock = 1,
            numFreeBlocks = 1,
            numUsedBlocks = 1,
            fragmentation = 1
        )

        val task1 = TaskMetrics(
            id = 0,
            name = "Idle",
            totalTicks = counterSim * Random.nextInt(1, 19)
        )

        val task2 = TaskMetrics(
            id = 1,
            name = "Generator",
            totalTicks = counterSim * Random.nextInt(20, 49)
        )

        val task3 = TaskMetrics(
            id = 2,
            name = "Stress Test",
            totalTicks = counterSim * Random.nextInt(50, 100)
        )

        val task4 = TaskMetrics(
            id = 3,
            name = "Test",
            totalTicks = counterSim * Random.nextInt(50, 100)
        )
        val task5 = TaskMetrics(
            id = 4,
            name = "Test",
            totalTicks = counterSim * Random.nextInt(50, 100)
        )
        val task6 = TaskMetrics(
            id = 5,
            name = "Test",
            totalTicks = counterSim * Random.nextInt(50, 100)
        )
        val task7 = TaskMetrics(
            id = 6,
            name = "Test",
            totalTicks = counterSim * Random.nextInt(50, 100)
        )


        val schedulerMetrics = SchedulerMetrics(
            sysTicks = task1.totalTicks + task2.totalTicks + task3.totalTicks,
            contextSwitches = (task1.totalTicks + task2.totalTicks + task3.totalTicks) * 5,
            taskCount = 3,
            tasks = listOf(task1, task2, task3, task4, task5, task6, task7)
        )

        return MonitorData(
            heapStats = heapStats,
            fastHeapStats = fastHeapStats,
            schedulerMetrics = schedulerMetrics
        )
    }

}