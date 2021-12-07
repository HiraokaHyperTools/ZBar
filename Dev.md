# Dev

```sh
aclocal
libtoolize
autoconf
autoheader
automake --add-missing
```

```sh
./configure \
 --prefix=`realpath ~/zbar-root` \
 --without-gtk \
 --without-python \
 --without-qt \
 --without-java \
 --without-x \
 --disable-pthread \
 --disable-video \
 --host=x86_64-pc-posix
```
