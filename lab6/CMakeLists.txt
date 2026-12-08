cmake_minimum_required(VERSION 4.3)
project(lab6)

set(CMAKE_CXX_STANDARD 20)

add_executable(lab6 main.cpp
        exercise1/config/ConfigEntry.cpp
        exercise1/config/ConfigEntry.h
        exercise1/samples/CSamples.cpp
        exercise1/samples/CSamples.h
        exercise1/sink/OutputSink.cpp
        exercise1/sink/OutputSink.h
        exercise1/sink/MemorySink.cpp
        exercise1/sink/MemorySink.h
        exercise1/sink/ConsoleSink.cpp
        exercise1/sink/ConsoleSink.h
        exercise1/check/Check.cpp
        exercise1/check/Check.h
        exercise1/check/TimeCheck.cpp
        exercise1/check/TimeCheck.h
        exercise1/check/LoggedCheck.cpp
        exercise1/check/LoggedCheck.h
        exercise1/check/HttpStatusCheck.cpp
        exercise1/check/HttpStatusCheck.h
        exercise1/counter/Counter.cpp
        exercise1/counter/Counter.h
        exercise1/check/CheckSuite.cpp
        exercise1/check/CheckSuite.h
)