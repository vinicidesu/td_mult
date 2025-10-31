cmake_minimum_required(VERSION 3.22)
project(td_server)

find_package(PkgConfig REQUIRED)
pkg_check_modules(ENET libenet REQUIRED)

add_executable(td_server server.cpp)
target_include_directories(td_server PRIVATE ${ENET_INCLUDE_DIRS})
target_link_libraries(td_server PRIVATE ${ENET_LIBRARIES})
