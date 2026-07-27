set(WINTERS_ENGINE_DIR "${WINTERS_ROOT_DIR}/Engine")
set(WINTERS_ENGINE_OUTPUT_DIR "${WINTERS_ENGINE_DIR}/Bin")

set(WINTERS_IMGUI_SOURCES
    "${WINTERS_ENGINE_DIR}/External/imgui/backends/imgui_impl_dx11.cpp"
    "${WINTERS_ENGINE_DIR}/External/imgui/backends/imgui_impl_dx12.cpp"
    "${WINTERS_ENGINE_DIR}/External/imgui/backends/imgui_impl_win32.cpp"
    "${WINTERS_ENGINE_DIR}/External/imgui/imgui.cpp"
    "${WINTERS_ENGINE_DIR}/External/imgui/imgui_demo.cpp"
    "${WINTERS_ENGINE_DIR}/External/imgui/imgui_draw.cpp"
    "${WINTERS_ENGINE_DIR}/External/imgui/imgui_tables.cpp"
    "${WINTERS_ENGINE_DIR}/External/imgui/imgui_widgets.cpp"
)

set(WINTERS_LUA_SOURCES
    "${WINTERS_ENGINE_DIR}/External/lua-5.4.8/src/lapi.c"
    "${WINTERS_ENGINE_DIR}/External/lua-5.4.8/src/lauxlib.c"
    "${WINTERS_ENGINE_DIR}/External/lua-5.4.8/src/lbaselib.c"
    "${WINTERS_ENGINE_DIR}/External/lua-5.4.8/src/lcode.c"
    "${WINTERS_ENGINE_DIR}/External/lua-5.4.8/src/lcorolib.c"
    "${WINTERS_ENGINE_DIR}/External/lua-5.4.8/src/lctype.c"
    "${WINTERS_ENGINE_DIR}/External/lua-5.4.8/src/ldblib.c"
    "${WINTERS_ENGINE_DIR}/External/lua-5.4.8/src/ldebug.c"
    "${WINTERS_ENGINE_DIR}/External/lua-5.4.8/src/ldo.c"
    "${WINTERS_ENGINE_DIR}/External/lua-5.4.8/src/ldump.c"
    "${WINTERS_ENGINE_DIR}/External/lua-5.4.8/src/lfunc.c"
    "${WINTERS_ENGINE_DIR}/External/lua-5.4.8/src/lgc.c"
    "${WINTERS_ENGINE_DIR}/External/lua-5.4.8/src/linit.c"
    "${WINTERS_ENGINE_DIR}/External/lua-5.4.8/src/liolib.c"
    "${WINTERS_ENGINE_DIR}/External/lua-5.4.8/src/llex.c"
    "${WINTERS_ENGINE_DIR}/External/lua-5.4.8/src/lmathlib.c"
    "${WINTERS_ENGINE_DIR}/External/lua-5.4.8/src/lmem.c"
    "${WINTERS_ENGINE_DIR}/External/lua-5.4.8/src/loadlib.c"
    "${WINTERS_ENGINE_DIR}/External/lua-5.4.8/src/lobject.c"
    "${WINTERS_ENGINE_DIR}/External/lua-5.4.8/src/lopcodes.c"
    "${WINTERS_ENGINE_DIR}/External/lua-5.4.8/src/loslib.c"
    "${WINTERS_ENGINE_DIR}/External/lua-5.4.8/src/lparser.c"
    "${WINTERS_ENGINE_DIR}/External/lua-5.4.8/src/lstate.c"
    "${WINTERS_ENGINE_DIR}/External/lua-5.4.8/src/lstring.c"
    "${WINTERS_ENGINE_DIR}/External/lua-5.4.8/src/lstrlib.c"
    "${WINTERS_ENGINE_DIR}/External/lua-5.4.8/src/ltable.c"
    "${WINTERS_ENGINE_DIR}/External/lua-5.4.8/src/ltablib.c"
    "${WINTERS_ENGINE_DIR}/External/lua-5.4.8/src/ltm.c"
    "${WINTERS_ENGINE_DIR}/External/lua-5.4.8/src/lundump.c"
    "${WINTERS_ENGINE_DIR}/External/lua-5.4.8/src/lutf8lib.c"
    "${WINTERS_ENGINE_DIR}/External/lua-5.4.8/src/lvm.c"
    "${WINTERS_ENGINE_DIR}/External/lua-5.4.8/src/lzio.c"
)

file(GLOB_RECURSE WINTERS_ENGINE_PRIVATE_SOURCES CONFIGURE_DEPENDS
    "${WINTERS_ENGINE_DIR}/Private/*.cpp"
)

file(GLOB_RECURSE WINTERS_ENGINE_HEADERS CONFIGURE_DEPENDS
    "${WINTERS_ENGINE_DIR}/Include/*.h"
    "${WINTERS_ENGINE_DIR}/Public/*.h"
    "${WINTERS_ENGINE_DIR}/Private/*.h"
)

add_library(WintersEngine SHARED
    ${WINTERS_IMGUI_SOURCES}
    ${WINTERS_LUA_SOURCES}
    ${WINTERS_ENGINE_PRIVATE_SOURCES}
    ${WINTERS_ENGINE_HEADERS}
)

add_library(Winters::Engine ALIAS WintersEngine)

set_target_properties(WintersEngine PROPERTIES
    OUTPUT_NAME "WintersEngine"
    FOLDER "Engine"
)

WintersApplyMsvcCommonOptions(WintersEngine)
WintersSetOutputDirectories(WintersEngine "${WINTERS_ENGINE_OUTPUT_DIR}")

target_precompile_headers(WintersEngine PRIVATE
    "$<$<COMPILE_LANGUAGE:CXX>:${WINTERS_ENGINE_DIR}/Public/WintersPCH.h>"
)

set_source_files_properties(${WINTERS_LUA_SOURCES} PROPERTIES
    SKIP_PRECOMPILE_HEADERS ON
)

target_compile_definitions(WintersEngine PRIVATE
    WINTERS_ENGINE_EXPORTS
    WIN32
    UNICODE
    _UNICODE
    _WINDOWS
    _USRDLL
    $<$<CONFIG:Debug>:WINTERS_PROFILING>
    $<$<CONFIG:Debug>:_DEBUG>
    $<$<CONFIG:Release>:NDEBUG>
)

target_include_directories(WintersEngine
    PUBLIC
        "${WINTERS_ENGINE_DIR}/Include"
        "${WINTERS_ENGINE_DIR}/Public"
        "${WINTERS_ENGINE_DIR}/External/tracy"
    PRIVATE
        "${WINTERS_ENGINE_DIR}/External/imgui"
        "${WINTERS_ENGINE_DIR}/External/imgui/backends"
        "${WINTERS_ENGINE_DIR}/Private"
        "${WINTERS_ENGINE_DIR}/Public/ECS"
        "${WINTERS_ENGINE_DIR}/Public/ECS/Components"
        "${WINTERS_ENGINE_DIR}/Public/ECS/Systems"
        "${WINTERS_ENGINE_DIR}/Public/Sound"
        "${WINTERS_ENGINE_DIR}/ThirdPartyLib/Assimp/Inc"
        "${WINTERS_ENGINE_DIR}/ThirdPartyLib/DirectXTK/Inc"
        "${WINTERS_ENGINE_DIR}/ThirdPartyLib/FMOD/Inc"
)

target_link_libraries(WintersEngine PRIVATE
    Winters::Assimp
    Winters::DirectXTK
    Winters::FMOD
    Winters::WindowsGraphicsDX11
    Winters::WindowsGraphicsDX12
)

# 물리 트리 미러 - .vcxproj.filters와 동일 규칙 (Tools/BuildSystem/sync_vcxproj_filters.py 참조)
source_group(TREE "${WINTERS_ENGINE_DIR}" FILES
    ${WINTERS_IMGUI_SOURCES}
    ${WINTERS_LUA_SOURCES}
    ${WINTERS_ENGINE_PRIVATE_SOURCES}
    ${WINTERS_ENGINE_HEADERS}
)

if(WINTERS_ENABLE_ENGINE_POST_BUILD_DEPLOY)
    add_custom_command(TARGET WintersEngine POST_BUILD
        COMMAND "${WINTERS_ROOT_DIR}/UpdateLib.bat"
        WORKING_DIRECTORY "${WINTERS_ROOT_DIR}"
        COMMENT "Deploying WintersEngine artifacts through UpdateLib.bat"
        VERBATIM
    )
endif()
