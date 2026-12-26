# -----------------------------------------------------------------------#
# project

set (PROJECT X-CSL-Updater)
project( ${PROJECT} )
set (TARGET_NAME ${PROJECT})

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# -----------------------------------------------------------------------#
# project files

file(GLOB_RECURSE CM_FILES 
    "*.h"
    "*.inl"
    "*.hpp"
    "*.cpp"
    "*.ui"
#    "*.qm"
#    "*.ts"
    "*.qrc"
    "*.rc"    
)

foreach(FILE ${CM_FILES}) 	
    get_filename_component(PARENT_DIR "${FILE}" PATH)	
    string(REPLACE  "${CMAKE_SOURCE_DIR}/" "" GROUP "${PARENT_DIR}")	  
    string(REPLACE "/" "\\" GROUP "${GROUP}")
    source_group("${GROUP}" FILES "${FILE}")	
endforeach()

# -----------------------------------------------------------------------#
# compiler and linker settings

if (${CMAKE_CXX_COMPILER_ID} STREQUAL MSVC)

	message ("Building <${PROJECT}> using settings for <${CMAKE_CXX_COMPILER_ID}> compiler")
	add_definitions (/W4  -wd4996 -wd4244 -wd4099 -wd4800 -wd4127)
	
elseif (${CMAKE_CXX_COMPILER_ID} STREQUAL AppleClang)

	message ("Building <${PROJECT}> using settings for <${CMAKE_CXX_COMPILER_ID}> compiler")
	set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wno-unknown-pragmas")

    set(MACOSX_BUNDLE_BUNDLE_NAME ${PROJECT})
    set(MACOSX_BUNDLE_GUI_IDENTIFIER "com.steptosky.X-CSL-Updater")
    set(MACOSX_BUNDLE_INFO_STRING "A Software for the X-CSL-Package project.")
    set(MACOSX_BUNDLE_ICON_FILE "xcsl.icns")

else ()

	message ("Building <${PROJECT}> using settings for <${CMAKE_CXX_COMPILER_ID}> compiler")
	set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wno-unknown-pragmas -no-pie")

endif ()

# -----------------------------------------------------------------------#
# global definitions

# Find the Qt libraries
find_package(Qt6 REQUIRED COMPONENTS Widgets Network)

# Tell CMake to create the ${PROJECT} executable
add_executable(${TARGET_NAME} WIN32 MACOSX_BUNDLE ${CM_FILES} "xcsl.icns")
target_compile_features(${TARGET_NAME} PRIVATE cxx_std_17)

if(MSVC)
    if(CMAKE_GENERATOR MATCHES "^Visual Studio")
        target_compile_options(${TARGET_NAME} PRIVATE /MP)
    endif()

    string(REPLACE "\"" "" STRIPPED_QT_PATH "${QT_PATH}")
    set_target_properties(${TARGET_NAME} PROPERTIES
        VS_DEBUGGER_WORKING_DIRECTORY "$<TARGET_FILE_DIR:${TARGET_NAME}>"
        VS_DEBUGGER_ENVIRONMENT
            "PATH=${STRIPPED_QT_PATH}/bin;%PATH%\nQT_PLUGIN_PATH=${STRIPPED_QT_PATH}/plugins"
        #VS_DEBUGGER_ENVIRONMENT
        #    "QT_DIR=${STRIPPED_QT_PATH}"
    )
endif()

# -----------------------------------------------------------------------#
# Global Libraries linkage 

target_link_libraries(${TARGET_NAME} PRIVATE Qt6::Widgets Qt6::Network)

if (APPLE)
    set_target_properties(${TARGET_NAME}
        PROPERTIES
        RESOURCE "xcsl.icns"
    )
endif()

# Setup output folders for specified project
set_target_properties(${TARGET_NAME}
    PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin
)

# Install script
include(${CMAKE_SOURCE_DIR}/Install.cmake)

