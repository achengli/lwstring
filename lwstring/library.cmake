# LWSTRING_COMPILE_OPTIONS: If defined, it provide compiler options for generated library.
# LWSTRING_COMPILE_DEFINITIONS: If defined, it provides "-D" definitions to the library build
#

# Custom include directory
set(LWSTRING_CUSTOM_INC_DIR ${CMAKE_CURRENT_BINARY_DIR}/lib_inc)

# Library core sources
set(lwstring_core_SRCS
    ${CMAKE_CURRENT_LIST_DIR}/src/lwstring/lwstring.c
)

# Setup include directories
set(lwstring_include_DIRS
    ${CMAKE_CURRENT_LIST_DIR}/src/include
    ${LWPKT_CUSTOM_INC_DIR}
)

# Register library to the system
add_library(lwstring)
target_sources(lwstring PRIVATE ${lwstring_core_SRCS})
target_include_directories(lwstring PUBLIC ${lwstring_include_DIRS})
target_compile_options(lwstring PRIVATE ${LWSTRING_COMPILE_OPTIONS})
target_compile_definitions(lwstring PRIVATE ${LWSTRING_COMPILE_DEFINITIONS})
