Name:		ninevisor
Version:	6.1
Release:	1
Summary:	Visor de imágenes práctico y minimalista

Group:		Productivity/Graphics/Viewers
License:	GPL-3.0-or-later
URL:		https://github.com/ninpl/ninevisor/
Source:	    https://github.com/ninpl/ninevisor/releases/download/%{version}/NineVisor-%{version}.tar.gz

BuildRequires: pkgconfig
BuildRequires: pkgconfig(Qt5Concurrent) >= 5.9
BuildRequires: pkgconfig(Qt5Widgets) >= 5.9
BuildRequires: pkgconfig(Qt5Network) >= 5.9
BuildRequires: pkgconfig(Qt5X11Extras) >= 5.9


%description
Nine Visor es un visor de imágenes Qt diseñado para ofrecer sencillez y facilidad de uso.

%prep
%autosetup -n NineVisor

%build
qmake-qt5
%make_build

%install
mkdir -p %{buildroot}/usr/bin/
cp bin/ninevisor %{buildroot}/usr/bin/
mkdir -p %{buildroot}/usr/share/icons/GPLv3
cp -r dist/linux/hicolor %{buildroot}/usr/share/icons/
mkdir -p %{buildroot}/usr/share/applications
cp dist/linux/io.github.ninpl.ninevisor.desktop %{buildroot}/usr/share/applications/
mkdir -p %{buildroot}/usr/share/metainfo/
cp dist/linux/io.github.ninpl.ninevisor.appdata.xml %{buildroot}/usr/share/metainfo/

%files
/usr/bin/*
/usr/share/icons/*
/usr/share/applications/*
/usr/share/metainfo/*
%license LICENSE
%doc README.md

%changelog
