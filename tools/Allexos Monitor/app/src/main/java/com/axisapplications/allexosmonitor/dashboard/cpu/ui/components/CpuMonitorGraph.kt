package com.axisapplications.allexosmonitor.dashboard.cpu.ui.components

import androidx.compose.foundation.Canvas
import androidx.compose.runtime.Composable
import androidx.compose.ui.Modifier
import androidx.compose.ui.geometry.Offset
import androidx.compose.ui.graphics.Path
import androidx.compose.ui.graphics.PathEffect
import androidx.compose.ui.graphics.drawscope.Stroke
import androidx.compose.ui.unit.dp
import com.axisapplications.allexosmonitor.core.ui.TerminalGreen
import com.axisapplications.allexosmonitor.dashboard.cpu.model.TaskType

@Composable
fun CpuMonitorGraph(history: Map<TaskType, List<Float>>, maxDataPoints: Int, modifier: Modifier = Modifier) {
    Canvas(modifier = modifier) {
        val width = size.width
        val height = size.height

        val gridOffset = 50f
        val gridColor = TerminalGreen.copy(alpha = 0.2f)
        val dashEffect = PathEffect.dashPathEffect(floatArrayOf(10f, 10f), 0f)

        listOf(0.25f, 0.5f, 0.75f).forEach { percent ->
            val y = height * percent
            val x = width * percent
            drawLine(
                color = gridColor,
                start = Offset(0f + gridOffset, y),
                end = Offset(width - gridOffset, y),
                strokeWidth = 1.dp.toPx(),
                pathEffect = dashEffect
            )

            drawLine(
                color = gridColor,
                start = Offset(x, 0f + gridOffset),
                end = Offset(x, height - gridOffset),
                strokeWidth = 1.dp.toPx(),
                pathEffect = dashEffect
            )
        }

        history.forEach { (taskType, dataPoints) ->

            if (dataPoints.isEmpty()) return@forEach

            val path = Path()

            val stepX = width / (maxDataPoints - 1)

            var lastX = 0f

            var lastY = 0f

            dataPoints.forEachIndexed { index, point ->

                val x = (index * stepX) * 0.85f

                val y = height - (height * point.coerceIn(0.0f, 1.0f))

                if (index == 0) {
                    path.moveTo(x, y)
                } else {
                    path.lineTo(x, y)
                }

                lastX = x
                lastY = y
            }

            drawCircle(
                color = taskType.color,
                radius = 4.dp.toPx(),
                center = Offset(lastX, lastY)
            )

            drawPath(
                path = path,
                color = taskType.color,
                style = Stroke(width = 1.dp.toPx())
            )

        }

    }
}