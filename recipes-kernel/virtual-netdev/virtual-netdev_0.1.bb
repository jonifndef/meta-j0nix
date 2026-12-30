SUMMARY = "Recipe for the virtual-netdev module"
DESCRIPTION = "${SUMMARY}"
LICENSE = "GPL-2.0-only"
LIC_FILES_CHKSUM = "file://COPYING;md5=7fcc9ae7aac95ca892bea3765d21ead0"

inherit module

SRC_URI = "file://Makefile \
           file://virtual-netdev.c \
           file://COPYING \
          "

S = "${WORKDIR}"

RPROVIDES:${PN} += "kernel-module-virtual-netdev"
