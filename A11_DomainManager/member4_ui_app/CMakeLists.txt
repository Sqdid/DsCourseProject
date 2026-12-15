cmake_minimum_required(VERSION 3.15)
project(member4_ui_app LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(EASYX_ROOT "D:/vs/VC/Auxiliary/VS")
include_directories(${EASYX_ROOT}/include)
link_directories(${EASYX_ROOT}/lib/x64)

add_executable(member4_ui_app
    main.cpp
    DomainUI.cpp
    DomainUI.h
    ../common/splitDomain.cpp
    ../common/String.cpp
    ../member1_tree/DomainTree.cpp
    ../member1_tree/insertDomain.cpp
    ../member1_tree/getAll.cpp
    ../member1_tree/getRoot.cpp
    ../member1_tree/destoryTree.cpp
    ../member1_tree/listByTLD.cpp
    ../member2_query/DomainOperator.cpp
    ../member2_query/findInTree.cpp
    ../member3_io_valid/DomainDataTool.cpp
    ../member3_io_valid/checkDomain_checkIP.cpp
    ../member3_io_valid/load_save.cpp
    ../member3_io_valid/search_sort.cpp
)

target_compile_definitions(member4_ui_app PRIVATE _CRT_SECURE_NO_WARNINGS)
target_compile_options(member4_ui_app PRIVATE /utf-8)
target_link_libraries(member4_ui_app PRIVATE EasyXw gdi32 user32)
set_target_properties(member4_ui_app PROPERTIES WIN32_EXECUTABLE TRUE)
