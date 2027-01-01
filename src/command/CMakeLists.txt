add_executable(LdpcMatrixCommand Command.cpp HeaderParser.cpp SeedReader.cpp commands/Replay.cpp commands/List.cpp commands/Head.cpp commands/Analyze.cpp commands/Export.cpp)
target_compile_features(LdpcMatrixCommand PRIVATE cxx_std_23)

target_include_directories(LdpcMatrixCommand
    PRIVATE
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${PROJECT_BINARY_DIR}/generated>
)

target_link_libraries(LdpcMatrixCommand
    PRIVATE
        CLI11::CLI11
        tomlplusplus::tomlplusplus
        LdpcMatrixGenerator::Matrix
        LdpcMatrixGenerator::Method
        LdpcMatrixGenerator::Core
        LdpcMatrixGenerator::Util
)
