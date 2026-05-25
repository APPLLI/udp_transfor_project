cmake_minimum_required(VERSION 3.10)
project(udp_image_sender C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -Wextra")

include_directories(
    ${CMAKE_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/util
    ${CMAKE_SOURCE_DIR}/hal
    ${CMAKE_SOURCE_DIR}/net
    ${CMAKE_SOURCE_DIR}/app
)

set(SOURCES
    main.c
    util/checksum.c
    util/byteorder.c
    hal/raw_socket.c
    net/eth.c
    net/arp.c
    net/ip.c
    net/icmp.c
    net/udp.c
    app/send_image.c
)

add_executable(my_stack ${SOURCES})

target_link_libraries(my_stack)
