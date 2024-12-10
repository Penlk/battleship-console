add_executable(${PROJECT_NAME} main.cpp main.h)

target_link_libraries(${PROJECT_NAME} PRIVATE LibFunc)

target_include_directories(${PROJECT_NAME} PUBLIC ${PROJECT_SOURCE_DIR})