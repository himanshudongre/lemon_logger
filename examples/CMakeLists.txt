add_executable(hello_logging hello_logging.cpp)
target_link_libraries(hello_logging PRIVATE llf_core)

add_executable(breadcrumbs_demo breadcrumbs_demo.cpp)
target_link_libraries(breadcrumbs_demo PRIVATE llf_core)

if(LLF_ENABLE_CRASH)
    add_executable(crash_demo crash_demo.cpp)
    target_link_libraries(crash_demo PRIVATE llf_core)
endif()


