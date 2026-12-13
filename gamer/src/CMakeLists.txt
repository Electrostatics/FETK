##########
# CMakeLists.txt for FETK/gamer/src
##########

# Initial setup for build
setup_for_build()


#####
# Build and install gamer
#####

include_directories(${CMAKE_CURRENT_BINARY_DIR})
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/base)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/triangle)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/tetgen)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/biom)

configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/config/gamercf.h.in
    ${CMAKE_CURRENT_BINARY_DIR}/gamercf.h
)
add_build_items(
    TYPE INTERNAL_HEADERS
    ITEMS ${CMAKE_CURRENT_BINARY_DIR}/gamercf.h
)

add_subdirectory(base)
add_subdirectory(triangle)
add_subdirectory(tetgen)
add_subdirectory(biom)

#message(STATUS "With sources: ${SOURCES}")
#message(STATUS "With external headers: ${EXTERNAL_HEADERS}")
#message(STATUS "With internal headers: ${INTERNAL_HEADERS}")

add_library(gamer ${SOURCES} ${EXTERNAL_HEADERS} ${INTERNAL_HEADERS})
target_link_libraries(gamer ${GAMER_EXT_LIBS} ${GAMER_INT_LIBS})

if(FETK_BUILD_TESTS)
    add_executable(test_read_off ../tests/test_read_off.cpp)
    target_link_libraries(test_read_off gamer)
    add_test(NAME gamer_read_off COMMAND ${CMAKE_COMMAND}
        -DREADER=$<TARGET_FILE:test_read_off>
        -P ${CMAKE_CURRENT_SOURCE_DIR}/../tests/test_read_off.cmake)
    add_test(NAME gamer_read_off_molecular COMMAND test_read_off
        ${CMAKE_CURRENT_SOURCE_DIR}/../tools/MolecularMesh/1CID.pdb.output.surf.off molecular)
    set_tests_properties(gamer_read_off_molecular PROPERTIES TIMEOUT 60)
    add_executable(test_tetgen_pool ../tests/test_tetgen_pool.cpp)
    target_link_libraries(test_tetgen_pool gamer)
    foreach(case rollover invalid mesh attribute-limit)
        add_test(NAME tetgen_pool_${case} COMMAND test_tetgen_pool ${case})
    endforeach()
    set_tests_properties(tetgen_pool_rollover tetgen_pool_invalid
        tetgen_pool_mesh tetgen_pool_attribute-limit PROPERTIES TIMEOUT 60)
endif()

get_target_property( SOURCE_TREE_INCLUDE_DIRS gamer INCLUDE_DIRECTORIES )
target_include_directories( gamer
    INTERFACE 
        "$<BUILD_INTERFACE:${SOURCE_TREE_INCLUDE_DIRS}>"
        "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>"
)

install(FILES ${EXTERNAL_HEADERS} DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(TARGETS gamer DESTINATION ${CMAKE_INSTALL_LIBDIR})
