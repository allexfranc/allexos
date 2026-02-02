package com.axisapplications.allexosmonitor.core.ui

import androidx.compose.animation.core.RepeatMode
import androidx.compose.animation.core.animateFloat
import androidx.compose.animation.core.infiniteRepeatable
import androidx.compose.animation.core.keyframes
import androidx.compose.animation.core.rememberInfiniteTransition
import androidx.compose.material3.Text
import androidx.compose.runtime.Composable
import androidx.compose.runtime.getValue
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.res.stringResource
import androidx.compose.ui.text.SpanStyle
import androidx.compose.ui.text.buildAnnotatedString
import androidx.compose.ui.text.font.FontFamily
import androidx.compose.ui.text.withStyle
import androidx.compose.ui.unit.sp
import com.axisapplications.allexosmonitor.R

@Composable
fun AllexosLogo(){

    val infiniteTransition = rememberInfiniteTransition(label = "cursor_blink")

    val alpha by infiniteTransition.animateFloat(
        initialValue = 1f,
        targetValue = 0f,
        animationSpec = infiniteRepeatable(
            animation = keyframes {
                durationMillis = 1000
               1f at 500
            },
            repeatMode = RepeatMode.Restart
        ),
        label = "cursor_alpha"
    )

    val blinkingText = buildAnnotatedString {
        val text = stringResource(R.string.allexos)
        val content = text.dropLast(1)
        append(content)

        val lastChar = text.takeLast(1)
        val cursorColor = Color.White.copy(alpha = alpha)

        withStyle(style = SpanStyle(color = cursorColor)) {
            append(lastChar)
        }
    }


    Text(
        text = blinkingText,
        color = Color.White,
        fontSize = 36.sp,
        fontFamily = FontFamily.Monospace,
        letterSpacing = 8.sp
    )
}