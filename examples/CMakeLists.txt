set_property(GLOBAL PROPERTY USE_FOLDERS ON)

add_subdirectory("plugin 1" "plugin_1_build")
add_subdirectory("plugin 2" "plugin_2_build")
add_subdirectory("manager"  "manager_build")

add_dependencies(ExamplePluginManager
    ExamplePlugin1
    ExamplePlugin2
)

set_target_properties(ExamplePlugin1        PROPERTIES FOLDER "Examples")
set_target_properties(ExamplePlugin2        PROPERTIES FOLDER "Examples")
set_target_properties(ExamplePluginManager  PROPERTIES FOLDER "Examples")
