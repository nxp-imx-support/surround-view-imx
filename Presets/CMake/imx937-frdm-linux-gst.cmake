set(PARAM_CAM_HEIGHT 800)
set(PARAM_CAM_WIDTH 1280)
set(PARAM_CAM_FORMAT YUYV)
set(PARAM_CAM_DEWARP 0)
set(PARAM_CAM_1_SRC "gst:libcamerasrc camera-name=/base/soc/bus@44000000/i2c@44350000/max9286_csi0@6a/i2c-mux/i2c@0/camera@51 ! video/x-raw,format=YUY2 ! queue ! glupload ! appsink name=sv3dsink")
set(PARAM_CAM_2_SRC "gst:libcamerasrc camera-name=/base/soc/bus@44000000/i2c@44350000/max9286_csi0@6a/i2c-mux/i2c@1/camera@52 ! video/x-raw,format=YUY2 ! queue ! glupload ! appsink name=sv3dsink")
set(PARAM_CAM_3_SRC "gst:libcamerasrc camera-name=/base/soc/bus@44000000/i2c@44350000/max9286_csi0@6a/i2c-mux/i2c@2/camera@53 ! video/x-raw,format=YUY2 ! queue ! glupload ! appsink name=sv3dsink")
set(PARAM_CAM_4_SRC "gst:libcamerasrc camera-name=/base/soc/bus@44000000/i2c@44350000/max9286_csi0@6a/i2c-mux/i2c@3/camera@54 ! video/x-raw,format=YUY2 ! queue ! glupload ! appsink name=sv3dsink")
set(PARAM_DECTECTION 1)

set(PRESET_DIR "OX03C10")
set(PRESETS
    ${PRESET_DIR}/CameraModels
    ${PRESET_DIR}/Chessboards
    ${PRESET_DIR}/Compensator
    ${PRESET_DIR}/Masks
    ${PRESET_DIR}/Vertices)
