add_executable(${PROJECT_NAME}_smoke SmokeTest.cpp)
target_link_libraries(${PROJECT_NAME}_smoke PRIVATE ${PROJECT_NAME}_application)
add_test(NAME smoke COMMAND ${PROJECT_NAME}_smoke)
