#!/bin/bash
# Script build & flash ESP32 project với ESP-IDF

# Dừng nếu có lỗi
set -e

# Cấu hình
PORT="/dev/ttyUSB0"       # chỉnh nếu ESP32 của bạn nằm ở cổng khác
TARGET="esp32"            # esp32 / esp32s3 / esp32c3 ...
PROJECT_DIR="$PWD"        # project hiện tại

# B1. Export môi trường (giả sử ESP-IDF cài ở ~/esp-idf)
if [ -f "$HOME/esp-idf/export.sh" ]; then
    . $HOME/esp-idf/export.sh
else
    echo "Không tìm thấy esp-idf/export.sh, hãy chỉnh lại đường dẫn ESP-IDF!"
    exit 1
fi

# B2. Chọn target (chỉ cần 1 lần, nhưng để script tự làm cho chắc)
idf.py set-target $TARGET

# B3. Build
idf.py build

# B4. Flash + monitor
idf.py -p $PORT flash monitor
