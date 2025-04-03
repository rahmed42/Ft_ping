#!/bin/bash

qemu-system-x86_64 \
	-m 8G \
	-smp 8 \
    -cpu host \
	-net user,hostfwd=tcp::42420-:22 \
	-net nic \
	-enable-kvm \
	-cdrom /home/rahmed/Documents/Apps/debian-12.9.0-amd64-netinst.iso \
    -device qemu-xhci \
	-daemonize \
	-hda /home/rahmed/sgoinfre/mydebian.img