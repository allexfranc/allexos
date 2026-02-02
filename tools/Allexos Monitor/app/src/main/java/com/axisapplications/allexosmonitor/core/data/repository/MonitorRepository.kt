package com.axisapplications.allexosmonitor.core.data.repository

import android.util.Log
import com.axisapplications.allexosmonitor.BuildConfig
import com.axisapplications.allexosmonitor.core.domain.model.MonitorData
import com.axisapplications.allexosmonitor.core.domain.repository.IMonitorRepository
import com.axisapplications.allexosmonitor.core.data.mapper.toDomain
import com.axisapplications.allexosmonitor.core.data.dto.MonitorResponseDTO
import kotlinx.coroutines.flow.MutableStateFlow
import kotlinx.coroutines.flow.asStateFlow
import kotlinx.serialization.json.Json
import okhttp3.OkHttpClient
import okhttp3.Request
import okhttp3.Response
import okhttp3.WebSocket
import okhttp3.WebSocketListener

object MonitorRepository : IMonitorRepository {

    private val client = OkHttpClient()

    private val json = Json { ignoreUnknownKeys = true }

    private val _isConnected = MutableStateFlow(false)
    override val isConnected = _isConnected.asStateFlow()

    private val _monitorData = MutableStateFlow<MonitorData?>(null)
    override val monitorData = _monitorData

    private var webSocket: WebSocket? = null
    private const val SOCKET_URL = BuildConfig.ESP_WEBSOCKET_URL

    private const val TAG = "MONITOR_REPOSITORY"

    override fun startMonitoring() {
        try {


            val request = Request.Builder().url(SOCKET_URL).build()

            val listener = object : WebSocketListener() {
                override fun onOpen(webSocket: WebSocket, response: Response) {
                    _isConnected.value = true
                }

                override fun onMessage(webSocket: WebSocket, text: String) {
                    try {
                        val data = json.decodeFromString<MonitorResponseDTO>(text)
                        _monitorData.value = data.toDomain()
                    } catch (e: Exception) {
                        e.printStackTrace()
                    }
                }

                override fun onClosing(webSocket: WebSocket, code: Int, reason: String) {
                    _isConnected.value = false
                }

                override fun onFailure(webSocket: WebSocket, t: Throwable, response: Response?) {
                    _isConnected.value = false
                    _monitorData.value = null
                }
            }

            webSocket = client.newWebSocket(request, listener)
        }catch (e: Exception){
            Log.d(TAG, "Error creating client, e: ${e.message}")
        }
    }

    override fun stopMonitoring() {
        webSocket?.close(1000, "App closed")
        _isConnected.value = false
    }

    override fun sendRawCommand(cmd: String) {
        val success = webSocket?.send(cmd)

        if (success == true) {
            Log.d(TAG, "Command sent")
        } else {
            Log.e(TAG, "Command not sent")
        }

    }


}