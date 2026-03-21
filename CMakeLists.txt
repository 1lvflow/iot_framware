cmake_minimum_required(VERSION 3.28)
project(STM32Progect C)

set(CMAKE_C_STANDARD 11)


include_directories(System/inc Libraries/inc Libraries/src User/API User Utils Hardware)


# ʹ��file(GLOB)��ȡ����.c�ļ�
file(GLOB USER_SOURCES "User/*.c" "User/API/*.c")
file(GLOB SYSTEM_SOURCES "System/src/*.c")
file(GLOB UTILS_SOURCES "Utils/*.c")

add_executable(STM32Progect
        ${USER_SOURCES}
        ${SYSTEM_SOURCES}
        ${UTILS_SOURCES}
        User/common/systemc.h
        User/common/iot_net.h
        User/common/iot_net.c)
