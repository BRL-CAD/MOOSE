#########################################################################
#
#	BRL-CAD
#
#	Copyright (c) 2011-2026 United States Government as represented by
#	the U.S. Army Research Laboratory.
#
#	This library is free software; you can redistribute it and/or
#	modify it under the terms of the GNU Lesser General Public License
#	version 2.1 as published by the Free Software Foundation.
#
#	This library is distributed in the hope that it will be useful, but
#	WITHOUT ANY WARRANTY; without even the implied warranty of
#	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
#	Lesser General Public License for more details.
#
#	You should have received a copy of the GNU Lesser General Public
#	License along with this file; see the file named COPYING for more
#	information.
#
#########################################################################
#	@file src/CMakeLists.txt
#########################################################################


INCLUDE_DIRECTORIES(
        ${MOOSE_SOURCE_DIR}/include
        ${MOOSE_BINARY_DIR}/include
        ${BRLCAD_INCLUDE_DIRS}
        ${ZLIB_INCLUDE_DIRS}
        ${OPENNURBS_INCLUDE_DIRS}
)

# Module: Database
SET(DatabaseSources "")
ADD_SUBDIRECTORY(Database)
GET_DIRECTORY_PROPERTY(DatabaseSources DIRECTORY Database DEFINITION DatabaseSources)

# Module: Command string
SET(CommandStringSources "")
IF(MODULE_COMMANDSTRING)
    ADD_SUBDIRECTORY(CommandString)
    GET_DIRECTORY_PROPERTY(CommandStringSources DIRECTORY CommandString DEFINITION CommandStringSources)

    IF(BRLCAD_USE_STATIC_LIBS)
        SET(COMMANDSTRING_LIBRARIES
            BRLCAD::ged-static
        )
    ELSE(BRLCAD_USE_STATIC_LIBS)
        SET(COMMANDSTRING_LIBRARIES
            BRLCAD::ged
        )
    ENDIF(BRLCAD_USE_STATIC_LIBS)

    SET(CMAKE_INSTALL_RPATH "${BRLCAD_LIB_DIR}")
ENDIF(MODULE_COMMANDSTRING)

IF(NOT BRLCAD_USE_STATIC_LIBS)
    SET(CMAKE_INSTALL_RPATH "${BRLCAD_LIB_DIR}")
ENDIF(NOT BRLCAD_USE_STATIC_LIBS)

# Module: C
SET(CSources "")
IF(MODULE_C)
    ADD_SUBDIRECTORY(C)
    GET_DIRECTORY_PROPERTY(CSources DIRECTORY C DEFINITION CSources)
ENDIF(MODULE_C)

# Module: Lua
SET(LuaSources "")
IF(MODULE_LUA)
    FIND_PACKAGE(Lua REQUIRED)
    INCLUDE_DIRECTORIES(${LUA_INCLUDE_DIR})
    ADD_SUBDIRECTORY(Lua)
    GET_DIRECTORY_PROPERTY(LuaSources DIRECTORY Lua DEFINITION LuaSources)
ENDIF(MODULE_LUA)

# Module: Python
IF(MODULE_PYTHON)
    ADD_SUBDIRECTORY(Python)
ENDIF(MODULE_PYTHON)

SET(MooseSources
    ${DatabaseSources}
    ${CommandStringSources}
    ${CSources}
    ${LuaSources}
    globals.cpp
    VectorList.cpp
)

SET(MooseHeaders
    ${MOOSE_SOURCE_DIR}/include/brlcad/globals.h
    ${MOOSE_SOURCE_DIR}/include/brlcad/vector.h
    ${MOOSE_SOURCE_DIR}/include/brlcad/VectorList.h
    ${MOOSE_BINARY_DIR}/include/brlcad/version.h
)

SET(VERSION_MAJOR 0)
SET(VERSION_MINOR 2)
SET(VERSION_PATCH 0)

IF(MSVC)
    STRING(TIMESTAMP COMPILATION_YEAR "%Y" UTC)
    SET(BRLCAD_ICON "${BRLCAD_BASE_DIR}/share/doc/html/manuals/BRL-CAD_gear_logo.ico")
    CONFIGURE_FILE(brlcad.rc.in "${CMAKE_CURRENT_BINARY_DIR}/brlcad.rc")
    SET(MooseSources
        ${MooseSources}
        "${CMAKE_CURRENT_BINARY_DIR}/brlcad.rc"
    )

    ADD_DEFINITIONS("-DBRLCAD_MOOSE_EXPORT=__declspec(dllexport)")
    SET(MSVC_LIBRARIES
        Ws2_32
        Psapi
        Rpcrt4
        Shlwapi
    )
ELSE(MSVC)
    ADD_DEFINITIONS("-DBRLCAD_MOOSE_EXPORT=")
ENDIF(MSVC)

LINK_DIRECTORIES(${BRLCAD_LIB_DIR})

ADD_LIBRARY(brlcad SHARED ${MooseSources})
IF(BRLCAD_USE_STATIC_LIBS)
    TARGET_LINK_LIBRARIES(brlcad
        ${COMMANDSTRING_LIBRARIES}
        BRLCAD::rt-static
        BRLCAD::nmg-static
        BRLCAD::wdb-static
        BRLCAD::bn-static
        BRLCAD::brep-static
        BRLCAD::bv-static
        BRLCAD::bg-static
        BRLCAD::bu-static
        #BRLCAD::gdiam-static
        liblmdb.a ##LMDB::LMDB_STATIC
        libmanifold.a #manifold::manifold-static
        libmmesh.a #mmesh::mmesh-static
        opennurbsStatic #OPENNURBS::OPENNURBS_STATIC
        #BRLCAD::poly2tri-static
        #BRLCAD::vds-static
        libregex_brl.a #REGEX::REGEX_STATIC
        ZLIB::ZLIB_STATIC
        ${MSVC_LIBRARIES}
        ${LUA_LIBRARIES}
        ${CMAKE_DL_LIBS}
        Threads::Threads
        #UUID_LIBRARIES
    )
ELSE(BRLCAD_USE_STATIC_LIBS)
    TARGET_LINK_LIBRARIES(brlcad
        ${COMMANDSTRING_LIBRARIES}
        BRLCAD::rt
        ${MSVC_LIBRARIES}
        ${LUA_LIBRARIES}
    )
ENDIF(BRLCAD_USE_STATIC_LIBS)

IF(MODULE_PYTHON)
    ADD_CUSTOM_COMMAND(TARGET brlcad POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy
        $<TARGET_FILE:brlcad>
        ${MOOSE_SOURCE_DIR}/src/Python/brlcad/$<TARGET_FILE_NAME:brlcad>)
        INSTALL(TARGETS brlcad DESTINATION brlcad)
ENDIF(MODULE_PYTHON)

INSTALL(TARGETS brlcad DESTINATION lib)
INSTALL(FILES ${MooseHeaders} DESTINATION include/brlcad)

ADD_EXECUTABLE(generateDataTest Database/tests/generateData.cpp)
TARGET_LINK_LIBRARIES(generateDataTest brlcad)
ADD_TEST(NAME generateDataTest_getTitle COMMAND generateDataTest getTitle)

ADD_EXECUTABLE(getTitleTest Database/tests/getTitle.cpp)
TARGET_LINK_LIBRARIES(getTitleTest brlcad)
ADD_TEST(NAME getTitleTest_const COMMAND getTitleTest const)
ADD_TEST(NAME getTitleTest_file COMMAND getTitleTest file)
ADD_TEST(NAME getTitleTest_memory COMMAND getTitleTest memory)
ADD_TEST(NAME cleanupTests COMMAND ${CMAKE_COMMAND} -E rm gettitle.g)

IF(MODULE_C)
    ADD_EXECUTABLE(generateDataCTest C/tests/generateData.c)
    TARGET_LINK_LIBRARIES(generateDataCTest brlcad)
    ADD_TEST(NAME generateDataCTest_getTitle COMMAND generateDataCTest getTitleC)

    ADD_EXECUTABLE(getTitleCTest C/tests/getTitle.c)
    TARGET_LINK_LIBRARIES(getTitleCTest brlcad)
    ADD_TEST(NAME getTitleCTest_const COMMAND getTitleCTest const)
    ADD_TEST(NAME getTitleCTest_file COMMAND getTitleCTest file)
    ADD_TEST(NAME getTitleCTest_memory COMMAND getTitleCTest memory)

    ADD_EXECUTABLE(vectorListCTest C/tests/vectorList.c)
    TARGET_LINK_LIBRARIES(vectorListCTest brlcad)
    ADD_TEST(NAME vectorListCTest_iterate COMMAND vectorListCTest iterate)

    ADD_TEST(NAME cleanupCTests COMMAND ${CMAKE_COMMAND} -E rm gettitleC.g)
ENDIF(MODULE_C)
