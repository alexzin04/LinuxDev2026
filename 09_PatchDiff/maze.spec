Name: maze
Version: 1.0
Release: alt1
Summary: Random maze generator in four versions
License: MIT
Group: Games/Other
Source: %name-%version.tar.gz
Patch0: 01-size.patch
Patch1: 02-symbols.patch
Patch2: 03-seed.patch
BuildRequires: gcc make patch

%description
Generates random mazes. Three successive patches add a configurable size,
custom display symbols and a reproducible random seed.

%prep
%setup
cp %PATCH0 %PATCH1 %PATCH2 .

%build
%make_build CFLAGS="%optflags"

%check
%make_build run

%install
install -Dm755 maze %buildroot%_bindir/maze
install -Dm755 maze1 %buildroot%_bindir/maze1
install -Dm755 maze2 %buildroot%_bindir/maze2
install -Dm755 maze3 %buildroot%_bindir/maze3

%files
%doc LICENSE
%_bindir/maze
%_bindir/maze1
%_bindir/maze2
%_bindir/maze3

%changelog
* Sat Nov 28 2026 Alex Student <alex@example.org> 1.0-alt1
- Initial build.
