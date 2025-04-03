# ft_ping

## Installation of inetutils 2.0
``` sh
wget http://ftp.gnu.org/gnu/inetutils/inetutils-2.0.tar.gz
tar -xvzf inetutils-2.0.tar.gz
cd inetutils-2.0
./configure --prefix=/usr        \
            --localstatedir=/var \
            --disable-logger     \
            --disable-whois      \
            --disable-rcp        \
            --disable-rexec      \
            --disable-rlogin     \
            --disable-rsh        \
            --disable-servers
make
make check
make install
ping --version
rm -rf inetutils-2.0 inetutils-2.0.tar.gz
```
Version have to be
``` sh
root@vbox:/home/rahmed# ping --version
ping (GNU inetutils) 2.0
```

# QUEMU setup
qemu-img create mydebian.img 10G

# run.sh
qemu-system-x86_64 \
	-m 8G \
	-smp 8 \
    -cpu host \
	-net user,hostfwd=tcp::2222-:4242 \
	-net nic \
	-enable-kvm \
	-cdrom /home/rahmed/Documents/Apps/debian-12.9.0-amd64-netinst.iso \
    -device qemu-xhci \
	-daemonize \
	-hda /home/rahmed/Documents/Apps/mydebian.img