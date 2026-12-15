cmake_minimum_required(VERSION 3.16)

project(NineVisor VERSION 7.0 LANGUAGES CXX)

# Compilación opcional de pruebas.
option(BUILD_TESTS "Compilar las pruebas" OFF)
if(BUILD_TESTS)
    enable_testing()
endif()

# Generar compile_commands.json para clang-tidy y otras herramientas.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Configurar el tipo de ejecutable según la plataforma.
if(WIN32)
    set(EXECUTABLE_TYPE WIN32)
elseif(APPLE)
    set(EXECUTABLE_TYPE MACOSX_BUNDLE)
endif()

# Activar C++14.
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Activar las herramientas automáticas de Qt.
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Buscar los componentes necesarios de Qt.
find_package(Qt6 QUIET COMPONENTS Core Gui Network Widgets Svg)
if(Qt6_FOUND)
    set(QT_VERSION_MAJOR 6)
    set(QT_VERSION ${Qt6_VERSION})
    # Buscar herramientas opcionales.
    find_package(Qt6 QUIET COMPONENTS LinguistTools)
else()
    set(QT5_FIND_COMPONENTS Core Gui Network Widgets Svg)
    if(UNIX AND NOT APPLE)
        list(APPEND QT5_FIND_COMPONENTS X11Extras)
    endif()
    find_package(Qt5 REQUIRED COMPONENTS ${QT5_FIND_COMPONENTS})
    set(QT_VERSION_MAJOR 5)
    set(QT_VERSION ${Qt5_VERSION})
    # Buscar herramientas opcionales.
    find_package(Qt5 QUIET COMPONENTS LinguistTools)
endif()

# Archivos de código fuente.
set(PROJECT_SOURCES
    src/main.cpp
    src/ventanaprincipal.cpp
    src/abrircon.cpp
    src/vistagrafica.cpp
    src/dialogoopciones.cpp
    src/aplicacion.cpp
    src/dialogoacercade.cpp
    src/dialogorenombrar.cpp
    src/dialogobienvenida.cpp
    src/dialogoinformacion.cpp
    src/nucleoimagen.cpp
    src/dialogoatajos.cpp
    src/gestoracciones.cpp
    src/gestorconfiguracion.cpp
    src/gestoratajos.cpp
)

# Archivos de cabecera.
set(PROJECT_HEADERS
    src/ventanaprincipal.h
    src/abrircon.h
    src/vistagrafica.h
    src/dialogoopciones.h
    src/aplicacion.h
    src/dialogoacercade.h
    src/dialogorenombrar.h
    src/dialogobienvenida.h
    src/dialogoinformacion.h
    src/nucleoimagen.h
    src/dialogoatajos.h
    src/gestoracciones.h
    src/gestorconfiguracion.h
    src/gestoratajos.h
)

# Formularios de interfaz.
set(PROJECT_FORMS
    src/ventanaprincipal.ui
    src/dialogoabrircon.ui
    src/dialogoopciones.ui
    src/dialogoacercade.ui
    src/dialogobienvenida.ui
    src/dialogoinformacion.ui
    src/dialogoatajos.ui
)

# Desactivar la comprobación manual y automática de actualizaciones.
option(NINEVISOR_DISABLE_ONLINE_VERSION_CHECK "Desactivar la comprobación de actualizaciones en línea" OFF)
if(NOT NINEVISOR_DISABLE_ONLINE_VERSION_CHECK)
    list(APPEND PROJECT_SOURCES src/verificadoractualizaciones.cpp)
    list(APPEND PROJECT_HEADERS src/verificadoractualizaciones.h)
endif()

# Código específico de cada plataforma.
# Añadir los archivos necesarios para cada sistema operativo.
if(WIN32)
    # Añadir las funciones y cabeceras específicas de Win32.
    option(NO_WIN32 "Compilar sin la API de Win32" OFF)
    if(NOT NO_WIN32)
        list(APPEND PROJECT_SOURCES src/funcioneswindows.cpp)
        list(APPEND PROJECT_HEADERS src/funcioneswindows.h)
    endif()
elseif(APPLE)
    # Añadir las funciones y cabeceras específicas de Cocoa.
    option(NO_COCOA "Compilar sin el framework Cocoa" OFF)
    if(NOT NO_COCOA)
        list(APPEND PROJECT_SOURCES src/funcionescocoa.mm)
        list(APPEND PROJECT_HEADERS src/funcionescocoa.h)
    endif()
elseif(UNIX AND NOT APPLE)
    # Añadir las funciones y cabeceras específicas de X11.
    option(NO_X11 "Compilar sin X11" OFF)
    if(NOT NO_X11)
        list(APPEND PROJECT_SOURCES src/funcioneslinuxx11.cpp)
        list(APPEND PROJECT_HEADERS src/funcioneslinuxx11.h)
    endif()
endif()

# Crear el ejecutable y enlazar las bibliotecas de Qt.
set(PROJECT_RESOURCES resources/resources.qrc)
if(WIN32)
    set(ICON_PATH_RAW "${CMAKE_CURRENT_SOURCE_DIR}/dist/win/NineVisor.ico")
    string(REPLACE "\\" "\\\\" ICON_PATH "${ICON_PATH_RAW}")
    configure_file(
        "${CMAKE_CURRENT_SOURCE_DIR}/dist/win/NineVisor.rc.in"
        "${CMAKE_CURRENT_BINARY_DIR}/NineVisor.rc"
    )
    list(APPEND PROJECT_RESOURCES "${CMAKE_CURRENT_BINARY_DIR}/NineVisor.rc")
endif()
add_executable(${PROJECT_NAME} ${EXECUTABLE_TYPE} ${PROJECT_SOURCES} ${PROJECT_HEADERS} ${PROJECT_FORMS} ${PROJECT_RESOURCES})

target_link_libraries(${PROJECT_NAME} PRIVATE Qt${QT_VERSION_MAJOR}::Core Qt${QT_VERSION_MAJOR}::Gui Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Svg)

# Usar minúsculas en el nombre del ejecutable de Linux.
if(UNIX AND NOT APPLE)
    set_target_properties(${PROJECT_NAME} PROPERTIES OUTPUT_NAME "ninevisor")
endif()

# Añadir definiciones de compilación según las opciones.
if(NINEVISOR_DISABLE_ONLINE_VERSION_CHECK)
    target_compile_definitions(${PROJECT_NAME} PRIVATE NINEVISOR_DISABLE_ONLINE_VERSION_CHECK)
endif()

# Configuración específica de cada plataforma.
# Aplicar opciones, enlazar bibliotecas y definir propiedades.
if(WIN32)
    # En Windows, enlazar bibliotecas Win32, establecer el icono y definir el tipo de ejecutable.
    if(NOT NO_WIN32)
        target_compile_definitions(${PROJECT_NAME} PRIVATE WIN32_LOADED)
        set(PLATFORM_SPECIFIC_LIBS shell32 user32 ole32 shlwapi gdi32)
        target_link_libraries(${PROJECT_NAME} PRIVATE ${PLATFORM_SPECIFIC_LIBS})
    endif()
elseif(APPLE)
    # En macOS, enlazar Cocoa y configurar el paquete de la aplicación.
    if(NOT NO_COCOA)
        target_compile_definitions(${PROJECT_NAME} PRIVATE COCOA_LOADED)
        set(PLATFORM_SPECIFIC_LIBS "-framework Cocoa")
        target_link_libraries(${PROJECT_NAME} PRIVATE ${PLATFORM_SPECIFIC_LIBS})
    endif()

    # Elegir el icono según la versión de Qt, de acuerdo con su documentación.
    if(QT_VERSION_MAJOR LESS 6)
        set(MACOSX_BUNDLE_ICON_FILE "NineVisor_legacy.icns")
    else()
        set(MACOSX_BUNDLE_ICON_FILE "NineVisor.icns")
    endif()

    set(app_icon_macos "${CMAKE_CURRENT_SOURCE_DIR}/dist/mac/${MACOSX_BUNDLE_ICON_FILE}")
    set_source_files_properties(${app_icon_macos} PROPERTIES
        MACOSX_PACKAGE_LOCATION "Resources"
    )
    target_sources(${PROJECT_NAME} PRIVATE ${app_icon_macos})

    # Info.plist.in contiene marcadores que CMake sustituye. Definir aquí
    # MACOSX_ICON_FILENAME para que configure_file lo inserte en el plist.
    set(MACOSX_ICON_FILENAME ${MACOSX_BUNDLE_ICON_FILE})
    configure_file(
        "${CMAKE_CURRENT_SOURCE_DIR}/dist/mac/Info.plist.in"
        "${CMAKE_CURRENT_BINARY_DIR}/Info.plist"
        @ONLY
    )

    # Indicar a CMake que use nuestro Info.plist generado en lugar del predeterminado.
    set_target_properties(${PROJECT_NAME} PROPERTIES
        MACOSX_BUNDLE_INFO_PLIST "${CMAKE_CURRENT_BINARY_DIR}/Info.plist"
    )
elseif(UNIX AND NOT APPLE)
    if(NOT NO_X11)
        find_package(X11 REQUIRED)
        set(PLATFORM_SPECIFIC_LIBS ${X11_LIBRARIES})
        if(NOT Qt6_FOUND)
            list(APPEND PLATFORM_SPECIFIC_LIBS Qt5::X11Extras)
        endif()
        target_link_libraries(${PROJECT_NAME} PRIVATE ${PLATFORM_SPECIFIC_LIBS})
    endif()
endif()

# Definiciones de compilación.
target_compile_definitions(${PROJECT_NAME} PRIVATE
    "VERSION=${PROJECT_VERSION}"
    QT_DEPRECATED_WARNINGS
    QT_NO_FOREACH
)

# Detectar compilaciones nocturnas mediante la definición NIGHTLY.
if(DEFINED NIGHTLY)
    message(STATUS "Compilación nocturna: ${NIGHTLY}")
    target_compile_definitions(${PROJECT_NAME} PRIVATE "NIGHTLY=\"${NIGHTLY}\"")
endif()

# Gestionar las traducciones.
if(Qt${QT_VERSION_MAJOR}LinguistTools_FOUND)
    message(STATUS "Se encontró LinguistTools; se compilarán las traducciones.")
    file(GLOB TRANSLATIONS "i18n/ninevisor_*.ts")
    if(QT_VERSION_MAJOR EQUAL 5)
        # En Qt 5 se usa qt5_add_translation.
        qt5_add_translation(QM_FILES ${TRANSLATIONS})
        # Añadir los archivos .qm generados al ejecutable.
        target_sources(${PROJECT_NAME} PRIVATE ${QM_FILES})
    else()
        # En Qt 6 se usa qt_add_translations.
        qt_add_translations(${PROJECT_NAME} TS_FILES ${TRANSLATIONS})
    endif()
else()
    message(STATUS "No se encontró LinguistTools; se omite la compilación de traducciones.")
endif()

# Reglas de instalación.
include(GNUInstallDirs)
install(TARGETS ${PROJECT_NAME}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    BUNDLE DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

install(FILES dist/linux/io.github.ninpl.ninevisor.desktop DESTINATION ${CMAKE_INSTALL_DATADIR}/applications)
install(DIRECTORY dist/linux/hicolor/ DESTINATION ${CMAKE_INSTALL_DATADIR}/icons/hicolor)
install(FILES LICENSE DESTINATION ${CMAKE_INSTALL_DATADIR}/licenses/ninevisor)
install(FILES dist/linux/io.github.ninpl.ninevisor.appdata.xml DESTINATION ${CMAKE_INSTALL_DATADIR}/metainfo)

# Incluir las pruebas si se han solicitado.
if(BUILD_TESTS)
    add_subdirectory(tests)
endif()
