
# options
# -----------------------------------------------------------------------#
option(CLEANUP_INSTALL_FIRST "Will cleanup the install folder before install." ON)

install(CODE "message(\"[INSTALL] Start install process...\")")

# -----------------------------------------------------------------------#
# check for Release configuration for Installing

install(CODE [=[
  if(NOT DEFINED CMAKE_INSTALL_CONFIG_NAME)
    message(FATAL_ERROR "Install configuration is unknown.")
  endif()

  if(NOT CMAKE_INSTALL_CONFIG_NAME STREQUAL "Release")
    message(FATAL_ERROR "Only Release install is allowed. Current install config: ${CMAKE_INSTALL_CONFIG_NAME}")
  endif()
]=])

# -----------------------------------------------------------------------#
# setup variables

set(DEPLOY_DIR_REL Deployed)

# -----------------------------------------------------------------------#
# grab variables to Install context
# Expand project metadata at configure time and CMAKE_INSTALL_PREFIX at install time.
install(CODE "
    set(PROJECT \"${PROJECT}\")
    set(VERSION \"${VersionMajorString}.${VersionMinorString}.${VersionPatchString}\")
    set(vcs_revision \"${vcs_revision}\")
    set(SOURCE_DIR \"${CMAKE_SOURCE_DIR}\")
    set(DEPLOY_DIR \"\${CMAKE_INSTALL_PREFIX}/${DEPLOY_DIR_REL}\")
    set(PACKAGE_DIR \"\${CMAKE_INSTALL_PREFIX}/Packaged\")
")

# -----------------------------------------------------------------------#
# cleanup

if (CLEANUP_INSTALL_FIRST)
    install(CODE [[file(REMOVE_RECURSE "${DEPLOY_DIR}" "${PACKAGE_DIR}")]])
endif()

# -----------------------------------------------------------------------#
# create dirs

install(CODE [[file(MAKE_DIRECTORY "${PACKAGE_DIR}")]])

# -----------------------------------------------------------------------#
# deploying
# Deploy the application at the root of the portable package.

install(TARGETS ${PROJECT}
    RUNTIME DESTINATION ${DEPLOY_DIR_REL}
    BUNDLE DESTINATION ${DEPLOY_DIR_REL}
)

set(deploy_options)
if (MSVC)
    set(deploy_options
        NO_COMPILER_RUNTIME
        DEPLOY_TOOL_OPTIONS --no-system-d3d-compiler --no-system-dxc-compiler --no-opengl-sw --release
    )
elseif (APPLE)
    set_target_properties(${PROJECT} PROPERTIES INSTALL_RPATH "@executable_path/../Frameworks")
    set(deploy_options DEPLOY_TOOL_OPTIONS -codesign=-)
else ()
    set_target_properties(${PROJECT} PROPERTIES INSTALL_RPATH "$ORIGIN/lib")
    set(deploy_options INCLUDE_PLUGINS qwayland)
endif()

qt_generate_deploy_app_script(
    TARGET ${PROJECT}
    OUTPUT_SCRIPT deploy_script
    NO_TRANSLATIONS
    ${deploy_options}
)

# Qt deploys relative to the install prefix. Keep Packaged outside that tree.
install(CODE "
    block()
        set(CMAKE_INSTALL_PREFIX \"\${DEPLOY_DIR}\")
        set(QT_DEPLOY_BIN_DIR .)
        set(QT_DEPLOY_LIB_DIR lib)
        include(\"${deploy_script}\")
    endblock()
")

if (MSVC)
    # Qt 6.10.3 windeployqt copies icuuc.dll, which Windows already provides.
    install(CODE [[file(REMOVE "${DEPLOY_DIR}/icuuc.dll")]])
endif()

# -----------------------------------------------------------------------#
# additional parts

install(
    DIRECTORY 
    ${CMAKE_SOURCE_DIR}/docs/
    DESTINATION ${DEPLOY_DIR_REL}
    FILES_MATCHING PATTERN "*.txt"
)

install(
    FILES
    ${CMAKE_SOURCE_DIR}/LICENSE
    ${CMAKE_SOURCE_DIR}/TRADEMARKS.md
    DESTINATION ${DEPLOY_DIR_REL}
)

install(
    DIRECTORY
    ${CMAKE_SOURCE_DIR}/Licenses/
    DESTINATION ${DEPLOY_DIR_REL}/Licenses
)

# -----------------------------------------------------------------------#
# Packaging
if (MSVC)
    install(SCRIPT "${CMAKE_SOURCE_DIR}/Install-winpackage.cmake")
elseif (APPLE)
    install(SCRIPT "${CMAKE_SOURCE_DIR}/Install-macpackage.cmake")
else ()
    install(SCRIPT "${CMAKE_SOURCE_DIR}/Install-linpackage.cmake")
endif()

# -----------------------------------------------------------------------#

install (CODE "message(\"[INSTALL] Install process done.\")")
