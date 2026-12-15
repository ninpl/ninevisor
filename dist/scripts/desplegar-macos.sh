#!/usr/bin/bash

if [[ -n "$1" ]]; then
    VERSION_NINEVISOR=$1
else
    VERSION_NINEVISOR=$(sed -nE 's/^project\(NineVisor VERSION ([^ ]+).*/\1/p' CMakeLists.txt)
fi

cd bin

echo "Ejecutando macdeployqt"
macdeployqt NineVisor.app

DIR_FORMATOS_IMAGEN=NineVisor.app/Contents/PlugIns/imageformats
if [[ (-f "$DIR_FORMATOS_IMAGEN/kimg_heif.dylib" || -f "$DIR_FORMATOS_IMAGEN/kimg_heif.so") && -f "$DIR_FORMATOS_IMAGEN/libqmacheif.dylib" ]]; then
    # Preferir el complemento HEIF de kimageformats para gestionar correctamente el color.
    echo "Eliminando el complemento HEIF duplicado"
    rm "$DIR_FORMATOS_IMAGEN/libqmacheif.dylib"
fi
if [[ (-f "$DIR_FORMATOS_IMAGEN/kimg_tga.dylib" || -f "$DIR_FORMATOS_IMAGEN/kimg_tga.so") && -f "$DIR_FORMATOS_IMAGEN/libqtga.dylib" ]]; then
    # Preferir el complemento TGA de kimageformats, que admite más formatos.
    echo "Eliminando el complemento TGA duplicado"
    rm "$DIR_FORMATOS_IMAGEN/libqtga.dylib"
fi

echo "Firmando la aplicación"
if [[ "$SOLICITAR_NOTARIZACION_APPLE" == "true" ]]; then
    IDENTIFICADOR_APP=$(/usr/libexec/PlistBuddy -c "Print CFBundleIdentifier" "NineVisor.app/Contents/Info.plist")
    codesign --sign "$NOMBRE_CERTIFICADO_FIRMA" --deep --force --options runtime --timestamp "NineVisor.app"
else
    codesign --sign "$NOMBRE_CERTIFICADO_FIRMA" --deep --force "NineVisor.app"
fi

echo "Creando la imagen de disco"
if [[ -n "$1" ]]; then
    NOMBRE_COMPILACION=NineVisor-nocturna-$1
    ARCHIVO_DMG=$NOMBRE_COMPILACION.dmg
    mv NineVisor.app "$NOMBRE_COMPILACION.app"
    hdiutil create -volname "$NOMBRE_COMPILACION" -srcfolder "$NOMBRE_COMPILACION.app" -fs HFS+ "$ARCHIVO_DMG"
else
    ARCHIVO_DMG=NineVisor-$VERSION_NINEVISOR.dmg
    brew install create-dmg
    create-dmg --volname "Nine Visor $VERSION_NINEVISOR" --window-size 660 400 --icon-size 160 --icon "NineVisor.app" 180 170 --hide-extension NineVisor.app --app-drop-link 480 170 "$ARCHIVO_DMG" "NineVisor.app"
fi
if [[ "$SOLICITAR_NOTARIZACION_APPLE" == "true" ]]; then
    codesign --sign "$NOMBRE_CERTIFICADO_FIRMA" --timestamp --identifier "$IDENTIFICADOR_APP.dmg" "$ARCHIVO_DMG"
    xcrun notarytool submit "$ARCHIVO_DMG" --apple-id "$APPLE_ID_USER" --password "$APPLE_ID_PASS" --team-id "${NOMBRE_CERTIFICADO_FIRMA: -11:10}" --wait
    xcrun stapler staple "$ARCHIVO_DMG"
    xcrun stapler validate "$ARCHIVO_DMG"
fi

rm -r *.app
