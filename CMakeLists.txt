cmake_minimum_required(VERSION 2.6)

include_directories("include")
add_library(StepperMotor "src/StepperMotor.cpp")
add_executable(Test "test/Test.cpp")
target_link_libraries(Test StepperMotor wiringPi)
