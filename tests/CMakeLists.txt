if(UNIX)
    find_package(Threads REQUIRED)

    add_executable(pty_process_tests
        ptyProcessTests.cpp
        "${PROJECT_SOURCE_DIR}/src/gui/panels/terminal/ptyProcess.cpp"
    )
    target_include_directories(pty_process_tests PRIVATE
        "${PROJECT_SOURCE_DIR}/src/gui/panels/terminal"
    )
    target_compile_features(pty_process_tests PRIVATE cxx_std_20)
    target_link_libraries(pty_process_tests PRIVATE Threads::Threads)
    if(NOT APPLE)
        target_link_libraries(pty_process_tests PRIVATE util)
    endif()

    add_test(NAME pty_process_tests COMMAND pty_process_tests)
endif()
