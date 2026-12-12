add_executable(p1_project_tests
        test.c
        ../src/simulation.c
)

target_include_directories(p1_project_tests PRIVATE
        ../include
)

target_link_libraries(p1_project_tests PRIVATE mtest)

discover_tests(p1_project_tests)
