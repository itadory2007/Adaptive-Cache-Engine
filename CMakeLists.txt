cmake_minimum_required(VERSION 3.16)

project(AdaptiveCacheEngine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(cache_engine
    main.cpp

    # Cache
    Cache/src/Cache.cpp
    Cache/src/CachePolicy.cpp
    Cache/src/CacheSats.cpp
    Cache/src/DoublyLinkedList.cpp
    Cache/src/FIFO.cpp
    Cache/src/LRU.cpp

    # Adaptive
    Adaptive/src/RollingWindow.cpp
    Adaptive/src/ShadowCache.cpp
    Adaptive/src/AdaptivePolicy.cpp

    # Workload
    Workload/src/RequestGenerator.cpp
    Workload/src/ChangingHotSet.cpp
    Workload/src/RepeatedHotSet.cpp
    Workload/src/SequentialScan.cpp
    Workload/src/WorkloadRunner.cpp
    Workload/src/WorkloadSession.cpp
    Workload/src/WorkloadFile.cpp

    # CLI
    CLI/src/CommandHandler.cpp
)

target_include_directories(cache_engine PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/Cache/headers
    ${CMAKE_CURRENT_SOURCE_DIR}/Adaptive/headers
    ${CMAKE_CURRENT_SOURCE_DIR}/Workload/headers
    ${CMAKE_CURRENT_SOURCE_DIR}/Common
    ${CMAKE_CURRENT_SOURCE_DIR}/CLI/headers
)