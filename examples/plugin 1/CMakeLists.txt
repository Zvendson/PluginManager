add_library(ExamplePlugin1 SHARED
    main.cpp
    plugin1.cpp
)

target_include_directories(ExamplePlugin1 PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/include
)

target_compile_features(ExamplePlugin1 PRIVATE cxx_std_23)

if (MSVC)
    target_compile_options(ExamplePlugin1 PRIVATE /W4 /permissive-)
else()
    target_compile_options(ExamplePlugin1 PRIVATE -Wall -Wextra -Wpedantic)
endif()

set_target_properties(ExamplePlugin1 PROPERTIES
    OUTPUT_NAME "ExamplePlugin1"

    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/$<CONFIG>/Plugins"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/$<CONFIG>/Plugins"
    ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib/$<CONFIG>"
)
