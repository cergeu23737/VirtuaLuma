# Include this directory from an AzaharPlus build after citra_core is defined.
# Example in AzaharPlus src/core/CMakeLists.txt:
#   add_subdirectory(/absolute/path/to/VirtuaLuma/integrations/azaharplus
#                    ${CMAKE_BINARY_DIR}/virtualuma-azaharplus)
#
# Apply patches/0001-install-virtualuma-service.patch to the matching AzaharPlus
# checkout so Core::System installs the guest-visible vlu:U service after
# Service::Init().

if(NOT TARGET citra_core)
    message(FATAL_ERROR "VirtuaLuma integration requires the citra_core target")
endif()

target_sources(citra_core PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/virtualuma_azaharplus.cpp
    ${CMAKE_CURRENT_LIST_DIR}/virtualuma_service.cpp
)

target_compile_definitions(citra_core PRIVATE VIRTUALUMA_ENABLED=1)

target_include_directories(citra_core PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}
    ${CMAKE_CURRENT_LIST_DIR}/../../include
)
