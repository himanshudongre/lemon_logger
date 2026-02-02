add_executable(llog-server server/main.cpp)
target_link_libraries(llog-server PRIVATE) # fs is part of C++17 standard lib usually
