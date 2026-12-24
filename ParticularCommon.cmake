# Gemeinsame Basis aller Particular-Sound-Plugins.
# Einbinden im Plugin-CMakeLists (nach juce_add_plugin):
#
#   set(PARTICULAR_COMMON "${CMAKE_CURRENT_SOURCE_DIR}/../ParticularCommon" CACHE PATH "")
#   include("${PARTICULAR_COMMON}/ParticularCommon.cmake")
#   particular_common_setup(MeinPlugin)
#
# Danach stehen zur Verfuegung:
#   #include "ParticularStyle.h"      Metall-Look (Flaechen, Schrauben, Akzentfarbe)
#   #include "SegmentedControl.h"     Segment-Schalter
#   #include "PresetBar.h"            Preset-Leiste
#   #include <ParticularAssets.h>     ParticularAssets::logo_png, ::MontserratMedium_ttf, ::MontserratSemiBold_ttf, ::MontserratBold_ttf
#
# Liegt kein ../ParticularCommon neben dem Plugin (z. B. beim GitHub-Build), holen die
# Plugins es von https://github.com/XenoxAFL/ParticularCommon (siehe README).

set(_PC_DIR "${CMAKE_CURRENT_LIST_DIR}")

function(particular_common_setup target)
    if(NOT TARGET ParticularAssets)
        juce_add_binary_data(ParticularAssets
            HEADER_NAME ParticularAssets.h
            NAMESPACE   ParticularAssets
            SOURCES
                "${_PC_DIR}/Resources/logo.png"
                "${_PC_DIR}/Resources/Montserrat-Medium.ttf"
                "${_PC_DIR}/Resources/Montserrat-SemiBold.ttf"
                "${_PC_DIR}/Resources/Montserrat-Bold.ttf")
    endif()
    target_include_directories(${target} PRIVATE "${_PC_DIR}/include")
    target_link_libraries(${target} PRIVATE ParticularAssets)
endfunction()
