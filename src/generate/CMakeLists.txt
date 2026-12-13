add_library(LdpcMatrixGenerator_Generate Matrix.cpp GeneratorManagerThread.cpp method/LowerTriangular.cpp)
add_library(LdpcMatrixGenerator::Generate ALIAS LdpcMatrixGenerator_Generate)

target_include_directories(LdpcMatrixGenerator_Generate
        PUBLIC
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${PROJECT_BINARY_DIR}/generated>
)

target_link_libraries(LdpcMatrixGenerator_Generate
    PRIVATE
        spdlog::spdlog_header_only
        LdpcMatrixGenerator::Util
)
