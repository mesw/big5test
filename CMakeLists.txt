cmake_minimum_required(VERSION 3.16)

project(Big5Wasm VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Gui Qml Quick QuickControls2)

qt_standard_project_setup()

# Set Qt CMake policies to avoid warnings
qt_policy(SET QTP0001 NEW)
qt_policy(SET QTP0004 NEW)

# find_program(NPX_EXECUTABLE NAMES npx npx.cmd REQUIRED)

# # Custom command to generate data JSON
# add_custom_command(
#     OUTPUT ${CMAKE_CURRENT_SOURCE_DIR}/data/questions.json
#            ${CMAKE_CURRENT_SOURCE_DIR}/data/choices.json
#            ${CMAKE_CURRENT_SOURCE_DIR}/data/results.json
#     COMMAND ${NPX_EXECUTABLE} ts-node ${CMAKE_CURRENT_SOURCE_DIR}/scripts/generate_data.ts
#     DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/scripts/generate_data.ts
#     WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
#     COMMENT "Generating JSON data from TypeScript submodule"
# )

# add_custom_target(GenerateData ALL
#     DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/data/questions.json
#             ${CMAKE_CURRENT_SOURCE_DIR}/data/choices.json
#             ${CMAKE_CURRENT_SOURCE_DIR}/data/results.json
# )

qt_add_executable(appBig5Wasm
    src/main.cpp
    src/QuestionModel.cpp src/QuestionModel.h
    src/TestController.cpp src/TestController.h
)

# add_dependencies(appBig5Wasm GenerateData)

qt_add_qml_module(appBig5Wasm
    URI Big5App
    VERSION 1.0
    QML_FILES
        qml/Main.qml
    RESOURCES
        data/questions.json
        data/choices.json
        data/results.json
        data/languages.json
        data/ui_translations.json
)

target_link_libraries(appBig5Wasm
    PRIVATE Qt6::Core Qt6::Gui Qt6::Qml Qt6::Quick Qt6::QuickControls2
)
