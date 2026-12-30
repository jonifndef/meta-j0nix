inherit core-image

IMAGE_INSTALL:append = " packagegroup-core-boot dropbear"
IMAGE_INSTALL:append:qemuarm64 = " kernel-module-virtual-netdev"

IMAGE_FEATURES:append = " empty-root-password"
