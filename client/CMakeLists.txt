cmake_minimum_required(VERSION 3.22)
project(td_client)

find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL2 REQUIRED sdl2)
pkg_check_modules(SDL2IMAGE REQUIRED SDL2_image)
pkg_check_modules(ENET REQUIRED libenet)

add_executable(td_client client.cpp)
target_include_directories(td_client PRIVATE ${SDL2_INCLUDE_DIRS} ${SDL2IMAGE_INCLUDE_DIRS} ${ENET_INCLUDE_DIRS})
target_link_libraries(td_client PRIVATE ${SDL2_LIBRARIES} ${SDL2IMAGE_LIBRARIES} ${ENET_LIBRARIES})
