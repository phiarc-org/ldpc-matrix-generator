add_library(LdpcMatrixGenerator_Thread WorkerThread.cpp RecordThread.cpp SeedGeneratorThread.cpp)
add_library(LdpcMatrixGenerator::Thread ALIAS LdpcMatrixGenerator_Thread)

target_include_directories(LdpcMatrixGenerator_Thread
    PUBLIC
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${PROJECT_BINARY_DIR}/generated>
)

target_link_libraries(LdpcMatrixGenerator_Thread
    PUBLIC
        tomlplusplus::tomlplusplus
    PRIVATE
        spdlog::spdlog_header_only
        CtrlC::Notify
        LdpcMatrixGenerator::Matrix
        LdpcMatrixGenerator::Method
        LdpcMatrixGenerator::Core
)
