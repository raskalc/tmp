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

project(34_Markup)

################################################################################
# Build the Tutorial/Markup executables
################################################################################
SET(SRC_Markup
    ../34_Markup/main.cpp
    ../34_Markup/markup.cpp
    ../34_Markup/markup.h
)

SET(MOC_Files ./markup.h)
VSN_QT_WRAP_CPP(MOC_Markup ${MOC_Files})

SET(RCC_Files_Model ./markup.qrc)
VSN_QT_ADD_RESOURCES(RCC_Gui ${RCC_Files_Model})

ADD_EXECUTABLE(${34_Markup_OUTPUT} WIN32 ${MOC_Markup} ${MOC_Gui} ${RCC_Gui} ${SRC_Markup} ${SRC_Shared})
TARGET_LINK_LIBRARIES(${34_Markup_OUTPUT} ${C3D_MATH_LIB} ${C3D_VIS_LIB} ${QtVision_OUTPUT} ${STDLIB})

SET_TARGET_PROPERTIES(${34_Markup_OUTPUT} PROPERTIES FOLDER ${Examples_OUTPUT}/Qt)
#qt5_use_modules( ${34_Markup_OUTPUT} Core Gui OpenGL Widgets )
################################################################################
