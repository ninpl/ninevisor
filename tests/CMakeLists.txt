# Tests for Nine Visor
# This CMakeLists.txt should be included by the parent project

# Find Qt Test component and other dependencies
find_package(Qt${QT_VERSION_MAJOR} COMPONENTS Core Gui Network Widgets Svg Test REQUIRED)

# Get the same source files as the main project
set(TEST_SOURCES
    tst_gestoraccionestests.cpp
    ../src/ventanaprincipal.cpp
    ../src/abrircon.cpp
    ../src/vistagrafica.cpp
    ../src/dialogoopciones.cpp
    ../src/aplicacion.cpp
    ../src/dialogoacercade.cpp
    ../src/dialogorenombrar.cpp
    ../src/dialogobienvenida.cpp
    ../src/dialogoinformacion.cpp
    ../src/nucleoimagen.cpp
    ../src/dialogoatajos.cpp
    ../src/gestoracciones.cpp
    ../src/gestorconfiguracion.cpp
    ../src/gestoratajos.cpp
)

# Add platform-specific sources
if(WIN32)
    if(NOT NO_WIN32)
        list(APPEND TEST_SOURCES ../src/funcioneswindows.cpp)
    endif()
elseif(APPLE)
    if(NOT NO_COCOA)
        list(APPEND TEST_SOURCES ../src/funcionescocoa.mm)
    endif()
elseif(UNIX AND NOT APPLE)
    if(NOT NO_X11)
        list(APPEND TEST_SOURCES ../src/funcioneslinuxx11.cpp)
    endif()
endif()

# Add updatechecker if enabled
if(NOT NINEVISOR_DISABLE_ONLINE_VERSION_CHECK)
    list(APPEND TEST_SOURCES ../src/verificadoractualizaciones.cpp)
endif()

# Test executable
add_executable(pruebasgestoracciones ${TEST_SOURCES})

# Add include directory for source headers
target_include_directories(pruebasgestoracciones PRIVATE ../src)

# Add Qt resources
set(TEST_RESOURCES ../resources/resources.qrc)
target_sources(pruebasgestoracciones PRIVATE ${TEST_RESOURCES})

# Link to Qt libraries
target_link_libraries(pruebasgestoracciones PRIVATE
    Qt${QT_VERSION_MAJOR}::Core 
    Qt${QT_VERSION_MAJOR}::Gui 
    Qt${QT_VERSION_MAJOR}::Network 
    Qt${QT_VERSION_MAJOR}::Widgets 
    Qt${QT_VERSION_MAJOR}::Svg 
    Qt${QT_VERSION_MAJOR}::Test
)

# Platform-specific libraries
if(WIN32 AND NOT NO_WIN32)
    target_compile_definitions(pruebasgestoracciones PRIVATE WIN32_LOADED)
elseif(APPLE AND NOT NO_COCOA)
    target_compile_definitions(pruebasgestoracciones PRIVATE COCOA_LOADED)
endif()

if(PLATFORM_SPECIFIC_LIBS)
    target_link_libraries(pruebasgestoracciones PRIVATE ${PLATFORM_SPECIFIC_LIBS})
endif()

# Add compile definitions
target_compile_definitions(pruebasgestoracciones PRIVATE
    "VERSION=${PROJECT_VERSION}"
    QT_DEPRECATED_WARNINGS
    QT_NO_FOREACH
)

if(NOT NINEVISOR_DISABLE_ONLINE_VERSION_CHECK)
    target_compile_definitions(pruebasgestoracciones PRIVATE NINEVISOR_DISABLE_ONLINE_VERSION_CHECK)
endif()

# Add the test
add_test(NAME PruebasGestorAcciones COMMAND pruebasgestoracciones)
