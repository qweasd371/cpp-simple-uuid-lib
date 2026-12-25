cmake_minimum_required(VERSION 4.5)
project(cpp_simple_uuid_lib)

set(CMAKE_CXX_STANDARD 17)

include_directories(
        ${PROJECT_SOURCE_DIR}/include
        ${PROJECT_SOURCE_DIR}/src
        ${PROJECT_SOURCE_DIR}/third_party/csprng/
)

file(GLOB SRCS
        "${PROJECT_SOURCE_DIR}/include/*"
        "${PROJECT_SOURCE_DIR}/src/*"
        "${PROJECT_SOURCE_DIR}/third_party/csprng/*"
        "${PROJECT_SOURCE_DIR}/main.cpp"
)

add_executable(${PROJECT_NAME}
    ${SRCS}
)
