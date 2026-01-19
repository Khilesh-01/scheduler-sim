cmake_minimum_required(VERSION 3.10)
project(ProcessSchedulerCpp LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(BUILD_GUI "Build Qt GUI" ON)

add_library(scheduler_lib
    src/Burst.cpp
    src/Process.cpp
    src/Simulator.cpp
    src/ExponentialAveraging.cpp
)

target_include_directories(scheduler_lib PUBLIC include)

if(BUILD_GUI)

    find_package(Qt5 COMPONENTS Widgets Charts REQUIRED)
    add_executable(scheduler_gui
        src/main_gui.cpp
        src/gui/GanttWidget.cpp
        src/gui/ResultsTableWidget.cpp
        src/gui/ResultsChartWidget.cpp
        src/gui/SimulatorWidget.cpp
        src/gui/ExperimentsWidget.cpp
    )
    target_link_libraries(scheduler_gui PRIVATE Qt5::Widgets Qt5::Charts scheduler_lib)
    add_executable(compare src/compare.cpp)
    target_link_libraries(compare PRIVATE scheduler_lib)
    add_executable(experiment_runner src/experiment_runner.cpp)
    target_link_libraries(experiment_runner PRIVATE scheduler_lib)


endif()

add_executable(scheduler_console src/main_console.cpp)
find_package(nlohmann_json CONFIG REQUIRED)
target_link_libraries(scheduler_console PRIVATE nlohmann_json::nlohmann_json scheduler_lib)

add_executable(scheduler_cli src/main_console.cpp)
find_package(nlohmann_json CONFIG REQUIRED)
target_link_libraries(scheduler_cli PRIVATE nlohmann_json::nlohmann_json scheduler_lib)

install(TARGETS scheduler_console DESTINATION bin)
if(BUILD_GUI)
    install(TARGETS scheduler_gui DESTINATION bin)
endif()
