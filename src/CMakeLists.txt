add_library(factory_lib STATIC
        Event.cpp
        EventImplementations.cpp
        Logger.cpp
        Workshop.cpp
)

target_include_directories(factory_lib
        PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/../include
        PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)
