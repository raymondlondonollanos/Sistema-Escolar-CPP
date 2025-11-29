cmake_minimum_required(VERSION 3.15)
project(SistemaEscolar CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Drogon CONFIG REQUIRED)

add_executable(escuela_app
    main.cpp
    controllers/AuthController.h
    controllers/AuthController.cpp
    controllers/AdminController.h
    controllers/AdminController.cpp
	controllers/ExamController.h    # <--- NUEVO
    controllers/ExamController.cpp
)

target_link_libraries(escuela_app PRIVATE Drogon::Drogon)