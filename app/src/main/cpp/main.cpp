#include "main.h"
#include <string>
#include <sstream>
#include <shadowhook.h>
#include <mcpe/MinecraftGame.h>

JavaVM *Main::vm = nullptr;
long Main::baseAddress = 0L;

jint JNI_OnLoad(JavaVM *vm, void *unused) {
    Main::vm = vm;
    JNIEnv *env = nullptr;
    if (vm->GetEnv(reinterpret_cast<void **>(&env), JNI_VERSION_1_6) != JNI_OK) {
        return JNI_ERR;
    }

    if (shadowhook_init(SHADOWHOOK_MODE_UNIQUE, false) != SHADOWHOOK_ERRNO_OK) {
        Main::showToast("Shadowhook Initialize Failed");
        return JNI_ERR;
    }

    Main::baseAddress = Main::findLibBaseAddress("libminecraftpe.so");
    if (!Main::baseAddress) {
        Main::showToast("Base address == 0L");
        return JNI_ERR;
    }

    if (!shadowhook_hook_func_addr(
            reinterpret_cast<void *>(Main::baseAddress + 0x3E57EE0),
            (void *) MinecraftGame::_initMinecraftGame,
            (void **) &MinecraftGame::_initMinecraftGameOrigin)) {
        Main::showToast("Hook Failed");
    } else {
        Main::showToast("Hook Successfully");
    }

    return JNI_VERSION_1_6;
}

void JNI_OnUnload(JavaVM *vm, void *unused) {
    Main::vm = nullptr;
}

JNIEnv *Main::currentEnv() {
    JNIEnv *env = nullptr;
    vm->AttachCurrentThread(&env, nullptr);
    return env;
}

int Main::myPid() {
    JNIEnv *env = currentEnv();
    jclass processClass = env->FindClass("android/os/Process");
    jmethodID myPidMethod = env->GetStaticMethodID(processClass, "myPid", "()I");
    return env->CallStaticIntMethod(processClass, myPidMethod);
}

long Main::findLibBaseAddress(std::string libName) {
    int pid = myPid();
    std::ifstream ifstream;
    std::ostringstream ostringstream;
    ostringstream << "/proc/" << pid << "/maps";

    ifstream.open(ostringstream.str(), std::ios::in);
    if (ifstream.bad()) {
        ifstream.close();
        return 0L;
    }

    long localBaseAddress = 0L;
    std::string line;
    while (getline(ifstream, line)) {
        if (strstr(line.c_str(), libName.c_str()) != nullptr) {
            sscanf(line.c_str(), "%lx-%*lx", &localBaseAddress);
            break;
        }
    }

    ifstream.close();
    ostringstream.clear();
    line.clear();
    return localBaseAddress;
}

jobject Main::getApplication() {
    JNIEnv *env = currentEnv();
    jclass activityThreadClass = env->FindClass("android/app/ActivityThread");
    jmethodID currentActivityThreadMethod = env->GetStaticMethodID(activityThreadClass,
                                                                   "currentActivityThread",
                                                                   "()Landroid/app/ActivityThread;");
    jobject activityThread = env->CallStaticObjectMethod(activityThreadClass,
                                                         currentActivityThreadMethod);
    jmethodID getApplicationMethod = env->GetMethodID(activityThreadClass,
                                                      "getApplication",
                                                      "()Landroid/app/Application;");
    jobject application = env->CallObjectMethod(activityThread, getApplicationMethod);
    return application;
}

void Main::showToast(std::string message) {
    JNIEnv *env = currentEnv();
    jclass toastClass = env->FindClass("android/widget/Toast");
    jmethodID makeTextMethod = env->GetStaticMethodID(toastClass, "makeText",
                                                      "(Landroid/content/Context;Ljava/lang/CharSequence;I)Landroid/widget/Toast;");
    jstring messageStr = env->NewStringUTF(message.c_str());
    jobject toast = env->CallStaticObjectMethod(toastClass, makeTextMethod,
                                                getApplication(), messageStr, 0);
    jmethodID showMethod = env->GetMethodID(toastClass, "show", "()V");
    env->CallVoidMethod(toast, showMethod);
}

std::string Main::toHexString(long value) {
    std::ostringstream ostringstream;
    ostringstream << std::hex << value;
    return ostringstream.str();
}

extern "C"
JNIEXPORT void JNICALL
Java_com_mucheng_mix_client_core_Core_displayClientMessage(JNIEnv *env, jobject thiz) {
    MinecraftGame *minecraftGame = MinecraftGame::getInstance();
    GuiData *guiData = minecraftGame->getPrimaryGuiData();
    guiData->displayClientMessage("Hello, world!");
}

extern "C"
JNIEXPORT void JNICALL
Java_com_mucheng_mix_client_core_Core_setClientGameMode(JNIEnv *env, jobject thiz) {
    MinecraftGame *minecraftGame = MinecraftGame::getInstance();
    ClientInstance *clientInstance = minecraftGame->getPrimaryClientInstance();
    clientInstance->setClientGameMode(GameType::CREATIVE);
}