# ===== Day 1: Project setup - CMake skeleton and C++17 standard =====
cmake_minimum_required(VERSION 3.20)
project(customer_promise_risk_engine LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ===== Day 30: Build wiring - PostgreSQL (libpqxx) and other dependencies, executable and linking =====
find_package(PkgConfig REQUIRED)
pkg_check_modules(LIBPQXX REQUIRED IMPORTED_TARGET libpqxx)
find_package(cpr REQUIRED)
find_package(nlohmann_json REQUIRED)

add_executable(promise-risk-engine
    src/main.cpp
    src/promise.cpp
    src/postgres_store.cpp
    src/salesforce.cpp
    src/risk_engine.cpp
    src/promise_validator.cpp
    src/report.cpp)
target_include_directories(promise-risk-engine PRIVATE include)
target_link_libraries(promise-risk-engine PRIVATE
    PkgConfig::LIBPQXX
    cpr::cpr
    nlohmann_json::nlohmann_json)
