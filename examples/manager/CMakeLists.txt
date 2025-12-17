add_executable(ExamplePluginManager
    main.cpp
)

target_link_libraries(ExamplePluginManager PRIVATE PluginManager)
target_compile_features(ExamplePluginManager PRIVATE cxx_std_23)

if (MSVC)
    target_compile_options(ExamplePluginManager PRIVATE /W4 /permissive-)
else()
    target_compile_options(ExamplePluginManager PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Name the exe exactly "PluginManager.exe" / "PluginManager"
set_target_properties(ExamplePluginManager PROPERTIES
    OUTPUT_NAME "PluginManager"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/$<CONFIG>"
)
