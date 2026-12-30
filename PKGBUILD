pkgname=fcitx5-inlinecand
pkgver=0.1.0
pkgrel=1
pkgdesc="Show fcitx5 candidates inline in preedit"
arch=('x86_64' 'aarch64')
url="local"
license=('custom')
depends=('fcitx5')
makedepends=('cmake')
source=('inlinecand.cpp' 'inlinecand.conf' 'CMakeLists.txt')
sha256sums=('SKIP' 'SKIP' 'SKIP')

build() {
    cmake -S "$srcdir" -B build \
        -DCMAKE_BUILD_TYPE=None \
        -DCMAKE_INSTALL_PREFIX=/usr
    cmake --build build
}

package() {
    DESTDIR="$pkgdir" cmake --install build
}
