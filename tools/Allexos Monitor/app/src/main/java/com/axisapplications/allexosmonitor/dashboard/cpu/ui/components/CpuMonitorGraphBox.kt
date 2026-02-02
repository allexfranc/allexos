package com.axisapplications.allexosmonitor.dashboard.cpu.ui.components

import androidx.compose.foundation.layout.Box
import androidx.compose.foundation.layout.fillMaxHeight
import androidx.compose.foundation.layout.fillMaxSize
import androidx.compose.foundation.layout.padding
import androidx.compose.runtime.Composable
import androidx.compose.ui.Modifier
import androidx.compose.ui.draw.drawBehind
import androidx.compose.ui.geometry.Offset
import androidx.compose.ui.unit.dp
import com.axisapplications.allexosmonitor.core.ui.BorderGray


@Composable
fun CpuMonitorGraphBox(modifier: Modifier, content: @Composable ()-> Unit) {
    Box(
        modifier = modifier
            .drawBehind {
                drawLine(
                    color = BorderGray,
                    start = Offset(0f, 0f),
                    end = Offset(0f, size.height),
                    strokeWidth = 1.dp.toPx()
                )

                drawLine(
                    color = BorderGray,
                    start = Offset(0f, size.height),
                    end = Offset(size.width, size.height),
                    strokeWidth = 1.dp.toPx()
                )

            }
    ) {
        content()
    }
}