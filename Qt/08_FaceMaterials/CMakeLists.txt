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

project(08_FaceMaterials)

################################################################################
# Build the Example/FaceMaterials executables
################################################################################
set(SRC_FaceMaterials ./facematerials.cpp ./facematerials.h ./main.cpp)

set(MOC_Files ./facematerials.h)
vsn_qt_wrap_cpp(MOC_FaceMaterials ${MOC_Files})

set(RCC_Files ./facematerials.qrc)
vsn_qt_add_resources(RCC_Gui_Materials ${RCC_Files})

# Generate code from ui files
set(UI_Files ./properties.ui)
vsn_qt_wrap_ui(UI_Prop ${UI_Files})

include_directories(${CMAKE_CURRENT_BINARY_DIR})
add_executable(${08_FaceMaterials_OUTPUT} WIN32 ${MOC_FaceMaterials} ${RCC_Gui_Materials} ${UI_Prop} ${SRC_FaceMaterials} ${SRC_Shared})
target_link_libraries(${08_FaceMaterials_OUTPUT} ${C3D_MATH_LIB} ${C3D_VIS_LIB} ${QtVision_OUTPUT} ${STDLIB})
set_target_properties(${08_FaceMaterials_OUTPUT} PROPERTIES FOLDER ${Examples_OUTPUT}/Qt)
###############################################################################
