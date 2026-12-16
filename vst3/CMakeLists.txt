cmake_minimum_required(VERSION 3.22)

project(GLOD VERSION 1.0.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Automatically download JUCE 8 from GitHub (no manual SDK install needed)
include(FetchContent)
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG        8.0.4
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(JUCE)

juce_add_plugin(GLOD
    COMPANY_NAME "GLOD Audio"
    BUNDLE_ID "com.glodaudio.glod"
    PLUGIN_MANUFACTURER_CODE Glod
    PLUGIN_CODE Gld1
    FORMATS VST3
    PRODUCT_NAME "GLOD"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
    VST3_CATEGORIES "Fx" "Delay" "Distortion" "Modulation"
)

target_sources(GLOD
    PRIVATE
        Source/PluginProcessor.cpp
        Source/PluginEditor.cpp
)

target_compile_definitions(GLOD
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
        JUCE_DISPLAY_SPLASH_SCREEN=0
)

target_link_libraries(GLOD
    PRIVATE
        juce::juce_audio_utils
        juce::juce_dsp
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)

# Exercise the real JUCE editor without a DAW.
add_executable(PanelSnapshot EXCLUDE_FROM_ALL Source/PanelSnapshot.cpp)
target_include_directories(PanelSnapshot PRIVATE $<TARGET_PROPERTY:GLOD,INCLUDE_DIRECTORIES>)
target_compile_definitions(PanelSnapshot PRIVATE JUCE_GLOBAL_MODULE_SETTINGS_INCLUDED=1)
target_link_libraries(PanelSnapshot PRIVATE GLOD)
