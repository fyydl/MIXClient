package com.mucheng.mix.client

import android.os.Bundle
import android.os.Environment
import android.widget.Toast
import androidx.activity.enableEdgeToEdge
import androidx.appcompat.app.AppCompatActivity
import com.mucheng.mix.client.core.ModuleSettings
import com.mucheng.mix.client.databinding.ActivityMainBinding
import java.io.File
import java.io.IOException

class MainActivity : AppCompatActivity() {

    private lateinit var viewBinding: ActivityMainBinding

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        enableEdgeToEdge()
        viewBinding = ActivityMainBinding.inflate(layoutInflater)
        setContentView(viewBinding.root)

        setSupportActionBar(viewBinding.toolbar)
        supportActionBar?.apply {
            subtitle =
                if (ModuleSettings.isModuleActivated()) "Xposed: 已激活" else "Xposed: 未激活"
        }


        try {
            val nativeLibraryDir = File(applicationInfo.nativeLibraryDir)
            val storageExternalDir = File(Environment.getExternalStorageDirectory(), "MIX-Client")
            if (storageExternalDir.isFile) {
                storageExternalDir.delete()
            }
            storageExternalDir.mkdirs()

            val children = nativeLibraryDir.listFiles() ?: emptyArray()
            for (child in children) {
                if (!child.isFile) {
                    continue
                }

                val mappingFile = File(storageExternalDir, child.name)
                mappingFile.writeBytes(child.readBytes())
            }
        } catch (e: IOException) {
            Toast.makeText(this, e.message, Toast.LENGTH_LONG)
                .show()
        }
    }

}