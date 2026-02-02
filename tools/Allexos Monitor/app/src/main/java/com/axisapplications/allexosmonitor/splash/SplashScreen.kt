package com.axisapplications.allexosmonitor.splash

import androidx.compose.foundation.background
import androidx.compose.foundation.layout.Arrangement
import androidx.compose.foundation.layout.Column
import androidx.compose.foundation.layout.Row
import androidx.compose.foundation.layout.Spacer
import androidx.compose.foundation.layout.fillMaxSize
import androidx.compose.foundation.layout.height
import androidx.compose.material3.Text
import androidx.compose.runtime.Composable
import androidx.compose.runtime.LaunchedEffect
import androidx.compose.runtime.getValue
import androidx.compose.runtime.mutableIntStateOf
import androidx.compose.runtime.remember
import androidx.compose.runtime.setValue
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.text.font.FontFamily
import androidx.compose.ui.unit.dp
import androidx.compose.ui.unit.sp
import com.axisapplications.allexosmonitor.core.ui.AllexosLogo
import com.axisapplications.allexosmonitor.core.ui.TerminalGreen
import kotlinx.coroutines.delay

@Composable
fun SplashScreen() {
    Column(
        modifier = Modifier
            .fillMaxSize()
            .background(Color.Black),
        horizontalAlignment = Alignment.CenterHorizontally,
        verticalArrangement = Arrangement.Center
    ) {
        AllexosLogo()
        Spacer(modifier = Modifier.height(32.dp))
        AsciiWaveLoader()
    }
}

@Composable
fun AsciiWaveLoader() {
    var baseIndex by remember { mutableIntStateOf(0) }

    val chars = remember { listOf('|', '/', '-', '\\') }

    LaunchedEffect(Unit) {
        while (true) {
            delay(200)
            baseIndex = (baseIndex + 1) % chars.size
        }
    }

    Row(
        horizontalArrangement = Arrangement.spacedBy(8.dp)
    ) {
        for (i in 0 ..< 5) {
            val charIndex = (baseIndex + i) % chars.size
            Text(
                text = chars[charIndex].toString(),
                color = TerminalGreen,
                fontSize = 18.sp,
                fontFamily = FontFamily.Monospace
            )
        }
    }
}