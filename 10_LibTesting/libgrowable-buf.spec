Name: libgrowable-buf
Version: 1.0
Release: alt1
Summary: Growable memory buffers for C99
License: Unlicense
Group: System/Libraries
Url: https://github.com/skeeto/growable-buf
Source: %name-%version.tar.gz
BuildRequires: gcc make pkg-config libcheck-devel

%description
Growable memory buffers for C99 with a macro interface for homogeneous
elements.

%package devel
Summary: Development files for libgrowable-buf
Group: Development/C
Requires: %name = %version-%release

%description devel
Header and linker symlink for developing with libgrowable-buf.

%prep
%setup

%build
%configure --disable-static
%make_build

%check
%make_build check

%install
%makeinstall_std
rm -f %buildroot%_libdir/libgrowable-buf.la

%files
%doc UNLICENSE
%_libdir/libgrowable-buf.so.0
%_libdir/libgrowable-buf.so.0.0.0

%files devel
%_includedir/buf.h
%_libdir/libgrowable-buf.so

%changelog
* Sat Nov 28 2026 Alex Student <alex@example.org> 1.0-alt1
- Initial build.
