package com.axisapplications.allexosmonitor.dashboard.memory.ui

import androidx.compose.foundation.layout.Column
import androidx.compose.foundation.layout.Spacer
import androidx.compose.foundation.layout.fillMaxSize
import androidx.compose.foundation.layout.fillMaxWidth
import androidx.compose.foundation.layout.padding
import androidx.compose.foundation.rememberScrollState
import androidx.compose.foundation.verticalScroll
import androidx.compose.material3.HorizontalDivider
import androidx.compose.material3.Text
import androidx.compose.runtime.Composable
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.res.stringResource
import androidx.compose.ui.text.font.FontFamily
import androidx.compose.ui.tooling.preview.Preview
import androidx.compose.ui.unit.dp
import androidx.compose.ui.unit.sp
import androidx.lifecycle.compose.collectAsStateWithLifecycle
import com.axisapplications.allexosmonitor.R
import com.axisapplications.allexosmonitor.core.ui.AllexosLogo
import com.axisapplications.allexosmonitor.core.ui.BorderGray
import com.axisapplications.allexosmonitor.dashboard.DashboardViewModel
import com.axisapplications.allexosmonitor.dashboard.memory.ui.components.MemoryInfoBlock

@Preview
@Composable
fun MemoryMonitorScreen(dashboardViewModel: DashboardViewModel = DashboardViewModel()) {
    val memoryUiState = dashboardViewModel.memoryUiState.collectAsStateWithLifecycle()
    val scrollState = rememberScrollState()

    Column(
        modifier = Modifier
            .fillMaxSize().verticalScroll(scrollState).padding(8.dp),
        horizontalAlignment = Alignment.CenterHorizontally
    ) {

        AllexosLogo()

        Spacer(Modifier.padding(16.dp))

        MemoryInfoBlock(
            modifier = Modifier.fillMaxWidth(),
            title = stringResource(R.string.fast_memory),
            memStats = memoryUiState.value.fastMemory
        )

        Spacer(Modifier.padding(16.dp))
        HorizontalDivider(thickness = 2.dp, color = BorderGray)
        Spacer(Modifier.padding(16.dp))

        MemoryInfoBlock(
            modifier = Modifier.fillMaxWidth(),
            title = stringResource(R.string.main_memory),
            memStats = memoryUiState.value.mainMemory
        )
    }

}