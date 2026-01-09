#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <driver/i2s.h>
#include <Audio.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <SPI.h>
#include "qrCodeImage.h" // Đảm bảo file này nằm cùng thư mục

// --- CẤU HÌNH WIFI & API ---
const char* ssid = "Wifi";              // Thay tên WiFi của bạn
const char* password = "01234567";     // Thay mật khẩu WiFi
String api_token = "Token SePay"; // Token SePay
String accountNumber = "STK"; // Số tài khoản

// --- CẤU HÌNH I2S (LOA) ---
#define I2S_DOUT 25
#define I2S_BCLK 27
#define I2S_LRC 26

// --- CẤU HÌNH MÀN HÌNH TFT ST7789 ---
#define TFT_CS 5
#define TFT_RST 15
#define TFT_DC 4

// --- CẤU HÌNH NÚT NHẤN & CÔNG TẮC ---
const int buttonSpeak = 13;
const int switchPin = 12; // Công tắc bập bênh

// --- BIẾN TOÀN CỤC ---
Audio audio;
unsigned long timeGetData = 0;
unsigned long lastSpeechTime = 0;
String transactionDate = "";
long amountIn = 0;

// Khởi tạo đối tượng TFT
Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_RST);

// --- CÁC HÀM HỖ TRỢ ---

// Hàm định dạng số tiền (thêm dấu phẩy)
String formatNumber(long number) {
  String numStr = String(number);
  String formatted = "";
  int len = numStr.length();
  for (int i = 0; i < len; i++) {
    formatted += numStr[i];
    if ((len - i - 1) % 3 == 0 && i < len - 1) {
      formatted += ",";
    }
  }
  return formatted;
}

// Hàm định dạng ngày giờ cho TTS (đọc tiếng Việt)
String formatDateTime(String dateTime) {
  String datePart = dateTime.substring(0, 10);
  String timePart = dateTime.substring(11, 19);
  String year = datePart.substring(0, 4);
  String month = datePart.substring(5, 7);
  String day = datePart.substring(8, 10);
  String hour = timePart.substring(0, 2);
  String minute = timePart.substring(3, 5);
  
  String formattedDate = day + " tháng " + month + " năm " + year;
  String formattedTime = hour + " giờ " + minute + " phút";
  return formattedTime + ", " + formattedDate;
}

// Hàm hiển thị giao diện tĩnh (QR Code, thông tin TK)
void displayStaticContent() {
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextSize(2);
  
  // Tiêu đề
  tft.setTextColor(ST77XX_YELLOW);
  String title = "LOA BAO CHUYEN KHOAN";
  int titleWidth = title.length() * 12;
  int titleX = (320 - titleWidth) / 2;
  tft.setCursor(titleX, 5);
  tft.println(title);

  // QR Code
  int headerHeight = 30;
  // Lưu ý: Đảm bảo kích thước ảnh trong qrCodeImage.h khớp với tham số ở đây (150, 150)
  tft.drawRGBBitmap(0, headerHeight, qrCodeImage, 150, 150);

  // Thông tin tài khoản
  int accountStartY = 182;
  
  tft.setTextSize(1);
  tft.setTextColor(ST77XX_WHITE);
  int labelNameWidth = 6 * 6;
  tft.setCursor((150 - labelNameWidth) / 2, accountStartY);
  tft.println("TEN TK");

  tft.setTextSize(2);
  tft.setTextColor(ST77XX_YELLOW);
  int nameWidth = 10 * 12; // Độ dài tên "LE DINH QUY"
  tft.setCursor((150 - nameWidth) / 2, accountStartY + 12);
  tft.println("LE DINH QUY");

  tft.setTextSize(1);
  tft.setTextColor(ST77XX_WHITE);
  int labelBankWidth = 9 * 6;
  tft.setCursor((150 - labelBankWidth) / 2, accountStartY + 32);
  tft.println("NGAN HANG");

  tft.setTextSize(2);
  tft.setTextColor(ST77XX_GREEN);
  int bankWidth = 6 * 12; // Độ dài "MBBANK"
  tft.setCursor((150 - bankWidth) / 2, accountStartY + 44);
  tft.println("MBBANK");
}

// Hàm hiển thị danh sách giao dịch
void displayTransactions(JsonArray transactions) {
  int boxHeight = 42;
  int headerHeight = 30;
  // Xóa vùng hiển thị giao dịch cũ
  tft.fillRect(160, headerHeight, 160, 240 - headerHeight, ST77XX_BLACK);

  for (int i = 0; i < min(5, (int)transactions.size()); i++) {
    JsonObject transaction = transactions[i];
    String date = transaction["transaction_date"].as<String>();
    long amount = transaction["amount_in"].as<long>();

    // Giao dịch mới nhất highlight màu xanh
    if (i == 0) {
      tft.fillRect(160, headerHeight, 160, boxHeight, ST77XX_BLUE);
      tft.drawRect(160, headerHeight, 160, boxHeight, ST77XX_WHITE);
    } else {
      tft.drawRect(160, headerHeight + i * boxHeight, 160, boxHeight, ST77XX_WHITE);
    }

    tft.setTextSize(1);
    tft.setTextColor(ST77XX_YELLOW);
    tft.setCursor(162, headerHeight + i * boxHeight + 2);
    tft.print(i + 1);

    tft.setTextColor(ST77XX_WHITE);
    tft.setCursor(172, headerHeight + i * boxHeight + 2);
    tft.print("Date: ");
    tft.setCursor(172, headerHeight + i * boxHeight + 12);
    tft.println(date);

    tft.setTextSize(2);
    tft.setTextColor(ST77XX_YELLOW);
    tft.setCursor(172, headerHeight + i * boxHeight + 22);
    tft.print("$");

    tft.setTextColor(ST77XX_GREEN);
    tft.setCursor(184, headerHeight + i * boxHeight + 22);
    tft.print(formatNumber(amount));

    tft.setTextColor(ST77XX_WHITE);
    tft.setTextSize(1);
    tft.print(" VND");
  }

  // Vẽ các đường kẻ
  for(int k=1; k<=4; k++){
      tft.drawFastHLine(160, headerHeight + boxHeight * k, 160, ST77XX_WHITE);
  }
}

// --- SETUP ---
void setup() {
  Serial.begin(115200);
  delay(1000);

  pinMode(buttonSpeak, INPUT_PULLUP);
  pinMode(switchPin, INPUT_PULLUP);

  // Khởi tạo màn hình
  tft.init(240, 320);
  tft.invertDisplay(false);
  tft.setRotation(1); // Xoay ngang
  tft.fillScreen(ST77XX_BLACK);

  // Kết nối WiFi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Đang kết nối WiFi...");
  }
  Serial.println("Kết nối WiFi thành công!");

  // Hiển thị giao diện tĩnh sau khi có WiFi
  displayStaticContent();

  // Cấu hình âm thanh
  audio.setPinout(I2S_BCLK, I2S_LRC, I2S_DOUT);
  audio.setVolume(40); // Âm lượng (0-100)

  // Thông báo khởi động
  if (WiFi.status() == WL_CONNECTED) {
    audio.connecttospeech("Xin chào, đây là loa thông báo chuyển khoản tự động! Hệ thống đã khởi động xong!", "vi");
  }

  lastSpeechTime = millis();
  timeGetData = millis();
}

// --- LOOP ---
void loop() {
  audio.loop(); // Xử lý luồng âm thanh liên tục

  // Kiểm tra công tắc tắt nguồn (Logic mềm)
  if (digitalRead(switchPin) == HIGH) { // Giả sử HIGH là tắt
    Serial.println("Hệ thống tắt");
    tft.fillScreen(ST77XX_BLACK);
    return;
  }

  // Polling API mỗi 8 giây
  if (millis() - timeGetData > 8000) {
    if (WiFi.status() == WL_CONNECTED) {
      HTTPClient http;
      String apiUrl = "https://my.sepay.vn/userapi/transactions/list?account_number=" + accountNumber + "&limit=5";
      
      http.begin(apiUrl);
      http.addHeader("Content-Type", "application/json");
      http.addHeader("Authorization", "Bearer " + api_token); // Sửa cú pháp nối chuỗi

      int httpCode = http.GET();
      if (httpCode > 0) {
        String payload = http.getString();
        
        // Cấp phát bộ nhớ cho JSON (Tăng lên nếu dữ liệu lớn)
        DynamicJsonDocument doc(4096); 
        DeserializationError error = deserializeJson(doc, payload);

        if (!error) {
          JsonArray transactions = doc["transactions"].as<JsonArray>();
          
          if (transactions.size() > 0) {
              JsonObject transaction = transactions[0];
              String currentTransDate = transaction["transaction_date"].as<String>();

              // Nếu có giao dịch mới (so sánh thời gian)
              if (currentTransDate != transactionDate) {
                displayTransactions(transactions); // Cập nhật màn hình
                
                amountIn = transaction["amount_in"].as<long>();
                String formattedDateTime = formatDateTime(currentTransDate);
                
                // Tạo câu thông báo
                String str = "Thanh toán thành công, đã nhận số tiền " + String(amountIn) + " đồng.";
                
                // Phát âm thanh
                audio.connecttospeech(str.c_str(), "vi");
                
                // Cập nhật trạng thái
                transactionDate = currentTransDate;
              }
          }
        }
      } 
      else {
        // Lỗi kết nối HTTP
        tft.fillRect(160, 30, 160, 210, ST77XX_BLACK);
        tft.setTextColor(ST77XX_RED);
        tft.setTextSize(2);
        tft.setCursor(170, 100);
        tft.println("WiFi Lost");
      }
      http.end();
    }
    timeGetData = millis();
  }

  // Xử lý nút nhấn phát lại thông báo
  if (digitalRead(buttonSpeak) == LOW) {
    String formattedDateTime = formatDateTime(transactionDate);
    String str = "Thanh toán thành công, đã nhận số tiền " + String(amountIn) + " đồng vào ngày " + formattedDateTime + ".";
    
    if (WiFi.status() == WL_CONNECTED) {
      audio.connecttospeech(str.c_str(), "vi");
    }
    delay(500); // Chống dội phím
  }
}