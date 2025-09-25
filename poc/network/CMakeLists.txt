cmake_minimum_required(VERSION 3.15)
project(NetworkApp LANGUAGES C CXX)

# Set the C++ standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_C_COMPILER gcc)

# Define source files
set(SOURCES_CLIENT client.cpp)
set(SOURCES_SERVER server.cpp)

# Add executables
add_executable(poc_network_client ${SOURCES_CLIENT} ${REFLECTCPP_SOURCES})
add_executable(poc_network_server ${SOURCES_SERVER} ${REFLECTCPP_SOURCES})

# Set directories for includes
target_include_directories(poc_network_client PRIVATE include)
target_include_directories(poc_network_server PRIVATE include)

# Link libraries to executables
target_link_libraries(poc_network_client PRIVATE reflectcpp asio::asio)
target_link_libraries(poc_network_server PRIVATE reflectcpp asio::asio)
