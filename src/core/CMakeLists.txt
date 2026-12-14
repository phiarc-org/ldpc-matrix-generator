add_library(LdpcMatrixGenerator_Core Encoder.cpp Decoder.cpp request/RecordRequest.cpp)
add_library(LdpcMatrixGenerator::Core ALIAS LdpcMatrixGenerator_Core)

target_include_directories(LdpcMatrixGenerator_Core
    PUBLIC
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${PROJECT_BINARY_DIR}/generated>
)

target_link_libraries(LdpcMatrixGenerator_Core
    PRIVATE
        spdlog::spdlog_header_only
        LdpcMatrixGenerator::Generate
)
