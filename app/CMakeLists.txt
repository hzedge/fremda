add_library(app INTERFACE)

target_include_directories(
    app INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/app_base>
)

target_link_libraries(app INTERFACE eda_kernel)

add_executable(example_farm_demo
    example_farm_demo/farm_demo_main.cpp
)
target_link_libraries(example_farm_demo PRIVATE app example_mod_farm)

add_executable(example_workflow_demo
    example_workflow_demo/workflow_demo_main.cpp
)
target_link_libraries(example_workflow_demo PRIVATE app)