package com.axisapplications.allexosmonitor.dashboard.cpu.model

import androidx.compose.ui.graphics.Color
import com.axisapplications.allexosmonitor.core.ui.IdleCyan
import com.axisapplications.allexosmonitor.core.ui.StressRed
import com.axisapplications.allexosmonitor.core.ui.TerminalAmber

enum class TaskType(val allexosName: String, val color: Color) {
    GENERATOR("Generator", TerminalAmber),
    IDLE("Idle", IdleCyan),
    STRESS("Stress Test", StressRed)
}