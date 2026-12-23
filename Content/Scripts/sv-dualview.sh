#!/bin/sh
cd /root/SV3D/
export LIBCAMERA_PIPELINES_MATCH_LIST='nxp/neo,imx8-isi,simple'
export LIBCAMERA_IPA_MODULE_PATH="/usr/lib/libcamera/ipa-nxp-neo-uguzzi"
./SV3D-Wayland render calib
