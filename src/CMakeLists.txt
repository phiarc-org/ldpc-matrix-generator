add_executable(LdpcMatrixGenerator Main.cpp)
target_compile_features(LdpcMatrixGenerator PRIVATE cxx_std_23)

target_include_directories(LdpcMatrixGenerator
    PUBLIC
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${PROJECT_BINARY_DIR}/generated>
)

target_link_libraries(LdpcMatrixGenerator
    PRIVATE
        spdlog::spdlog_header_only
        CtrlC::Exit
        CtrlC::Notify
        LdpcMatrixGenerator::Matrix
        LdpcMatrixGenerator::Util
        LdpcMatrixGenerator::Thread
        LdpcMatrixGenerator::Common
        LdpcMatrixGenerator::Core
)

add_subdirectory(matrix)
add_subdirectory(util)
add_subdirectory(method)
add_subdirectory(thread)
add_subdirectory(common)
add_subdirectory(core)

add_subdirectory(command)
