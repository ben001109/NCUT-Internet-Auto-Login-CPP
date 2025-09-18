cmake_minimum_required(VERSION 3.20)

project(NCUTAutoLoginQt LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 COMPONENTS Widgets Network REQUIRED QUIET)
if (NOT Qt6_FOUND)
  find_package(Qt5 COMPONENTS Widgets Network REQUIRED)
  set(QT_PREFIX Qt5)
else()
  set(QT_PREFIX Qt6)
endif()

set(SRC
  src/main.cpp
  src/MainWindow.cpp
  src/Monitor.cpp
  src/Network.cpp
  src/Logger.cpp
  src/Config.cpp
)

if (WIN32)
  list(APPEND SRC src/CryptoWin.cpp)
  list(APPEND SRC src/ServiceWin.cpp)
endif()

add_executable(NCUTAutoLoginQt WIN32 ${SRC})
if (WIN32)
  target_sources(NCUTAutoLoginQt PRIVATE src/app.manifest)
  # Add an RC file to embed the manifest
  set(APP_RC ${CMAKE_CURRENT_SOURCE_DIR}/src/app.rc)
  file(WRITE ${APP_RC} "#include <winuser.h>\n\nCREATEPROCESS_MANIFEST_RESOURCE_ID RT_MANIFEST \"app.manifest\"\n")
  target_sources(NCUTAutoLoginQt PRIVATE ${APP_RC})
endif()

target_include_directories(NCUTAutoLoginQt PRIVATE src)

target_link_libraries(NCUTAutoLoginQt PRIVATE
  ${QT_PREFIX}::Widgets
  ${QT_PREFIX}::Network
)

if (WIN32)
  target_link_libraries(NCUTAutoLoginQt PRIVATE crypt32)
endif()

install(TARGETS NCUTAutoLoginQt RUNTIME DESTINATION bin)
