################################################################################
#                                                                              #
#  Copyright (c) 2023, C3D Labs LLC                                            #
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

project(Examples)
cmake_minimum_required(VERSION 3.5)

################################################################################
# Build the Example/Test executables
################################################################################
if(C3DVision_GUI_QT5_EXAMPLES OR C3DVision_GUI_QT6_EXAMPLES)
    ###############################################################################
    # Triangle
    set(00_Triangle_OUTPUT "00_Triangle")
    add_subdirectory(00_Triangle)
    ###############################################################################
    # Quadrangle
    set(01_Quadrangle_OUTPUT "01_Quadrangle")
    add_subdirectory(01_Quadrangle)
    ###############################################################################
    # LineSegment
    set(02_LineSegment_OUTPUT "02_LineSegment")
    add_subdirectory(02_LineSegment)
    ###############################################################################
    # BasicsGeoms
    set(03_BasicsGeoms_OUTPUT "03_BasicsGeoms")
    add_subdirectory(03_BasicsGeoms)
    ###############################################################################
    # Background
    set(04_Background_OUTPUT "04_Background")
    add_subdirectory(04_Background)
    ###############################################################################
    # Texture
    set(05_Texture2d_OUTPUT "05_Texture2d")
    add_subdirectory(05_Texture2d)
    ###############################################################################
    # HeightMap
    set(06_HeightMap_OUTPUT "06_HeightMap")
    add_subdirectory(06_HeightMap)
    ###############################################################################
    # MathGeoms
    set(07_MathGeoms_OUTPUT "07_MathGeoms")
    add_subdirectory(07_MathGeoms)
    ###############################################################################
    # FaceMaterials
    set(08_FaceMaterials_OUTPUT "08_FaceMaterials")
    add_subdirectory(08_FaceMaterials)
    ###############################################################################
    # ModelLoading
    set(09_ModelLoading_OUTPUT "09_ModelLoading")
    add_subdirectory(09_ModelLoading)
    ###############################################################################
    # Texture3D
    set(10_Texture3d_OUTPUT "10_Texture3d")
    add_subdirectory(10_Texture3d)
    ###############################################################################
    # Materials
    set(11_Materials_OUTPUT "11_Materials")
    add_subdirectory(11_Materials)
    ###############################################################################
    # Annotations
    set(12_Annotations_OUTPUT "12_Annotations")
    add_subdirectory(12_Annotations)
    ###############################################################################
    # PickingPrimitive
    set(13_PickingPrimitive_OUTPUT "13_PickingPrimitive")
    add_subdirectory(13_PickingPrimitive)
    ###############################################################################
    # SectionPlaneEditor
    set(14_SectionPlane_OUTPUT "14_SectionPlane")
    add_subdirectory(14_SectionPlane)
    ###############################################################################
    # BoundingBoxModifier
    set(15_BoundingBoxModifier_OUTPUT "15_BoundingBoxModifier")
    add_subdirectory(15_BoundingBoxModifier)
    ###############################################################################
    # PixelCulling
    set(16_PixelCulling_OUTPUT "16_PixelCulling")
    add_subdirectory(16_PixelCulling)
    ###############################################################################
    # SceneModifier
    set(17_SceneModifier_OUTPUT "17_SceneModifier")
    add_subdirectory(17_SceneModifier)
    ###############################################################################
    # Lighting
    set(18_Lighting_OUTPUT "18_Lighting")
    add_subdirectory(18_Lighting)
    ###############################################################################
    # SceneModifier
    set(19_OpenScene_OUTPUT "19_OpenScene")
    add_subdirectory(19_OpenScene)
    ###############################################################################
    # SceneViews
    set(20_SceneViews_OUTPUT "20_SceneViews")
    add_subdirectory(20_SceneViews)
    ###############################################################################
    # CurveStyle
    set(22_CurveStyle_OUTPUT "22_CurveStyle")
    add_subdirectory(22_CurveStyle)
    ###############################################################################
    # Selection
    set(23_Selection_OUTPUT "23_Selection")
    add_subdirectory(23_Selection)
    ###############################################################################
    # RenderLayers
    set(24_RenderLayers_OUTPUT "24_RenderLayers")
    add_subdirectory(24_RenderLayers)
    ###############################################################################
    # Locators
    set(25_Locators_OUTPUT "25_Locators")
    add_subdirectory(25_Locators)
    ###############################################################################
    # Locators
#    set(26_Sketch_OUTPUT "25_Locators/26_Sketch")
#    add_subdirectory(25_Locators/26_Sketch)
    ###############################################################################
    # GrabImages
    set(27_GrabImage_OUTPUT "27_GrabImage")
    add_subdirectory(27_GrabImage)
    ###############################################################################
    # Widgets
    set(32_Widgets_OUTPUT "32_Widgets")
    add_subdirectory(32_Widgets)
    ###############################################################################
    # SpecialWidgets
    set(33_SpecialWidgets_OUTPUT "33_SpecialWidgets")
    add_subdirectory(33_SpecialWidgets)
    ###############################################################################
    # Markup
    set(34_Markup_OUTPUT "34_Markup")
    add_subdirectory(34_Markup)
    ###############################################################################
    # RefGeoms
    set(28_RefGeoms_OUTPUT "28_RefGeoms")
    add_subdirectory(28_RefGeoms)
    ###############################################################################
    # ReplaceRep
    set(31_ReplaceRep_OUTPUT "31_ReplaceRep")
    add_subdirectory(31_ReplaceRep)
    ###############################################################################
    # Fonts
    set(35_Fonts_OUTPUT "35_Fonts")
    add_subdirectory(35_Fonts)
    ###############################################################################
    # GroupGeometry
    set(36_GroupGeometry_OUTPUT "36_GroupGeometry")
    add_subdirectory(36_GroupGeometry)
    ###############################################################################
    # GroupGeometry
    set(37_UserCameraProcess_OUTPUT "37_UserCameraProcess")
    add_subdirectory(37_UserCameraProcess)
    ###############################################################################
    # GroupGeometry
    set(38_PolygonGeometry_OUTPUT "38_PolygonGeometry")
    add_subdirectory(38_PolygonGeometry)
    ###############################################################################
    # TriadGeometry
    set(40_TriadGeometry_OUTPUT "40_TriadGeometry")
    add_subdirectory(40_TriadGeometry)
    ###############################################################################
    # PostProcess
    set(41_PostProcess_OUTPUT "41_PostProcess")
    add_subdirectory(41_PostProcess)
    ###############################################################################
    # Explode
    set(42_Explode_OUTPUT "42_Explode")
    add_subdirectory(42_Explode)
    ###############################################################################
    # Explode
    set(43_Explode_OUTPUT "43_ExplodeManager")
    add_subdirectory(43_ExplodeManager)
    ###############################################################################
    # SignalsSlots
    set(44_SignalsSlots_OUTPUT "44_SignalsSlots")
    add_subdirectory(44_SignalsSlots)
    ###############################################################################
    # 45_OpenGlWindow
    set(45_OpenGLWindow_OUTPUT "45_OpenGlWindow")
    add_subdirectory(45_OpenGlWindow)
    ###############################################################################
    # Workshop
    set(50_Workshop_OUTPUT "50_Workshop")
    add_subdirectory(50_Workshop)
    ###############################################################################
    # Example
    set(51_MathModifier_OUTPUT "51_MathModifier")
    add_subdirectory(51_MathModifier)
    ###############################################################################
    # AssemblySolver
    set(60_AssemblySolver_OUTPUT "60_AssemblySolver")
    add_subdirectory(60_AssemblySolver)
    ###############################################################################
    # CollisionDetector
    set(61_CollisionDetector_OUTPUT "61_CollisionDetector")
    add_subdirectory(61_CollisionDetector)
    ###############################################################################
endif()
