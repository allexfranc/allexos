package com.axisapplications.allexosmonitor.dashboard.cpu.ui.components

import androidx.compose.foundation.layout.Arrangement
import androidx.compose.foundation.layout.Row
import androidx.compose.foundation.layout.fillMaxWidth
import androidx.compose.foundation.layout.padding
import androidx.compose.foundation.lazy.LazyColumn
import androidx.compose.foundation.lazy.items
import androidx.compose.material3.HorizontalDivider
import androidx.compose.material3.Text
import androidx.compose.runtime.Composable
import androidx.compose.ui.Modifier
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.res.stringResource
import androidx.compose.ui.text.font.FontFamily
import androidx.compose.ui.text.font.FontWeight
import androidx.compose.ui.unit.dp
import androidx.compose.ui.unit.sp
import com.axisapplications.allexosmonitor.R
import com.axisapplications.allexosmonitor.core.ui.TerminalGreen
import com.axisapplications.allexosmonitor.dashboard.cpu.model.CpuUiState

@Composable
fun CpuMonitorTaskListHeader(modifier: Modifier) {
    Row(
        modifier = modifier,
        horizontalArrangement = Arrangement.SpaceBetween
    ) {
        Text(
            text = stringResource(R.string.id_name),
            color = Color.White,
            fontWeight = FontWeight.Bold,
            fontFamily = FontFamily.Monospace,
            fontSize = 16.sp
        )
        Text(
            text = stringResource(R.string.usage_percent),
            color = Color.White,
            fontWeight = FontWeight.Bold,
            fontFamily = FontFamily.Monospace,
            fontSize = 16.sp
        )
    }
}

@Composable
fun CpuMonitorTaskList(cpuMonitorState: CpuUiState, modifier: Modifier){
    LazyColumn(
        modifier = modifier
    ) {
        items(cpuMonitorState.tasks) { task ->
            Row(
                modifier = Modifier
                    .fillMaxWidth()
                    .padding(vertical = 4.dp),
                horizontalArrangement = Arrangement.SpaceBetween
            ) {
                Text(
                    text = "[${task.id}] ${task.name}",
                    color = Color.White,
                    fontFamily = FontFamily.Monospace,
                    fontSize = 12.sp
                )
                Text(
                    text = task.usagePercentage.formatted,
                    color = TerminalGreen,
                    fontFamily = FontFamily.Monospace,
                    fontSize = 12.sp
                )
            }
            HorizontalDivider(
                thickness = 0.5.dp,
                color = Color.DarkGray
            )
        }
    }
}