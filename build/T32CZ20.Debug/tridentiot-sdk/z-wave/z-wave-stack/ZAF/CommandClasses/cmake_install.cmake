# Install script for directory: /trident-container-root-directory/tridentiot-sdk/z-wave/z-wave-stack/ZAF/CommandClasses

# Set the install prefix
if(NOT DEFINED CMAKE_INSTALL_PREFIX)
  set(CMAKE_INSTALL_PREFIX "/usr/local")
endif()
string(REGEX REPLACE "/$" "" CMAKE_INSTALL_PREFIX "${CMAKE_INSTALL_PREFIX}")

# Set the install configuration name.
if(NOT DEFINED CMAKE_INSTALL_CONFIG_NAME)
  if(BUILD_TYPE)
    string(REGEX REPLACE "^[^A-Za-z0-9_]+" ""
           CMAKE_INSTALL_CONFIG_NAME "${BUILD_TYPE}")
  else()
    set(CMAKE_INSTALL_CONFIG_NAME "Debug")
  endif()
  message(STATUS "Install configuration: \"${CMAKE_INSTALL_CONFIG_NAME}\"")
endif()

# Set the component getting installed.
if(NOT CMAKE_INSTALL_COMPONENT)
  if(COMPONENT)
    message(STATUS "Install component: \"${COMPONENT}\"")
    set(CMAKE_INSTALL_COMPONENT "${COMPONENT}")
  else()
    set(CMAKE_INSTALL_COMPONENT)
  endif()
endif()

# Is this installation the result of a crosscompile?
if(NOT DEFINED CMAKE_CROSSCOMPILING)
  set(CMAKE_CROSSCOMPILING "TRUE")
endif()

# Set default install directory permissions.
if(NOT DEFINED CMAKE_OBJDUMP)
  set(CMAKE_OBJDUMP "/usr/bin/arm-none-eabi-objdump")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/trident-container-root-directory/build/T32CZ20.Debug/tridentiot-sdk/z-wave/z-wave-stack/ZAF/CommandClasses/Association/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/trident-container-root-directory/build/T32CZ20.Debug/tridentiot-sdk/z-wave/z-wave-stack/ZAF/CommandClasses/Basic/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/trident-container-root-directory/build/T32CZ20.Debug/tridentiot-sdk/z-wave/z-wave-stack/ZAF/CommandClasses/Battery/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/trident-container-root-directory/build/T32CZ20.Debug/tridentiot-sdk/z-wave/z-wave-stack/ZAF/CommandClasses/BinarySwitch/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/trident-container-root-directory/build/T32CZ20.Debug/tridentiot-sdk/z-wave/z-wave-stack/ZAF/CommandClasses/CentralScene/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/trident-container-root-directory/build/T32CZ20.Debug/tridentiot-sdk/z-wave/z-wave-stack/ZAF/CommandClasses/ColorSwitch/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/trident-container-root-directory/build/T32CZ20.Debug/tridentiot-sdk/z-wave/z-wave-stack/ZAF/CommandClasses/Common/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/trident-container-root-directory/build/T32CZ20.Debug/tridentiot-sdk/z-wave/z-wave-stack/ZAF/CommandClasses/Configuration/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/trident-container-root-directory/build/T32CZ20.Debug/tridentiot-sdk/z-wave/z-wave-stack/ZAF/CommandClasses/DeviceResetLocally/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/trident-container-root-directory/build/T32CZ20.Debug/tridentiot-sdk/z-wave/z-wave-stack/ZAF/CommandClasses/DoorLock/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/trident-container-root-directory/build/T32CZ20.Debug/tridentiot-sdk/z-wave/z-wave-stack/ZAF/CommandClasses/FirmwareUpdate/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/trident-container-root-directory/build/T32CZ20.Debug/tridentiot-sdk/z-wave/z-wave-stack/ZAF/CommandClasses/Indicator/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/trident-container-root-directory/build/T32CZ20.Debug/tridentiot-sdk/z-wave/z-wave-stack/ZAF/CommandClasses/ManufacturerSpecific/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/trident-container-root-directory/build/T32CZ20.Debug/tridentiot-sdk/z-wave/z-wave-stack/ZAF/CommandClasses/MultiChan/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/trident-container-root-directory/build/T32CZ20.Debug/tridentiot-sdk/z-wave/z-wave-stack/ZAF/CommandClasses/MultilevelSensor/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/trident-container-root-directory/build/T32CZ20.Debug/tridentiot-sdk/z-wave/z-wave-stack/ZAF/CommandClasses/MultilevelSwitch/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/trident-container-root-directory/build/T32CZ20.Debug/tridentiot-sdk/z-wave/z-wave-stack/ZAF/CommandClasses/Notification/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/trident-container-root-directory/build/T32CZ20.Debug/tridentiot-sdk/z-wave/z-wave-stack/ZAF/CommandClasses/PowerLevel/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/trident-container-root-directory/build/T32CZ20.Debug/tridentiot-sdk/z-wave/z-wave-stack/ZAF/CommandClasses/RemoteCLI/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/trident-container-root-directory/build/T32CZ20.Debug/tridentiot-sdk/z-wave/z-wave-stack/ZAF/CommandClasses/Security/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/trident-container-root-directory/build/T32CZ20.Debug/tridentiot-sdk/z-wave/z-wave-stack/ZAF/CommandClasses/Supervision/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/trident-container-root-directory/build/T32CZ20.Debug/tridentiot-sdk/z-wave/z-wave-stack/ZAF/CommandClasses/UserCode/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/trident-container-root-directory/build/T32CZ20.Debug/tridentiot-sdk/z-wave/z-wave-stack/ZAF/CommandClasses/UserCredential/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/trident-container-root-directory/build/T32CZ20.Debug/tridentiot-sdk/z-wave/z-wave-stack/ZAF/CommandClasses/Version/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/trident-container-root-directory/build/T32CZ20.Debug/tridentiot-sdk/z-wave/z-wave-stack/ZAF/CommandClasses/WakeUp/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/trident-container-root-directory/build/T32CZ20.Debug/tridentiot-sdk/z-wave/z-wave-stack/ZAF/CommandClasses/ZWavePlusInfo/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/trident-container-root-directory/build/T32CZ20.Debug/tridentiot-sdk/z-wave/z-wave-stack/ZAF/CommandClasses/generic/cmake_install.cmake")
endif()

