cmake_minimum_required(VERSION 3.16)
project(SolarSystemOpenGL VERSION 2.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Locate FreeGLUT (supports restored NuGet package or system installation)
set(FREEGLUT_NUGET_DIR "${CMAKE_SOURCE_DIR}/packages/freeglut.3.0.0.v140.1.0.2")

add_executable(SolarSystem
    src/main.cpp
)

target_include_directories(SolarSystem PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/third_party/stb
)

if(WIN32)
    if(EXISTS "${FREEGLUT_NUGET_DIR}/sources/GL/freeglut.h")
        target_include_directories(SolarSystem PRIVATE "${FREEGLUT_NUGET_DIR}/sources")
        if(MSVC)
            target_link_libraries(SolarSystem PRIVATE
                "${FREEGLUT_NUGET_DIR}/runtimes/win-x64/native/Release/freeglut.lib"
                opengl32
                glu32
            )
        else()
            target_link_libraries(SolarSystem PRIVATE
                "${FREEGLUT_NUGET_DIR}/runtimes/win-x64/native/Release/freeglut.dll"
                opengl32
                glu32
            )
        endif()
        add_custom_command(TARGET SolarSystem POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${FREEGLUT_NUGET_DIR}/runtimes/win-x64/native/Release/freeglut.dll"
                "$<TARGET_FILE_DIR:SolarSystem>/freeglut.dll"
            COMMENT "Copying freeglut.dll next to SolarSystem executable"
        )
    else()
        find_package(GLUT REQUIRED)
        find_package(OpenGL REQUIRED)
        target_include_directories(SolarSystem PRIVATE ${GLUT_INCLUDE_DIRS} ${OPENGL_INCLUDE_DIRS})
        target_link_libraries(SolarSystem PRIVATE ${GLUT_LIBRARIES} ${OPENGL_LIBRARIES})
    endif()
else()
    find_package(GLUT REQUIRED)
    find_package(OpenGL REQUIRED)
    target_include_directories(SolarSystem PRIVATE ${GLUT_INCLUDE_DIRS} ${OPENGL_INCLUDE_DIRS})
    target_link_libraries(SolarSystem PRIVATE ${GLUT_LIBRARIES} ${OPENGL_LIBRARIES} m)
endif()

# Copy texture assets next to binary for out-of-the-box execution
if(EXISTS "${CMAKE_SOURCE_DIR}/assets")
    add_custom_command(TARGET SolarSystem POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_SOURCE_DIR}/assets"
            "$<TARGET_FILE_DIR:SolarSystem>/assets"
        COMMENT "Copying assets/ to build output directory"
    )
endif()

# Optional Procedural Texture Generator tool
add_executable(generate_textures tools/generate_textures.cpp)
target_include_directories(generate_textures PRIVATE ${CMAKE_SOURCE_DIR}/src)

# Unit Tests (CTest)
enable_testing()
add_executable(test_solar_math tests/test_solar_math.cpp)
target_include_directories(test_solar_math PRIVATE ${CMAKE_SOURCE_DIR}/src)
add_test(NAME SolarMathUnitTests COMMAND test_solar_math)
