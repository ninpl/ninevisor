#!/usr/bin/bash

wget 'https://sourceforge.net/projects/qt5ct/files/latest/download'
tar xf download
cd qt5ct*
qmake
sudo make install
cd ..

if [ -n "$1" ]; then
    VERSION_NINEVISOR="$1"
else
    VERSION_NINEVISOR=$(grep -m1 '^CMAKE_PROJECT_VERSION:' build/CMakeCache.txt | cut -d= -f2)
fi

wget -c -nv "https://github.com/probonopd/linuxdeployqt/releases/download/continuous/linuxdeployqt-continuous-x86_64.AppImage"
chmod a+x linuxdeployqt-continuous-x86_64.AppImage

mkdir -p bin/appdir/usr
DESTDIR="$PWD/bin/appdir" cmake --install build --prefix /usr
cp dist/linux/hicolor/scalable/apps/io.github.ninpl.ninevisor.svg bin/appdir/
cd bin
rm ninevisor
export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:/usr/local/lib/
../linuxdeployqt-continuous-x86_64.AppImage appdir/usr/share/applications/io.github.ninpl.ninevisor.desktop -appimage -updateinformation="gh-releases-zsync|ninpl|ninevisor|latest|NineVisor-*x86_64.AppImage.zsync" -extra-plugins=styles/libqt5ct-style.so,platformthemes/libqt5ct.so

if [ -n "$1" ]; then
    mv *.AppImage NineVisor-nocturna-$1-x86_64.AppImage
else
    mv *.AppImage NineVisor-$VERSION_NINEVISOR-x86_64.AppImage
fi
rm -r appdir
