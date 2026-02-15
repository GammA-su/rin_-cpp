find_package(Qt6 REQUIRED COMPONENTS Test)

qt_add_executable(test_filesystem_reader
    test_filesystem_reader.cpp
    ../src/io/FileSystemReader.cpp
)
target_include_directories(test_filesystem_reader PRIVATE ../src)
target_link_libraries(test_filesystem_reader PRIVATE Qt6::Core Qt6::Test)
add_test(NAME filesystem_reader COMMAND test_filesystem_reader)
