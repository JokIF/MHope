file(GLOB SOURCES "*.cpp")

add_executable(MHopeTests ${SOURCES})

target_compile_options(MHopeTests PRIVATE "/Zc:preprocessor")
target_link_libraries(MHopeTests PRIVATE MHopeLib gtest_main)

add_test(NAME MHopeTests COMMAND MHopeTests)