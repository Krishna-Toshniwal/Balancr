cmake_minimum_required(VERSION 3.22)

project(MasteringChain VERSION 1.0.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# JUCE source tree. Override with: cmake -DJUCE_DIR=<path-to-JUCE>
set(JUCE_DIR "D:/vst-dev/JUCE" CACHE PATH "Path to the JUCE source tree")
if(NOT EXISTS "${JUCE_DIR}/CMakeLists.txt")
    message(FATAL_ERROR "JUCE not found at '${JUCE_DIR}'. Configure with -DJUCE_DIR=<path-to-JUCE>.")
endif()
add_subdirectory("${JUCE_DIR}" JUCE)

juce_add_plugin(MasteringChain
    COMPANY_NAME "MasteringLab"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
    PLUGIN_MANUFACTURER_CODE MLab
    PLUGIN_CODE MstC
    FORMATS VST3 Standalone
    PRODUCT_NAME "Mastering Chain"
)

juce_add_binary_data(MasteringChainAssets
    SOURCES
        Source/Assets/VarelaRound-Regular.ttf
)

target_sources(MasteringChain
    PRIVATE
        Source/PluginProcessor.cpp
        Source/PluginProcessor.h
        Source/PluginEditor.cpp
        Source/PluginEditor.h
        
        Source/DSP/MasterMeters.h
        Source/DSP/AudioPlayer.h
        Source/DSP/AudioPlayer.cpp
        Source/DSP/MasteringEQ.h
        Source/DSP/MasteringEQ.cpp
        Source/DSP/MultibandCompressor.h
        Source/DSP/MultibandCompressor.cpp
        Source/DSP/Saturator.h
        Source/DSP/Saturator.cpp
        Source/DSP/StereoImager.h
        Source/DSP/StereoImager.cpp
        Source/DSP/BrickwallLimiter.h
        Source/DSP/BrickwallLimiter.cpp
        Source/DSP/ColorBassResonator.h
        Source/DSP/ColorBassResonator.cpp

        Source/UI/CustomLookAndFeel.h
        Source/UI/CustomLookAndFeel.cpp
        Source/UI/PatchCableComponent.h
        Source/UI/PatchCableComponent.cpp
        Source/UI/ModuleCardComponent.h
        Source/UI/ModuleCardComponent.cpp
        Source/UI/ChainTabBarComponent.h
        Source/UI/ChainTabBarComponent.cpp
        Source/UI/NavWingButton.h
        Source/UI/NavWingButton.cpp
        Source/UI/TransportBarView.h
        Source/UI/TransportBarView.cpp
        Source/UI/EQModuleView.h
        Source/UI/EQModuleView.cpp
        Source/UI/MultibandCompView.h
        Source/UI/MultibandCompView.cpp
        Source/UI/SaturatorView.h
        Source/UI/SaturatorView.cpp
        Source/UI/StereoImagerView.h
        Source/UI/StereoImagerView.cpp
        Source/UI/LimiterView.h
        Source/UI/LimiterView.cpp
        Source/UI/ColorBassView.h
        Source/UI/ColorBassView.cpp
        Source/UI/SignalMapView.h
        Source/UI/SignalMapView.cpp
)

target_compile_definitions(MasteringChain
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(MasteringChain
    PRIVATE
        MasteringChainAssets
        juce::juce_audio_basics
        juce::juce_audio_devices
        juce::juce_audio_formats
        juce::juce_audio_processors
        juce::juce_audio_utils
        juce::juce_core
        juce::juce_data_structures
        juce::juce_dsp
        juce::juce_events
        juce::juce_graphics
        juce::juce_gui_basics
        juce::juce_gui_extra
    PUBLIC
        juce::juce_recommended_config_flags
        $<$<CONFIG:Release>:juce::juce_recommended_lto_flags>
        juce::juce_recommended_warning_flags
)

juce_add_console_app(MasteringChainTests
    PRODUCT_NAME "MasteringChainTests"
)

target_sources(MasteringChainTests
    PRIVATE
        Tests/DSPTests.cpp
        Source/PluginProcessor.cpp
        Source/PluginProcessor.h
        Source/PluginEditor.cpp
        Source/PluginEditor.h
        Source/DSP/MasteringEQ.cpp
        Source/DSP/MultibandCompressor.cpp
        Source/DSP/Saturator.cpp
        Source/DSP/StereoImager.cpp
        Source/DSP/ColorBassResonator.cpp
        Source/DSP/BrickwallLimiter.cpp
        Source/DSP/AudioPlayer.cpp
        Source/UI/CustomLookAndFeel.cpp
        Source/UI/PatchCableComponent.cpp
        Source/UI/ModuleCardComponent.cpp
        Source/UI/ChainTabBarComponent.cpp
        Source/UI/NavWingButton.cpp
        Source/UI/TransportBarView.cpp
        Source/UI/EQModuleView.cpp
        Source/UI/MultibandCompView.cpp
        Source/UI/SaturatorView.cpp
        Source/UI/StereoImagerView.cpp
        Source/UI/LimiterView.cpp
        Source/UI/ColorBassView.cpp
        Source/UI/SignalMapView.cpp
)

target_compile_definitions(MasteringChainTests
    PRIVATE
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
        JUCE_STANDALONE_APPLICATION=0
        JucePlugin_Name="Mastering Chain"
        JucePlugin_IsSynth=0
        JucePlugin_IsMidiEffect=0
        JucePlugin_ProducesMidiOutput=0
        JucePlugin_WantsMidiInput=1
)

target_link_libraries(MasteringChainTests
    PRIVATE
        MasteringChainAssets
        juce::juce_audio_basics
        juce::juce_audio_devices
        juce::juce_audio_formats
        juce::juce_audio_processors
        juce::juce_audio_utils
        juce::juce_core
        juce::juce_data_structures
        juce::juce_dsp
        juce::juce_events
        juce::juce_graphics
        juce::juce_gui_basics
        juce::juce_gui_extra
        juce::juce_recommended_config_flags
        juce::juce_recommended_warning_flags
)

include(CTest)
if(BUILD_TESTING)
    add_test(NAME DSPTests COMMAND $<TARGET_FILE:MasteringChainTests>)
endif()
