package com.dreknil.wardrivebridge

import android.content.ComponentName
import android.content.Context
import android.content.Intent
import android.content.ServiceConnection
import android.os.IBinder
import androidx.car.app.Screen
import androidx.car.app.Session
import androidx.lifecycle.DefaultLifecycleObserver
import androidx.lifecycle.LifecycleOwner

// board #5014
class WardriveCarSession : Session() {
    private var scanService: ScanService? = null
    private var autoStarted = false

    private val connection = object : ServiceConnection {
        override fun onServiceConnected(name: ComponentName, binder: IBinder) {
            scanService = (binder as ScanService.LocalBinder).service
            maybeAutoStart()
        }
        override fun onServiceDisconnected(name: ComponentName) {
            scanService = null
        }
    }

    override fun onCreateScreen(intent: Intent): Screen {
        lifecycle.addObserver(object : DefaultLifecycleObserver {
            override fun onStart(owner: LifecycleOwner) {
                carContext.bindService(
                    Intent(carContext, ScanService::class.java),
                    connection, Context.BIND_AUTO_CREATE)
            }
            override fun onStop(owner: LifecycleOwner) {
                maybeAutoStop()
                try { carContext.unbindService(connection) } catch (_: IllegalArgumentException) {}
                scanService = null
            }
        })
        return CarDashboardScreen(carContext)
    }

    private fun maybeAutoStart() {
        if (!AppSettings(carContext).autoStartOnCar) return
        val svc = scanService ?: return
        if (svc.running) return
        svc.startRun(notifyRig = true, reason = "Android Auto connected")
        autoStarted = svc.running
    }

    private fun maybeAutoStop() {
        if (!AppSettings(carContext).autoStartOnCar) return
        val svc = scanService ?: ScanService.instance ?: return
        if (autoStarted && svc.running) svc.stopRun(notifyRig = true, reason = "Android Auto disconnected")
        autoStarted = false
    }
}
