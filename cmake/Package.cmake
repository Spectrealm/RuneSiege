# Lab 10 packages the Release build and its dependencies using CMake install rules.
# https://edinburgh-napier.github.io/set09121/lab10_1.html
set(RUNE_OPENAL_SOURCE "" CACHE FILEPATH "OpenAL Soft 1.18.1 source archive")
if(NOT EXISTS "${RUNE_OPENAL_SOURCE}")
    message(FATAL_ERROR "Set RUNE_OPENAL_SOURCE to openal-soft-1.18.1.tar.bz2. See README.md.")
endif()
file(SHA256 "${RUNE_OPENAL_SOURCE}" openal_hash)
if(NOT openal_hash STREQUAL "2d51a6529526ef22484f51567e31a5c346a599767991a3dc9d4dcd9d9cec71dd")
    message(FATAL_ERROR "RUNE_OPENAL_SOURCE must be the original OpenAL Soft 1.18.1 archive.")
endif()

set(install_files [=[  SetOutPath "$INSTDIR"
  File "${PAYLOAD}\RuneSiege.exe"
]=])
set(uninstall_files [=[  Delete "$INSTDIR\RuneSiege.exe"
]=])
install(TARGETS RuneSiege RUNTIME DESTINATION . COMPONENT RuneSiegeRuntime CONFIGURATIONS Release)

# Give the installer the same file list as CPack. The uninstaller removes only those files.
macro(package_files folder)
    install(FILES ${ARGN} DESTINATION "${folder}" COMPONENT RuneSiegeRuntime CONFIGURATIONS Release)
    set(subfolder "")
    if(NOT "${folder}" STREQUAL ".")
        set(subfolder "\\${folder}")
    endif()
    string(APPEND install_files "  SetOutPath \"$INSTDIR${subfolder}\"\n")
    foreach(file_path ${ARGN})
        get_filename_component(file_name "${file_path}" NAME)
        string(APPEND install_files "  File \"\${PAYLOAD}${subfolder}\\${file_name}\"\n")
        string(APPEND uninstall_files "  Delete \"$INSTDIR${subfolder}\\${file_name}\"\n")
    endforeach()
    if(NOT "${folder}" STREQUAL ".")
        string(APPEND uninstall_files "  RMDir \"$INSTDIR\\${folder}\"\n")
    endif()
endmacro()

file(GLOB licence_files CONFIGURE_DEPENDS "${CMAKE_CURRENT_LIST_DIR}/licenses/*.txt")
configure_file("lib/SFML/license.md" "licenses/SFML.md" COPYONLY)
configure_file("lib/box2d/LICENSE" "licenses/Box2D.txt" COPYONLY)
configure_file("${RUNE_OPENAL_SOURCE}" "licenses/openal-soft-1.18.1.tar.bz2" COPYONLY)
package_files(. "${rune_openal}")
package_files(Art ${rune_art})
package_files(Sound ${rune_sounds})
package_files(licenses ${licence_files}
    "${CMAKE_CURRENT_BINARY_DIR}/licenses/SFML.md"
    "${CMAKE_CURRENT_BINARY_DIR}/licenses/Box2D.txt"
    "${CMAKE_CURRENT_BINARY_DIR}/licenses/openal-soft-1.18.1.tar.bz2")

set(CPACK_GENERATOR "ZIP")
set(CPACK_PACKAGE_NAME "RuneSiege")
set(CPACK_PACKAGE_VERSION "0.1.2")
set(CPACK_PACKAGE_FILE_NAME "RuneSiege-${CPACK_PACKAGE_VERSION}-Windows-x64")
set(CPACK_INSTALL_CMAKE_PROJECTS "${CMAKE_BINARY_DIR};RuneSiege;RuneSiegeRuntime;/")
set(CPACK_PACKAGE_CHECKSUM SHA256)
include(CPack)

configure_file("${CMAKE_CURRENT_LIST_DIR}/RuneSiege.nsi.in"
               "${CMAKE_CURRENT_BINARY_DIR}/RuneSiege.nsi" @ONLY)
