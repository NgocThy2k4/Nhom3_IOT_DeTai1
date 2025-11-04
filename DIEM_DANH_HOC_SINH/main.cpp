#include <Arduino.h>
#include <SPI.h>
#include <MFRC522.h>

// --- ĐỊNH NGHĨA CHÂN GPIO (Theo sơ đồ bạn đã nối) ---
#define RST_PIN   21   // Chân Reset (RST) của RC522
#define SS_PIN    5    // Chân Chip Select (SDA/CS) của RC522
#define LED_PIN   2    // Chân LED (Dùng để báo hiệu)

// --- THẺ ĐƯỢC PHÉP TRUY CẬP (THAY BẰNG UID THẬT CỦA BẠN) ---
const String UID_ADMIN = "F307E597"; // Thay bằng UID của thẻ Admin/Được phép

// --- BIẾN VÀ ĐỐI TƯỢNG ---
MFRC522 rfid(SS_PIN, RST_PIN);
unsigned long lastReadTime = 0;
const long debounceTime = 2000; // Thời gian chống rung/quét liên tục (2 giây)

// --- HÀM HỖ TRỢ: Chuyển UID Byte sang String Hex ---
String getUidString(byte *buffer, byte bufferSize) {
  String uidStr = "";
  for (byte i = 0; i < bufferSize; i++) {
    uidStr += (buffer[i] < 0x10 ? "0" : "") + String(buffer[i], HEX);
  }
  uidStr.toUpperCase();
  return uidStr;
}

// --- SETUP ---
void setup() {
  Serial.begin(115200); 
  pinMode(LED_PIN, OUTPUT);

  SPI.begin();
  rfid.PCD_Init();

  Serial.println("\n-------------------------------------------------");
  Serial.println("  HE THONG DIEM DANH SAN SANG - DUNG THE DE QUET");
  Serial.println("-------------------------------------------------");
}

// --- LOOP ---
void loop() {
  // 1. Chống quét liên tục
  if (millis() - lastReadTime < debounceTime) {
    return;
  }
  
  // 2. Kiem tra The RFID
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) {
    return;
  }

  lastReadTime = millis();
  
  // Doc UID
  String currentUid = getUidString(rfid.uid.uidByte, rfid.uid.size);

  // --- HIỂN THỊ DEMO TRÊN SERIAL MONITOR ---
  Serial.println("\n-------------------------------------------------");
  Serial.print("  [");
  Serial.print(millis());
  Serial.print("ms] ");

  if (currentUid.equals(UID_ADMIN)) {
    // 3. Truy cap thanh cong
    Serial.println("DIEM DANH THANH CONG! - USER: ADMIN");
    Serial.print("  UID: ");
    Serial.println(currentUid);
    digitalWrite(LED_PIN, HIGH);
    delay(500);
    digitalWrite(LED_PIN, LOW);
  } else {
    // 4. Truy cap that bai
    Serial.println("<< TRUY CAP BI TU CHOI >> - DIEM DANH THAT BAI");
    Serial.print("  UID KHONG HOP LE: ");
    Serial.println(currentUid);
    digitalWrite(LED_PIN, HIGH);
    delay(100);
    digitalWrite(LED_PIN, LOW);
    delay(100);
    digitalWrite(LED_PIN, HIGH);
    delay(100);
    digitalWrite(LED_PIN, LOW);
  }

  // Ket thuc qua trinh doc the
  rfid.PICC_HaltA();       
  rfid.PCD_StopCrypto1(); 
}