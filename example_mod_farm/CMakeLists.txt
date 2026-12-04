add_library(example_mod_farm INTERFACE)

target_include_directories(
    example_mod_farm INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
)

target_link_libraries(
    example_mod_farm INTERFACE
        eda_kernel
        support
)