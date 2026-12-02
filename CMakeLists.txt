cmake_minimum_required(VERSION 3.24)
project(caramel_prompts VERSION 0.1.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Caramel CONFIG REQUIRED)

# Header-only library
add_library(caramel_prompts INTERFACE)
target_include_directories(caramel_prompts INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)
target_link_libraries(caramel_prompts INTERFACE Caramel::caramel)
add_library(Caramel::prompts ALIAS caramel_prompts)

# Tests
include(CTest)
if(BUILD_TESTING)
  enable_testing()
  add_executable(prompts_unit tests/prompts.cpp)
  target_link_libraries(prompts_unit PRIVATE caramel_prompts)
  target_compile_options(prompts_unit PRIVATE -Wall -Wextra)
  add_test(NAME prompts_unit COMMAND prompts_unit)
endif()

# Install
install(TARGETS caramel_prompts EXPORT CaramelPromptsTargets)
install(DIRECTORY include/ DESTINATION include)
install(EXPORT CaramelPromptsTargets
  NAMESPACE Caramel::
  DESTINATION lib/cmake/CaramelPrompts)
