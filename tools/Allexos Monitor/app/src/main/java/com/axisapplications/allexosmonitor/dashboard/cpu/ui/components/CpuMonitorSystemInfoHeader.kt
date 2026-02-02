package com.axisapplications.allexosmonitor.dashboard.cpu.ui.components

import androidx.compose.foundation.layout.Arrangement
import androidx.compose.foundation.layout.Column
import androidx.compose.foundation.layout.Row
import androidx.compose.material3.Text
import androidx.compose.runtime.Composable
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.text.font.FontFamily
import com.axisapplications.allexosmonitor.core.ui.BorderGray
import com.axisapplications.allexosmonitor.core.ui.TerminalGreen
import com.axisapplications.allexosmonitor.dashboard.cpu.model.CpuUiState

@Composable
fun CpuMonitorSystemInfoHeader(cpuUiState: CpuUiState, modifier: Modifier) {
    Row(
        modifier = modifier,
        horizontalArrangement = Arrangement.SpaceBetween,
        verticalAlignment = Alignment.CenterVertically
    ) {

        Column(
            modifier = Modifier.weight(1f),
            horizontalAlignment = Alignment.CenterHorizontally
        ) {
            Text(
                text = "System Ticks",
                color = Color.White,
                fontFamily = FontFamily.Monospace
            )
            Text(
                text = "${cpuUiState.sysTicks}",
                color = TerminalGreen,
                fontFamily = FontFamily.Monospace
            )
        }

        Text("|", color = BorderGray)

        Column(
            modifier = Modifier.weight(1f),
            horizontalAlignment = Alignment.CenterHorizontally
        ) {
            Text(
                text = "Context Switches",
                color = Color.White,
                fontFamily = FontFamily.Monospace
            )
            Text(
                text = "${cpuUiState.contextSwitches}",
                color = TerminalGreen,
                fontFamily = FontFamily.Monospace
            )
        }
    }
}