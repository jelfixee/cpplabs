cmake_minimum_required(VERSION 3.21)

project(LabSuite VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 6.6 REQUIRED COMPONENTS Core Gui Widgets Qml Quick QuickControls2 Charts Concurrent)
find_package(muParser REQUIRED)
find_package(Catch2 3 CONFIG QUIET)

qt_standard_project_setup()

qt_policy(SET QTP0001 NEW)

# QuickQanava подключается как submodule, когда он доступен.
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/QuickQanava/CMakeLists.txt")
    add_subdirectory(QuickQanava)
endif()

qt_add_library(labsuite_qml SHARED)

qt_add_qml_module(labsuite_qml
    URI LabSuite
    VERSION 1.0
    OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/modules/LabSuite
    QML_FILES
        ui/Main.qml
        ui/Sidebar.qml
        ui/ValidatedTextField.qml
        ui/PresetBar.qml
        ui/FlowBox.qml
        ui/ServiceTestPage.qml
        ui/Lab1Page.qml
        ui/Lab2Page.qml
        ui/Lab3Page.qml
        ui/Lab4Page.qml
        ui/Lab5Page.qml
        ui/Lab6Page.qml
        ui/Lab7Page.qml
        ui/Lab7TreePage.qml
        ui/SettingsPage.qml
    SOURCES
        src/core/parser/ParserService.h
        src/core/parser/ParserService.cpp
        src/core/validation/ValidatorService.h
        src/core/validation/ValidatorService.cpp
        src/core/presets/PresetService.h
        src/core/presets/PresetService.cpp
        src/core/labs/lab1/Lab1Algo.h
        src/core/labs/lab1/Lab1Algo.cpp
        src/core/labs/lab2/Lab2Algo.h
        src/core/labs/lab2/Lab2Algo.cpp
        src/core/labs/lab2/RegionContourAlgo.h
        src/core/labs/lab2/RegionContourAlgo.cpp
        src/core/labs/lab3/PiecewiseAlgo.h
        src/core/labs/lab3/PiecewiseAlgo.cpp
        src/core/labs/lab3/NameAlgo.h
        src/core/labs/lab3/NameAlgo.cpp
        src/core/labs/lab4/HexWidthAlgo.h
        src/core/labs/lab4/HexWidthAlgo.cpp
        src/core/labs/lab4/FloatBitsAlgo.h
        src/core/labs/lab4/FloatBitsAlgo.cpp
        src/core/labs/lab4/AsciiCategoryAlgo.h
        src/core/labs/lab4/AsciiCategoryAlgo.cpp
        src/core/labs/lab4/RadixConversionAlgo.h
        src/core/labs/lab4/RadixConversionAlgo.cpp
        src/core/labs/lab5/DoubleBuildAlgo.h
        src/core/labs/lab5/DoubleBuildAlgo.cpp
        src/core/labs/lab6/SignalAlgo.h
        src/core/labs/lab6/SignalAlgo.cpp
        src/core/labs/lab7/TextAlgo.h
        src/core/labs/lab7/TextAlgo.cpp
        src/bridges/Lab1Controller.h
        src/bridges/Lab1Controller.cpp
        src/bridges/Lab2Controller.h
        src/bridges/Lab2Controller.cpp
        src/bridges/Lab3Controller.h
        src/bridges/Lab3Controller.cpp
        src/bridges/Lab4Controller.h
        src/bridges/Lab4Controller.cpp
        src/bridges/Lab5Controller.h
        src/bridges/Lab5Controller.cpp
        src/bridges/Lab6Controller.h
        src/bridges/Lab6Controller.cpp
        src/bridges/Lab7Controller.h
        src/bridges/Lab7Controller.cpp
        src/bridges/SettingsService.h
        src/bridges/SettingsService.cpp
        src/bridges/Theme.h
        src/bridges/Theme.cpp
        src/external/Cxx2FlowService.h
        src/external/Cxx2FlowService.cpp
)

qt_add_resources(labsuite_qml "presets"
    PREFIX "/"
    FILES
        resources/presets.json
)

target_include_directories(labsuite_qml PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core/parser
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core/validation
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core/presets
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core/labs/lab1
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core/labs/lab2
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core/labs/lab3
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core/labs/lab4
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core/labs/lab5
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core/labs/lab6
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core/labs/lab7
    ${CMAKE_CURRENT_SOURCE_DIR}/src/bridges
    ${CMAKE_CURRENT_SOURCE_DIR}/src/external
)

target_link_libraries(labsuite_qml
    PUBLIC
        Qt6::Core
        Qt6::Gui
        Qt6::Qml
        Qt6::Quick
        Qt6::QuickControls2
        Qt6::Charts
        Qt6::Concurrent
        Qt6::Widgets
        QuickQanava
        muparser::muparser
)

qt_add_executable(LabSuite
    src/main.cpp
)

target_link_libraries(LabSuite PRIVATE labsuite_qml Qt6::Widgets QuickQanavaplugin QuickQanavaplugin_init)
qt_import_qml_plugins(LabSuite)

set_target_properties(LabSuite PROPERTIES
    BUILD_RPATH "\$ORIGIN/modules/LabSuite;\$ORIGIN/modules"
)

if(Catch2_FOUND)
    enable_testing()
    add_executable(labsuite_core_tests
        tests/core/parser_service_test.cpp
        tests/core/validator_service_test.cpp
        tests/core/lab1_algo_test.cpp
        tests/core/lab2_algo_test.cpp
        tests/core/lab2_region_contour_algo_test.cpp
        tests/core/piecewise_algo_test.cpp
        tests/core/lab4_algo_test.cpp
        tests/core/radix_conversion_algo_test.cpp
        tests/core/lab7_algo_test.cpp
        src/core/parser/ParserService.cpp
        src/core/validation/ValidatorService.cpp
        src/core/labs/lab1/Lab1Algo.cpp
        src/core/labs/lab2/Lab2Algo.cpp
        src/core/labs/lab2/RegionContourAlgo.cpp
        src/core/labs/lab3/PiecewiseAlgo.cpp
        src/core/labs/lab4/HexWidthAlgo.cpp
        src/core/labs/lab4/FloatBitsAlgo.cpp
        src/core/labs/lab4/AsciiCategoryAlgo.cpp
        src/core/labs/lab4/RadixConversionAlgo.cpp
        src/core/labs/lab7/TextAlgo.cpp
    )
    target_include_directories(labsuite_core_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
    target_link_libraries(labsuite_core_tests
        PRIVATE
            Catch2::Catch2WithMain
            Qt6::Core
            Qt6::Qml
            muparser::muparser
    )
    include(Catch)
    catch_discover_tests(labsuite_core_tests)
endif()
