add_library(LdpcMatrixGenerator_Method GenerateMethod.cpp GenerateMethodType.cpp methods/LowerTriangularOnlyRandom.cpp)
add_library(LdpcMatrixGenerator::Method ALIAS LdpcMatrixGenerator_Method)

target_include_directories(LdpcMatrixGenerator_Method
    PUBLIC
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${PROJECT_BINARY_DIR}/generated>
)

target_link_libraries(LdpcMatrixGenerator_Method
    PUBLIC
        tomlplusplus::tomlplusplus
        LdpcMatrixGenerator::Matrix
        LdpcMatrixGenerator::Util
        LdpcMatrixGenerator::Common
)
