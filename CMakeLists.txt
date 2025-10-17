cmake_minimum_required(VERSION 3.20)
project(aletheia LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Options
option(ALETHEIA_USE_FMT "Use bundled fmt-like tiny print" OFF)

# Dependencies (header-only, keep it light)
include(FetchContent)
# nlohmann/json
FetchContent_Declare(
  nlohmann_json
  GIT_REPOSITORY https://github.com/nlohmann/json.git
  GIT_TAG v3.11.3
)
FetchContent_MakeAvailable(nlohmann_json)

add_library(aletheia
    src/logger.cpp
    src/config.cpp
    src/runtime.cpp
    src/llm_dummy.cpp
    src/retriever_dummy.cpp
    src/plugin_echo.cpp
)
target_include_directories(aletheia PUBLIC include)
target_link_libraries(aletheia PUBLIC nlohmann_json::nlohmann_json)

add_executable(aletheia_cli src/main.cpp)
target_link_libraries(aletheia_cli PRIVATE aletheia)

# install (optional)
install(TARGETS aletheia_cli RUNTIME DESTINATION bin)
