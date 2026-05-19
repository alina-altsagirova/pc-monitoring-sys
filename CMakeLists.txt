cmake_minimum_required(VERSION 3.17)
project(pc_monitoryng_sys CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)
find_package(nlohmann_json REQUIRED)
find_package(ixwebsocket REQUIRED)
find_package(PkgConfig REQUIRED)
pkg_check_modules(STATGRAB REQUIRED libstatgrab)
find_package(Boost REQUIRED COMPONENTS system)
find_package(Boost REQUIRED COMPONENTS system)

add_executable(${PROJECT_NAME} backend/monitoring.cpp)

target_include_directories(
    ${PROJECT_NAME} PRIVATE ${STATGRAB_INCLUDE_DIRS}
    ${CMAKE_CURRENT_SOURCE_DIR}/backend/third_party/
    ${Boost_INCLUDE_DIR}
)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
        Threads::Threads
        nlohmann_json::nlohmann_json
        ixwebsocket::ixwebsocket
        Boost::system
        ${STATGRAB_LIBRARIES}
)

#frontend build
find_program(TSC_COMPILER tsc)

set(TS_SOURCE_FILE "${CMAKE_CURRENT_SOURCE_DIR}/frontend/app.ts")
set(JS_OUTPUT_FILE "${CMAKE_CURRENT_SOURCE_DIR}/frontend/app.js")

add_custom_command(
    OUTPUT ${JS_OUTPUT_FILE}
    COMMAND ${TSC_COMPILER} --target es2020 ${TS_SOURCE_FILE} --outFile ${JS_OUTPUT_FILE}
    DEPENDS ${TS_SOURCE_FILE}
)
target_sources(${PROJECT_NAME} PRIVATE ${JS_OUTPUT_FILE})
add_custom_target(copy_frontend ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_CURRENT_SOURCE_DIR}/frontend"
    "${CMAKE_CURRENT_BINARY_DIR}/frontend"
    DEPENDS ${JS_OUTPUT_FILE}
)
add_dependencies(${PROJECT_NAME} copy_frontend)
