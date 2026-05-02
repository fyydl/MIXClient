cmake_minimum_required(VERSION 3.22.1)
project("MixClient")


#add_library(shadowhook SHARED IMPORTED)
#set_target_properties(shadowhook PROPERTIES IMPORTED_LOCATION ${CMAKE_SOURCE_DIR}/lib/${CMAKE_ANDROID_ARCH_ABI}/libshadowhook.so)
find_package(shadowhook REQUIRED CONFIG)


add_library(${CMAKE_PROJECT_NAME} SHARED
        main.cpp
        mcpe/MinecraftGame.cpp
        mcpe/GuiData.cpp
        mcpe/ClientInstance.cpp
)
target_include_directories(${CMAKE_PROJECT_NAME} PUBLIC
        ${CMAKE_SOURCE_DIR}
        ${CMAKE_SOURCE_DIR}/include
)


target_link_libraries(${CMAKE_PROJECT_NAME}
        shadowhook::shadowhook
        android
        log
)