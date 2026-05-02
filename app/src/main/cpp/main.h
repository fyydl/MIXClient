#ifndef MIX_CLIENT_MAIN_H
#define MIX_CLIENT_MAIN_H

#include <jni.h>
#include <string>
#include <fstream>
#include <sstream>

class Main {
public:
    Main() = delete;

    static JavaVM *vm;

    static long baseAddress;

    static JNIEnv *currentEnv();

    static int myPid();

    static long findLibBaseAddress(std::string libName);

    static jobject getApplication();

    static void showToast(std::string message);

    static std::string toHexString(long value);
};

#endif //MIX_CLIENT_MAIN_H
