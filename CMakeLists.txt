cmake_minimum_required(VERSION 3.20...4.1)
project(GM) # Game Manager
add_compile_options(-fdiagnostics-color=always)

set(CMAKE_CXX_STANDARD 23)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets OpenGLWidgets)
find_package(Boost REQUIRED COMPONENTS locale)

# ソースファイル
file(GLOB SOURCES src/*.cpp)

add_executable(${PROJECT_NAME} ${SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE "C:/msys64/mingw64/include/qt6")

# ライブラリをリンク
target_link_libraries(${PROJECT_NAME} PRIVATE
	Qt6Core
	Qt6Gui
	Qt6Widgets
	Boost::locale
)
