# Include this directory from an AzaharPlus build after citra_core is defined.
# Example in AzaharPlus src/core/CMakeLists.txt:
#   add_subdirectory(/path/to/VirtuaLuma/integrations/azaharplus
#                    ${CMAKE_BINARY_DIR}/virtualuma-azaharplus)

if(NOT TARGET citra_core)
    message(FATAL_ERROR "VirtuaLuma integration requires the citra_core target")
endif()

target_sources(citra_core PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/virtualuma_azaharplus.cpp
)

target_include_directories(citra_core PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/../../include
)
