# We can't use the `OPTIONS` keyword
set(LIBTYPE "STATIC")
set(ALSOFT_EXAMPLES OFF)

CPMAddPackage(
    NAME openal-soft
    URL https://gitlab.com/chriskcat/openal-soft/-/archive/1.24.1/openal-soft-1.24.1.zip
    VERSION 1.24.1
    PATCHES openal-soft.patch
)

# Unset the variables to avoid polluting the scope for the other packages
unset(ALSOFT_EXAMPLES)
unset(LIBTYPE)

if (LINUX)
    CPMAddPackage(
        NAME ogg
        URL https://gitlab.xiph.org/xiph/ogg/-/archive/v1.3.5/ogg-v1.3.5.zip
        VERSION 1.3.5
    )

    CPMAddPackage(
        NAME vorbis
        URL https://gitlab.xiph.org/xiph/vorbis/-/archive/v1.3.7/vorbis-v1.3.7.zip
        VERSION 1.3.7
        PATCHES vorbis.patch vorbis-lib.patch
        OPTIONS
            INSTALL_CMAKE_PACKAGE_MODULE ON
    )
    set(VORBIS_INCLUDE_DIR "${vorbis_SOURCE_DIR}/include" CACHE INTERNAL "Path to Vorbis include directory")

    set(INSTALL_MANPAGES OFF)
    CPMAddPackage(
        NAME flac
        # Weirdly enough, the .zip file does not extract properly because of locale problems in build environments
        URL https://gitlab.xiph.org/xiph/flac/-/archive/1.4.3/flac-1.4.3.tar.gz
        VERSION 1.4.3
        PATCHES
            flac.patch flac-cpu.patch
    )
    unset(INSTALL_MANPAGES)
    set(FLAC_INCLUDE_DIR "${flac_SOURCE_DIR}/include" CACHE INTERNAL "Path to FLAC include directory")

    CPMAddPackage(
        NAME freetype
        URL https://gitlab.freedesktop.org/freetype/freetype/-/archive/VER-2-13-3/freetype-VER-2-13-3.zip
        VERSION 2.13.3
    )

    set(SFML_EXTRA_PATCHES sfml-audio.patch)
endif()

CPMAddPackage(
    NAME sfml
    URL https://github.com/SFML/SFML/archive/refs/tags/2.6.2.zip
    OVERRIDE_FIND_PACKAGE
    # For some very bizarre reason, the SFML CMakeLists.txt file completely
    # ignores the OPTIONS parameter, so we have to patch it manually
    PATCHES sfml.patch ${SFML_EXTRA_PATCHES}
)

set(SFML_INCLUDE_DIR "${sfml_SOURCE_DIR}/include" CACHE INTERNAL "Path to SFML include directory")
