################################################################################
#                                                                              #
#  Copyright (c) 2016, C3D Labs LLC                                            #
#  All rights reserved.                                                        #
#                                                                              #
#  This file is part of C3DVision Library                                      #
#  http://c3dlabs.com                                                          #
#                                                                              #
#  Exclusive rights to C3D Vision, any copies or components (parts) thereof    #
#  and other intellectual property belong to C3D Labs, LLC (the Rightholder).  #
#  The license rights and restrictions are regulated by the Agreement between  #
#  the User and the Rightholder.                                               #
#                                                                              #
################################################################################

# NOTE: CMake 3.15+ is recommended for CMAKE_MSVC_RUNTIME_LIBRARY
cmake_minimum_required(VERSION 3.15)
project(07_MathGeoms)

set(BUILD_SHARED_LIBS OFF CACHE BOOL "Build shared libraries" FORCE)

# --- MSVC STATIC RUNTIME FIX (Предыдущая CMAKE_MSVC_RUNTIME_LIBRARY была недостаточной) ---
# Глобальная переменная CMAKE_MSVC_RUNTIME_LIBRARY часто игнорируется или переопределяется.
# Мы применим свойство статической компоновки непосредственно к цели исполняемого файла ниже
# для гарантированного эффекта, что является рекомендуемой практикой современного CMake.
# Старое глобальное определение удалено.
# --- END MSVC STATIC RUNTIME FIX ---

set(MOC_Files qexampletools.h view.h editor.h sk.cpp sk.h)
vsn_qt_wrap_cpp(MOC_Gui ${MOC_Files})

set(RCC_Files ./resources.qrc)
vsn_qt_add_resources(RCC_Gui_Locators ${RCC_Files})
################################################################################
# Build the Tutorial/MathGeoms executables
################################################################################
set(SRC_MathGeom
        utils.cpp
        gWindow.cpp
        gWindow.h
        sk.cpp
        sk.h
        view.cpp
        editor.cpp
        editor.h
        qexampletools.h
        view.h
        ../07_MathGeoms/mathgeoms.cpp
)

add_executable(${07_MathGeoms_OUTPUT} WIN32 ${MOC_Gui} ${RCC_Gui_Locators} ${SRC_MathGeom})

# --- ПРИМЕНЕНИЕ СТАТИЧЕСКОЙ СРЕДЫ ВЫПОЛНЕНИЯ MSVC НЕПОСРЕДСТВЕННО К ЦЕЛИ ---
# Это свойство гарантирует, что исполняемый файл компонуется с /MT (Release) и /MTd (Debug),
# устраняя зависимость от динамической библиотеки MSVCP140.DLL для этой цели.
if (MSVC)
    set_target_properties(${07_MathGeoms_OUTPUT} PROPERTIES
            MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>"
    )
endif()
# ПРИМЕЧАНИЕ: Все связанные библиотеки (C3D_MATH_LIB, C3D_VIS_LIB, QtVision_OUTPUT, STDLIB)
# ДОЛЖНЫ быть скомпилированы с той же статической средой выполнения (/MT или /MTd),
# чтобы избежать ошибок компоновщика.
# -------------------------------------------------------------------------

target_link_libraries(${07_MathGeoms_OUTPUT} ${C3D_MATH_LIB} ${C3D_VIS_LIB} ${QtVision_OUTPUT} ${STDLIB})

set_target_properties(${07_MathGeoms_OUTPUT} PROPERTIES FOLDER ${Examples_OUTPUT}/Qt)
################################################################################
