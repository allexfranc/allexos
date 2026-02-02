package com.axisapplications.allexosmonitor.dashboard.cpu.ui

import androidx.compose.foundation.background
import androidx.compose.foundation.layout.Column
import androidx.compose.foundation.layout.Row
import androidx.compose.foundation.layout.Spacer
import androidx.compose.foundation.layout.fillMaxSize
import androidx.compose.foundation.layout.fillMaxWidth
import androidx.compose.foundation.layout.height
import androidx.compose.foundation.layout.padding
import androidx.compose.runtime.Composable
import androidx.compose.runtime.getValue
import androidx.compose.ui.Modifier
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.unit.dp
import androidx.lifecycle.compose.collectAsStateWithLifecycle
import com.axisapplications.allexosmonitor.dashboard.DashboardViewModel
import com.axisapplications.allexosmonitor.dashboard.cpu.model.CpuUiState
import com.axisapplications.allexosmonitor.dashboard.cpu.ui.components.CpuMonitorGraph
import com.axisapplications.allexosmonitor.dashboard.cpu.ui.components.CpuMonitorGraphBox
import com.axisapplications.allexosmonitor.dashboard.cpu.ui.components.CpuMonitorGraphLabel
import com.axisapplications.allexosmonitor.dashboard.cpu.ui.components.CpuMonitorLegend
import com.axisapplications.allexosmonitor.dashboard.cpu.ui.components.CpuMonitorStressButton
import com.axisapplications.allexosmonitor.dashboard.cpu.ui.components.CpuMonitorSystemInfoHeader
import com.axisapplications.allexosmonitor.dashboard.cpu.ui.components.CpuMonitorTaskList
import com.axisapplications.allexosmonitor.dashboard.cpu.ui.components.CpuMonitorTaskListHeader

@Composable
fun CpuMonitorScreen(dashboardViewModel: DashboardViewModel) {

    val cpuUiState: CpuUiState by dashboardViewModel.cpuUiState.collectAsStateWithLifecycle()
    val bufferSize = dashboardViewModel.historyBufferSize
    Column(
        modifier = Modifier
            .fillMaxSize()
            .background(Color.Black)
            .padding(vertical = 16.dp)
    ) {

        CpuMonitorSystemInfoHeader(
            cpuUiState, Modifier
                .fillMaxWidth()
                .padding(horizontal = 16.dp)
        )

        Spacer(modifier = Modifier.height(24.dp))

        Row(
            modifier = Modifier.fillMaxWidth()
        ) {
            CpuMonitorGraphLabel(
                modifier = Modifier
                    .height(350.dp)
                    .padding(horizontal = 4.dp)
            )

            Column(
                modifier = Modifier.weight(1f)
            ) {
                CpuMonitorGraphBox(
                    modifier = Modifier
                        .fillMaxWidth()
                        .height(350.dp)
                        .padding(4.dp)
                ) {
                    CpuMonitorGraph(cpuUiState.history, bufferSize, Modifier.fillMaxSize())
                }

                Spacer(modifier = Modifier.height(4.dp))

                CpuMonitorLegend(
                    modifier = Modifier.fillMaxWidth()
                )
            }
        }

        Spacer(modifier = Modifier.height(24.dp))


        CpuMonitorStressButton {
            dashboardViewModel.stressTask()
        }

        Spacer(modifier = Modifier.height(24.dp))


        CpuMonitorTaskListHeader(
            Modifier
                .fillMaxWidth()
                .padding(horizontal = 8.dp, vertical = 4.dp)
        )

        Spacer(modifier = Modifier.height(4.dp))

        CpuMonitorTaskList(
            cpuMonitorState = cpuUiState, modifier = Modifier
                .fillMaxWidth()
                .weight(1f)
                .padding(horizontal = 4.dp)
        )

    }

}