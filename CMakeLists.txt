cmake_minimum_required(VERSION 3.20)
project(Trace VERSION 0.2.0 LANGUAGES CXX)

if(NOT WIN32)
    message(FATAL_ERROR "Trace is a native Windows application.")
endif()

add_executable(Trace WIN32 src/main.cpp)
target_compile_features(Trace PRIVATE cxx_std_17)
target_compile_definitions(Trace PRIVATE
    UNICODE
    _UNICODE
    WIN32_LEAN_AND_MEAN
    NOMINMAX
    _WIN32_WINNT=0x0601
)
target_link_libraries(Trace PRIVATE comdlg32 user32 gdi32 shell32 psapi)

add_library(winmm_proxy SHARED src/winmm_proxy.cpp)
target_compile_features(winmm_proxy PRIVATE cxx_std_17)
target_compile_definitions(winmm_proxy PRIVATE
    WIN32_LEAN_AND_MEAN
    NOMINMAX
    _WIN32_WINNT=0x0601
)
target_link_libraries(winmm_proxy PRIVATE user32 gdi32)
set_target_properties(winmm_proxy PROPERTIES
    OUTPUT_NAME "winmm"
    PREFIX ""
    CXX_EXTENSIONS OFF
)

if(CMAKE_SIZEOF_VOID_P EQUAL 4)
    target_compile_definitions(winmm_proxy PRIVATE TRACE_PROXY_X86_BUILD=1)
    target_sources(winmm_proxy PRIVATE
        src/winmm_proxy_x86.def
        src/winmm_forwarders.inc
        src/winmm_forwarder_stubs_x86.inc
    )
endif()

if(CMAKE_SIZEOF_VOID_P EQUAL 4)
    add_executable(verify_winmm_exports tools/verify_winmm_exports.cpp)
    target_compile_features(verify_winmm_exports PRIVATE cxx_std_17)
    target_compile_definitions(verify_winmm_exports PRIVATE UNICODE _UNICODE WIN32_LEAN_AND_MEAN NOMINMAX)
endif()

if(MSVC)
    target_compile_options(Trace PRIVATE /W4 /permissive- /utf-8)
    target_compile_options(winmm_proxy PRIVATE /W4 /permissive- /utf-8)
    set_property(TARGET Trace PROPERTY
        MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
    set_property(TARGET winmm_proxy PROPERTY
        MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

set_target_properties(Trace PROPERTIES
    OUTPUT_NAME "Trace"
    CXX_EXTENSIONS OFF
)
