# cmake_minimum_required(VERSION 3.16)
# project(PacketAnalyzer VERSION 1.0)

# set(CMAKE_CXX_STANDARD 17)
# set(CMAKE_CXX_STANDARD_REQUIRED ON)
# set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# # Source files
# set(SOURCES
#     src/main.cpp
#     src/pcap_reader.cpp
#     src/packet_parser.cpp
# )

# # Header files location
# include_directories(${CMAKE_SOURCE_DIR}/include)

# # Create the executable
# add_executable(packet_analyzer ${SOURCES})

# # For macOS, we might need to link against system libraries later
# if(APPLE)
#     # Add any macOS-specific settings here
# endif()


cmake_minimum_required(VERSION 3.16)
# project(Packet_analyzer-main VERSION 1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Source files for the simple packet parser
set(SOURCES
    src/main.cpp
    src/pcap_reader.cpp
    src/packet_parser.cpp
)

# Source files for the multi-threaded DPI engine
set(MT_SOURCES
    src/dpi_mt.cpp
    src/pcap_reader.cpp
    src/packet_parser.cpp
    src/sni_extractor.cpp
    src/types.cpp
)

# Header files location
include_directories(${CMAKE_SOURCE_DIR}/include)

# Create executables
add_executable(packet_analyzer ${SOURCES})
add_executable(packet_analyzer_mt ${MT_SOURCES})

# Link threading library
find_package(Threads REQUIRED)
target_link_libraries(packet_analyzer PRIVATE Threads::Threads)
target_link_libraries(packet_analyzer_mt PRIVATE Threads::Threads)

# For macOS, we might need to link against system libraries later
if(APPLE)
    # Add any macOS-specific settings here
endif()