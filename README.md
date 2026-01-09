# Hệ Thống Loa Thông Báo Chuyển Khoản Ngân Hàng (IoT Bank Speaker)

## 📖 Giới thiệu
Thiết bị IoT này giúp tự động hóa quy trình xác nhận thanh toán cho các cửa hàng, hộ kinh doanh nhỏ. Thiết bị kết nối WiFi, tự động kiểm tra giao dịch ngân hàng và phát thông báo bằng giọng nói (Text-to-Speech) đồng thời hiển thị thông tin lên màn hình LCD ngay khi nhận được tiền.

## ✨ Tính năng chính
- **Thông báo thời gian thực:** Độ trễ thấp (~8 giây cập nhật một lần).
- **Âm thanh:** Đọc số tiền và nội dung chuyển khoản bằng tiếng Việt (Google TTS).
- **Hiển thị trực quan:** Màn hình LCD hiển thị mã QR thanh toán và lịch sử 5 giao dịch gần nhất.
- **Hoạt động độc lập:** Sử dụng pin Li-Po tích hợp mạch sạc.
- **Điều khiển thủ công:** Nút nhấn để phát lại giao dịch gần nhất, công tắc nguồn.

## 🛠 Phần cứng sử dụng
1. **Vi điều khiển:** ESP32 (ESP-WROOM-32).
2. **Hiển thị:** Màn hình LCD TFT 2.4 inch (Driver ST7789, giao tiếp SPI).
3. **Âm thanh:** Loa 3W 4 Ohm + Module khuếch đại MAX98357A (giao tiếp I2S).
4. **Nguồn:** Pin Li-Po 3.7V 1000mAh + Mạch sạc Type-C/Boost áp.
5. **Khác:** Nút nhấn 12mm, Công tắc bập bênh, Dây nối.

## 🔌 Sơ đồ kết nối

| Linh kiện (Pin) | ESP32 Pin | Chức năng |
|-----------------|-----------|-----------|
| **MAX98357A**   |           |           |
| DIN             | 25        | I2S Data  |
| BCLK            | 27        | I2S Clock |
| LRC             | 26        | I2S WS    |
| **LCD ST7789**  |           |           |
| CS              | 5         | SPI Chip Select |
| RST             | 15        | Reset     |
| DC              | 4         | Data/Command |
| SDA (MOSI)      | 23        | SPI Data  |
| SCL (SCK)       | 18        | SPI Clock |
| **Nút nhấn**    | 13        | Replay    |
| **Công tắc**    | 12        | Power Control |

## 💻 Cài đặt phần mềm

### Yêu cầu
- Arduino IDE.
- Driver CP210x (nếu cần cho ESP32).

### Thư viện cần thiết
Cài đặt qua Library Manager trong Arduino IDE:
1. `WiFi`, `HTTPClient` (Có sẵn trong ESP32 Core).
2. `ArduinoJson` (by Benoit Blanchon).
3. `ESP32-audioI2S` (by Wollewald).
4. `Adafruit GFX Library`.
5. `Adafruit ST7789 Library`.

### Cấu hình
Mở file `Loa_Thong_Bao.ino` và chỉnh sửa:
```cpp
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";
String api_token = "YOUR_SEPAY_API_TOKEN"; 
String accountNumber = "YOUR_BANK_ACCOUNT";