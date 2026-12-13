add_library(LdpcMatrixGenerator_Tester Encoder.cpp Decoder.cpp RecordRequest.cpp)
add_library(LdpcMatrixGenerator::Tester ALIAS LdpcMatrixGenerator_Tester)

target_include_directories(LdpcMatrixGenerator_Tester
    PUBLIC
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${PROJECT_BINARY_DIR}/generated>
)

target_link_libraries(LdpcMatrixGenerator_Tester
    PRIVATE
        spdlog::spdlog_header_only
        LdpcMatrixGenerator::Generate
)
