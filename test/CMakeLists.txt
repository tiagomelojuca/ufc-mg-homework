add_executable(${PROJECT_NAME}_smoke SmokeTest.cpp)
target_link_libraries(${PROJECT_NAME}_smoke PRIVATE ${PROJECT_NAME}_application)
add_test(NAME smoke COMMAND ${PROJECT_NAME}_smoke)

add_executable(${PROJECT_NAME}_euler EulerTest.cpp)
target_link_libraries(${PROJECT_NAME}_euler PRIVATE ${PROJECT_NAME}_application)
add_test(NAME euler COMMAND ${PROJECT_NAME}_euler)

add_executable(${PROJECT_NAME}_primitivas PrimitivasTest.cpp)
target_link_libraries(${PROJECT_NAME}_primitivas PRIVATE ${PROJECT_NAME}_application)
add_test(NAME primitivas COMMAND ${PROJECT_NAME}_primitivas)

add_executable(${PROJECT_NAME}_adjacencia AdjacenciaTest.cpp)
target_link_libraries(${PROJECT_NAME}_adjacencia PRIVATE ${PROJECT_NAME}_application)
add_test(NAME adjacencia COMMAND ${PROJECT_NAME}_adjacencia)

add_executable(${PROJECT_NAME}_geometricos GeometricosTest.cpp)
target_link_libraries(${PROJECT_NAME}_geometricos PRIVATE ${PROJECT_NAME}_application)
add_test(NAME geometricos COMMAND ${PROJECT_NAME}_geometricos)

add_executable(${PROJECT_NAME}_bezier BezierTest.cpp)
target_link_libraries(${PROJECT_NAME}_bezier PRIVATE ${PROJECT_NAME}_application)
add_test(NAME bezier COMMAND ${PROJECT_NAME}_bezier)

# D e M sem OpenGL: construção da cena, câmera e consulta de adjacência
add_executable(${PROJECT_NAME}_cena CenaTest.cpp
    ${CMAKE_SOURCE_DIR}/src/UI/ConstrutorCena.cpp
    ${CMAKE_SOURCE_DIR}/src/UI/Camera.cpp)
target_link_libraries(${PROJECT_NAME}_cena PRIVATE ${PROJECT_NAME}_application)
add_test(NAME cena COMMAND ${PROJECT_NAME}_cena)