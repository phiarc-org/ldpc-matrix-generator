add_subdirectory(encode)

add_library(LdpcMatrixGenerator_Core Decoder.cpp RecordHeader.cpp)
add_library(LdpcMatrixGenerator::Core ALIAS LdpcMatrixGenerator_Core)

target_include_directories(LdpcMatrixGenerator_Core
    PUBLIC
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${PROJECT_BINARY_DIR}/generated>
)

target_link_libraries(LdpcMatrixGenerator_Core
    PUBLIC
        tomlplusplus::tomlplusplus
        LdpcMatrixGenerator::Core::Encode
        PhiARC::Version
    PRIVATE
        spdlog::spdlog_header_only
        LdpcMatrixGenerator::Matrix
)
