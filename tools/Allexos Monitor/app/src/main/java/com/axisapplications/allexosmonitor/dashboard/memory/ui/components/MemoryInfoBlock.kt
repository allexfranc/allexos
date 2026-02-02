package com.axisapplications.allexosmonitor.dashboard.memory.ui.components

import androidx.compose.foundation.Canvas
import androidx.compose.foundation.border
import androidx.compose.foundation.layout.Arrangement
import androidx.compose.foundation.layout.Column
import androidx.compose.foundation.layout.IntrinsicSize
import androidx.compose.foundation.layout.Row
import androidx.compose.foundation.layout.Spacer
import androidx.compose.foundation.layout.fillMaxHeight
import androidx.compose.foundation.layout.fillMaxWidth
import androidx.compose.foundation.layout.height
import androidx.compose.foundation.layout.padding
import androidx.compose.foundation.layout.width
import androidx.compose.foundation.shape.CutCornerShape
import androidx.compose.material3.Text
import androidx.compose.runtime.Composable
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.geometry.Offset
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.res.stringResource
import androidx.compose.ui.text.font.FontFamily
import androidx.compose.ui.text.font.FontWeight
import androidx.compose.ui.tooling.preview.Preview
import androidx.compose.ui.unit.dp
import androidx.compose.ui.unit.sp
import com.axisapplications.allexosmonitor.R
import com.axisapplications.allexosmonitor.core.domain.model.HeapStats
import com.axisapplications.allexosmonitor.core.ui.TerminalAmber
import com.axisapplications.allexosmonitor.core.ui.TerminalGreen

@Preview
@Composable
fun MemoryInfoBlock(
    modifier: Modifier = Modifier,
    title: String = "Fast Memory",
    memStats: HeapStats = HeapStats(),
) {

    val usagePercentage = if (memStats.totalSize > 0)
        memStats.usedSize.toFloat() / memStats.totalSize.toFloat()
    else 0f

    Column(
        modifier = modifier
            .fillMaxWidth()
            .border(
                width = 1.dp,
                shape = CutCornerShape(6.dp),
                color = TerminalGreen
            )
            .padding(horizontal = 8.dp, vertical = 12.dp),
        horizontalAlignment = Alignment.CenterHorizontally
    ) {
        Text(
            text = title,
            color = Color.White,
            fontWeight = FontWeight.ExtraBold,
            fontFamily = FontFamily.Monospace,
            fontSize = 18.sp,
            letterSpacing = 2.sp
        )

        Spacer(Modifier.height(16.dp))

        Row(
            modifier = Modifier
                .fillMaxWidth()
                .height(IntrinsicSize.Min),
            horizontalArrangement = Arrangement.spacedBy(24.dp)
        ) {

            Column(
                modifier = Modifier.weight(1f),
                verticalArrangement = Arrangement.spacedBy(8.dp)
            ) {
                MemoryLabelValueTextPair(
                    stringResource(R.string.total_size),
                    formatBytes(memStats.totalSize)
                )

                MemoryLabelValueTextPair(
                    stringResource(R.string.used_size),
                    formatBytes(memStats.usedSize)
                )

                MemoryLabelValueTextPair(
                    stringResource(R.string.free_size),
                    formatBytes(memStats.freeSize)
                )

                MemoryLabelValueTextPair(
                    stringResource(R.string.largest_free_block),
                    formatBytes(memStats.largestFreeBlock)
                )

                MemoryLabelValueTextPair(
                    stringResource(R.string.num_used_blocks),
                    "${memStats.numUsedBlocks}"
                )

                MemoryLabelValueTextPair(
                    stringResource(R.string.fragmentation),
                    "${memStats.fragmentation}%"
                )

            }


            Column(
                modifier = Modifier.padding(end = 8.dp).fillMaxHeight().width(80.dp),
                horizontalAlignment = Alignment.CenterHorizontally,
            ) {

                MemoryMeter(modifier = Modifier.fillMaxWidth().weight(1f), percentage = usagePercentage)

                Spacer(Modifier.padding(2.dp))

                Text(
                    text = "${(usagePercentage * 100).toInt()}%",
                    color = TerminalGreen,
                    fontWeight = FontWeight.Bold,
                    fontFamily = FontFamily.Monospace,
                    fontSize = 12.sp,
                )
            }
        }


    }
}

@Preview
@Composable
private fun MemoryLabelValueTextPair(label: String = "Label", value: String = "10") {
    Row(
        modifier = Modifier.fillMaxWidth(),
        verticalAlignment = Alignment.Bottom
    ) {
        Text(
            text = label,
            color = Color.White,
            fontWeight = FontWeight.Bold,
            fontFamily = FontFamily.Monospace,
            fontSize = 12.sp,
            modifier = Modifier.padding(end = 4.dp)
        )

        Canvas(
            modifier = Modifier.weight(1f).height(4.dp).padding(horizontal = 4.dp)
        ){
            val dotColor = TerminalAmber
            val dotRadius = 1.dp.toPx()
            val spacing =  8.dp.toPx()
            val y = size.height - 9.dp.toPx()

            var currentX = 0f

            while(currentX < size.width){
                drawCircle(
                    color = dotColor,
                    radius = dotRadius,
                    center = Offset(currentX, y)
                )
                currentX += spacing + dotRadius
            }
        }

        Text(
            text = value,
            color = TerminalAmber,
            fontWeight = FontWeight.Bold,
            fontFamily = FontFamily.Monospace,
            fontSize = 12.sp,
            modifier = Modifier.padding(end = 4.dp)
        )
    }
}

private fun formatBytes(bytes: Int): String {
    return when {
        bytes >= 1024 -> "${bytes / 1024} KB"
        else -> "$bytes B"
    }
}


