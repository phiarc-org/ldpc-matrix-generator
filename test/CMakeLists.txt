enable_testing()

add_executable(LdpcMatrixGenerator_Test
        unit/DenseMatrixTest.cpp
        unit/SparseMatrixTest.cpp
        unit/ToTannerMatrixTest.cpp
)

target_link_libraries(LdpcMatrixGenerator_Test
        PRIVATE
        GTest::gtest_main
        LdpcMatrixGenerator_Core
        LdpcMatrixGenerator_Matrix
)

include(GoogleTest)

gtest_discover_tests(LdpcMatrixGenerator_Test)
