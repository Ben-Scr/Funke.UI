cmake_minimum_required(VERSION 3.21)
project(FunkeUI VERSION 0.8.0 LANGUAGES CXX)

find_package(Threads REQUIRED)
set(ui packages/Funke.UI)
add_library(FunkeUI STATIC
    ${ui}/src/Document.cpp
    ${ui}/src/PathShape.cpp
    ${ui}/src/KitAnimation.cpp
    ${ui}/src/KitCore.cpp
    ${ui}/src/KitDock.cpp
    ${ui}/src/KitGraph.cpp
    ${ui}/src/KitLists.cpp
    ${ui}/src/KitMenu.cpp
    ${ui}/src/KitProperty.cpp
    ${ui}/src/KitTree.cpp
)
add_library(Funke::UI ALIAS FunkeUI)
target_compile_features(FunkeUI PUBLIC cxx_std_20)
target_include_directories(FunkeUI PUBLIC ${ui}/include PRIVATE Funke-Engine/src)
target_link_libraries(FunkeUI PRIVATE Threads::Threads)
if(MSVC)
    target_compile_options(FunkeUI PRIVATE /utf-8)
endif()

if(PROJECT_IS_TOP_LEVEL)
    add_executable(Button examples/Button.cpp)
    target_link_libraries(Button PRIVATE Funke::UI)

    include(CTest)
    if(BUILD_TESTING)
        add_test(NAME Button COMMAND Button)
        foreach(test IN ITEMS DocumentTests KitTests)
            add_executable(${test} ${ui}/tests/${test}.cpp)
            target_link_libraries(${test} PRIVATE Funke::UI)
            # DocumentTests uses assert even in optimized builds.
            if(MSVC)
                target_compile_options(${test} PRIVATE /utf-8 /UNDEBUG)
            else()
                target_compile_options(${test} PRIVATE -UNDEBUG)
            endif()
            add_test(NAME ${test} COMMAND ${test})
        endforeach()
    endif()
endif()
