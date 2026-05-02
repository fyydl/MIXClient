package com.mucheng.mix.client.core

import android.annotation.SuppressLint
import android.app.Activity
import android.os.Bundle
import android.os.Environment
import android.view.Gravity
import android.widget.Button
import android.widget.LinearLayout
import android.widget.PopupWindow
import com.bytedance.shadowhook.ShadowHook
import com.bytedance.shadowhook.ShadowHook.ConfigBuilder
import de.robv.android.xposed.IXposedHookLoadPackage
import de.robv.android.xposed.XC_MethodHook
import de.robv.android.xposed.XC_MethodReplacement
import de.robv.android.xposed.XposedHelpers
import de.robv.android.xposed.callbacks.XC_LoadPackage
import java.io.File


class Entrance : IXposedHookLoadPackage {

    override fun handleLoadPackage(lpparam: XC_LoadPackage.LoadPackageParam) {
        // 1. 目标：com.mu Cheng.mix.client
        if ("com.mucheng.mix.client" == lpparam.packageName) {
            // 强制“isModuleActivated”返回 true
            XposedHelpers.findAndHookMethod(
                ModuleSettings::class.java.name,
                lpparam.classLoader,
                "isModuleActivated",
                XC_MethodReplacement.returnConstant(true)
            )
        }

        // 2. 目标：com.mojang.minecraftpe（Minecraft PE）
        if ("com.mojang.minecraftpe" == lpparam.packageName) {
            // 挂钩MainActivity的Create
            XposedHelpers.findAndHookMethod(
                "com.mojang.minecraftpe.MainActivity",
                lpparam.classLoader,
                "onCreate",
                Bundle::class.java,
                object : XC_MethodHook() {
                    @SuppressLint("UnsafeDynamicallyLoadedCode")
                    override fun beforeHookedMethod(param: MethodHookParam) {
                        super.beforeHookedMethod(param)
                        val activity = param.thisObject as Activity

                        try {
                            // 3. 将文件从外部存储复制到应用程序的文件目录
                            val storageExternalDir = File(Environment.getExternalStorageDirectory(), "MIX-Client")
                            val children = storageExternalDir.listFiles() ?: emptyArray()
                            for (child in children) {
                                if (!child.isFile) continue
                                val mappingFile = File(activity.filesDir, child.name)
                                mappingFile.writeBytes(child.readBytes())
                            }

                            // 4. 加载原生库
                            System.load(File(activity.filesDir, "libshadowhook.so").absolutePath)
                            ShadowHook.init(ConfigBuilder().setMode(ShadowHook.Mode.UNIQUE).build())
                            System.load(File(activity.filesDir, "libMixClient.so").absolutePath)

                            // 5. 预加载功能
                            preload(activity)
                        } catch (e: Exception) {
                            e.printStackTrace()
                            activity.finish()
                        }
                    }
                }
            )
        }
    }

    // 6. 创建并显示带有按钮的 PopupWindow
    private fun preload(activity: Activity) {
        val popupWindow = PopupWindow()
        popupWindow.contentView = LinearLayout(activity).apply {
            orientation = LinearLayout.VERTICAL
            addView(Button(activity).apply {
                text = "displayClientMessage"
                setOnClickListener { Core.displayClientMessage() }
            })
            addView(Button(activity).apply {
                text = "setClientGameMode"
                setOnClickListener { Core.setClientGameMode() }
            })
        }
        popupWindow.width = -2
        popupWindow.height = -2
        popupWindow.isFocusable = false
        activity.window.decorView.post {
            popupWindow.showAtLocation(activity.window.decorView, Gravity.RIGHT or Gravity.CENTER, 0, 0)
        }
    }
}