#!/bin/sh
# note: this uses your system libraries and busybox
# also assumes you're on alpine
# therefore you probably should run this on an alpine linux container with the architecture of your choosing

installDepsOf() {
	ldd $1 | awk '{print $3}' | while read dep; do
		if [ "$dep" = "" ]; then
			echo "found some empty library name"
		else
			echo "installing library $dep i guess"
			cp $dep lib
		fi
	done
}

(
	cd ..
	sh make.sh
	cd rom
)

mkdir work
cd work

mkdir -p lib
mkdir -p bin
mkdir -p sbin

cp ../init sbin
cp ../init .

cp /bin/busybox bin
(
	cd bin
	ln -s busybox sh
)
installDepsOf /bin/busybox

cp ../../googleballs-drm .
installDepsOf ./googleballs-drm

chmod +x bin/*
chmod +x sbin/*
chmod +x init
chmod +x googleballs-drm

find | cpio -o --format=newc > ../initrd.cpio

cd ..
rm -rf work
