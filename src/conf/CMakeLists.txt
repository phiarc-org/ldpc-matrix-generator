add_library(LdpcMatrixGenerator_Conf Config.cpp)
add_library(LdpcMatrixGenerator::Conf ALIAS LdpcMatrixGenerator_Conf)

target_include_directories(LdpcMatrixGenerator_Conf
        PUBLIC
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${PROJECT_BINARY_DIR}/generated>
)

target_link_libraries(LdpcMatrixGenerator_Conf
    PRIVATE
        spdlog::spdlog_header_only
        tomlplusplus::tomlplusplus
)
