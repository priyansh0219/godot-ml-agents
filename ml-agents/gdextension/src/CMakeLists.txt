# SPDX-License-Identifier: Unlicense

target_sources( ${PROJECT_NAME}
    PRIVATE
    action_buffers.cpp
    action_buffers.h
    vector_sensor.cpp
    vector_sensor.h
    mlagent.cpp
    mlagent.h
    mlagents_manager.cpp
    mlagents_manager.h
    register_types.cpp
    register_types.h
)

target_include_directories( ${PROJECT_NAME}
    PRIVATE
        "src"
)


