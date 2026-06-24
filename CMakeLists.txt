cmake_minimum_required(VERSION 3.20)
project(lobster_arb_engine VERSION 1.0.0 LANGUAGES CXX)

# ============================================================
#  Compiler requirements
# ============================================================
set(CMAKE_CXX_STANDARD          20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS        OFF)

# ============================================================
#  Build type default
# ============================================================
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# ============================================================
#  Compiler flags
# ============================================================
set(COMMON_FLAGS
    -O3
    -march=native
    -funroll-loops
    -Wall
    -Wextra
    -Wpedantic
    -Wshadow
    -Wconversion
)

# Link-time optimisation (GCC / Clang)
include(CheckIPOSupported)
check_ipo_supported(RESULT IPO_SUPPORTED OUTPUT IPO_OUTPUT)
if(IPO_SUPPORTED)
    set(CMAKE_INTERPROCEDURAL_OPTIMIZATION TRUE)
    message(STATUS "LTO enabled")
else()
    message(STATUS "LTO not supported: ${IPO_OUTPUT}")
endif()

# ============================================================
#  Library target: engine + simulator
# ============================================================
add_library(arb_core STATIC
    src/BitboardEngine.cpp
    src/TickReplay.cpp
)

target_include_directories(arb_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_options(arb_core PRIVATE ${COMMON_FLAGS})

# ============================================================
#  Executable target
# ============================================================
add_executable(arb_engine src/Main.cpp)

target_link_libraries(arb_engine PRIVATE arb_core)

target_compile_options(arb_engine PRIVATE ${COMMON_FLAGS})

# ============================================================
#  Install
# ============================================================
install(TARGETS arb_engine DESTINATION bin)
install(TARGETS arb_core   DESTINATION lib)
install(DIRECTORY include/  DESTINATION include)

# ============================================================
#  Status summary
# ============================================================
message(STATUS "======================================")
message(STATUS "  lobster_arb_engine ${PROJECT_VERSION}")
message(STATUS "  Build type  : ${CMAKE_BUILD_TYPE}")
message(STATUS "  C++ standard: C++${CMAKE_CXX_STANDARD}")
message(STATUS "  Compiler    : ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}")
message(STATUS "======================================")