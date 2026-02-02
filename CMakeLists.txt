cmake_minimum_required(VERSION 4.2.1)
project(IOInterface VERSION 1.0.0)
set(CMAKE_CXX_STANDARD 23)
set(LIB_DIR ${CMAKE_CURRENT_SOURCE_DIR}/libs)
include(cmake/cpm.cmake)

CPMAddPackage(
    NAME JUCE
    GITHUB_REPOSITORY juce-framework/JUCE
    GIT_TAG 8.0.12
    VERSION 8.0.12
    SOURCE_DIR ${LIB_DIR}/JUCE
)

if (MSVC)
    # Note: /W4 is often preferred over /Wall as /Wall can be extremely noisy
    add_compile_options(/W4 /WX) 
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Werror)
endif()

# Updated to create a standalone application instead of a plugin
set(PLUGIN_TARGET OFF)
set(STANDALONE_TARGET ON)

juce_add_gui_app(IOInterface
    VERSION 1.0.0
    COMPANY_NAME "MasterSound"
    PRODUCT_NAME "IOInterface"
    DESCRIPTION "IOInterface Audio Application"
)

juce_generate_juce_header(IOInterface)

target_sources(IOInterface
    PRIVATE
        source/Main.cpp
        source/PluginProcessor.cpp
        source/PluginProcessor.h
        source/PluginEditor.cpp
        source/PluginEditor.h)

target_compile_definitions(IOInterface
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0)

target_link_libraries(IOInterface
    PRIVATE
        juce::juce_audio_basics
        juce::juce_audio_devices
        juce::juce_audio_formats
        juce::juce_audio_plugin_client
        juce::juce_audio_processors
        juce::juce_audio_utils
        juce::juce_core
        juce::juce_dsp
        juce::juce_events
        juce::juce_graphics
        juce::juce_gui_basics
        juce::juce_gui_extra
        juce::juce_data_structures
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags)

# Optional: If you want to force the standalone to behave like a "custom" audio app
# (especially if you get errors about START_JUCE_APPLICATION)
target_compile_definitions(IOInterface PUBLIC
    JUCE_APPLICATION_NAME="IOInterface"
    # JUCE_USE_CUSTOM_PLUGIN_STANDALONE_APP=1   # Only if mixing plugin + standalone code
)