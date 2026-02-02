package com.axisapplications.allexosmonitor.dashboard.memory.ui.components

import androidx.compose.foundation.background
import androidx.compose.foundation.layout.Arrangement
import androidx.compose.foundation.layout.Box
import androidx.compose.foundation.layout.Column
import androidx.compose.foundation.layout.fillMaxWidth
import androidx.compose.foundation.layout.height
import androidx.compose.foundation.layout.width
import androidx.compose.foundation.shape.RoundedCornerShape
import androidx.compose.runtime.Composable
import androidx.compose.ui.Modifier
import androidx.compose.ui.tooling.preview.Preview
import androidx.compose.ui.unit.dp
import com.axisapplications.allexosmonitor.core.ui.FreeMemoryGreen
import com.axisapplications.allexosmonitor.core.ui.TerminalGreen

@Composable
@Preview
fun MemoryMeter(
    modifier: Modifier = Modifier,
    percentage: Float = 0.5f,
    totalSegments: Int = 20
) {

    val activeBlocksCount = (totalSegments * percentage).toInt()
    val startActiveBlocksIndex = totalSegments - activeBlocksCount

    Column(
        modifier = modifier,
        verticalArrangement = Arrangement.spacedBy(2.dp)
    ) {
        repeat(totalSegments) { index ->

            val isLit = index >= startActiveBlocksIndex
            val color = if (isLit) TerminalGreen else FreeMemoryGreen

            Box(
                modifier = Modifier
                    .weight(1f)
                    .fillMaxWidth()
                    .background(
                        color = color,
                        shape = RoundedCornerShape(2.dp)
                    )
            )
        }
    }
}
