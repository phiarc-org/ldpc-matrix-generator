add_library(LdpcMatrixGenerator_Util Queue.cpp AdjacencyList.cpp)
add_library(LdpcMatrixGenerator::Util ALIAS LdpcMatrixGenerator_Util)

target_include_directories(LdpcMatrixGenerator_Util
    PUBLIC
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${PROJECT_BINARY_DIR}/generated>
)
