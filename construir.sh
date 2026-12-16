#!/bin/bash

# Valores predeterminados.
ARGUMENTOS_CMAKE=""

LIMPIAR=false
FORMATEADOR_CPP=${FORMATEADOR_CPP:-clang-format}

# Buscar un SDK válido de macOS y configurarlo en CMake para evitar incompatibilidades.
if [[ "$(uname)" == "Darwin" ]]; then
    RUTA_SDK=$(xcrun --sdk macosx --show-sdk-path 2>/dev/null)
    if [ -n "$RUTA_SDK" ]; then
        ARGUMENTOS_CMAKE="-DCMAKE_OSX_SYSROOT=$RUTA_SDK"
    fi
fi

# Procesar los argumentos de la línea de comandos.
for argumento in "$@"
do
    case $argumento in
        --format)
        "$FORMATEADOR_CPP" -i **/*.cpp **/*.h **/*.mm
        exit $?
        ;;
        --format-check)
        "$FORMATEADOR_CPP" **/*.cpp **/*.h **/*.mm --dry-run -Werror
        exit $?
        ;;
        --tidy)
        ARGUMENTOS_CMAKE="$ARGUMENTOS_CMAKE -DCMAKE_CXX_CLANG_TIDY=clang-tidy"
        shift # Quitar --tidy del procesamiento.
        ;;
        --tidy-fix)
        ARGUMENTOS_CMAKE="$ARGUMENTOS_CMAKE -DCMAKE_CXX_CLANG_TIDY='clang-tidy;-fix-errors'"
        shift # Quitar --tidy-fix del procesamiento.
        ;;
        --clean)
        LIMPIAR=true
        shift
        ;;
        *)
        ARGUMENTOS_CMAKE="$ARGUMENTOS_CMAKE $argumento"
        ;;
    esac
done

# Limpiar el directorio de compilación para empezar con una configuración nueva.
if $LIMPIAR && [ -d "build" ]; then
    echo "Eliminando el directorio de compilación existente."
    rm -rf build
fi

echo "Configurando con: cmake -B build -G Ninja $ARGUMENTOS_CMAKE"

# Configurar el proyecto con CMake.
cmake -B build $ARGUMENTOS_CMAKE

# Compilar el proyecto.
echo "Compilando el proyecto..."
cmake --build build --parallel
