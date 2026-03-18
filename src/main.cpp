#include <WiFi.h>
#include <WebServer.h>
#include <DHT.h>
#include <Wire.h>
#include <Adafruit_SSD1306.h>

// DHT11 pin və tipi
#define DHTPIN 25
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// LED pinləri
#define RED 23
#define BLUE 18
#define GREEN 5

// Active buzzer
#define BUZZER 19

// OLED ekran
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// WiFi məlumatları
const char* ssid = "Orkhan";
const char* password = "Salam1234";

WebServer server(80);
float currentTemp = 0;

// Buzzer timing
unsigned long lastBeep = 0;
unsigned long beepInterval = 0;
bool buzzerState = false;

// DHT11 oxuma intervalı
unsigned long lastRead = 0;
const unsigned long readInterval = 2000; // 2 saniyə

// HTML səhifə
String HTMLpage() {
  String status = "";
  
  if(digitalRead(RED)) status = "İssinmə";
  else if(digitalRead(BLUE)) status = "Soyuma";
  else status = "Stabil";

  String page = "<!DOCTYPE html><html lang='en'><head>";
  page += "<meta charset='UTF-8'>";
  page += "<meta name='viewport' content='width=device-width, initial-scale=1.0'>";
  page += "<title>ESP32 Temperature Monitor | Orxan </title>";
  page += "<meta http-equiv='refresh' content='2'>"; // hər 2 saniyədən bir yenilə
  page += "<style>";
  page += "body { font-family: Arial, sans-serif; background: #007fc3; color: #f0f0f0; display: flex; flex-direction: column; align-items: center; justify-content: center; min-height: 100vh; margin:0; }";
  page += "h2, h3 { margin: 10px; }";
  page += ".card { background: #00aaff; padding: 20px; border-radius: 12px; box-shadow: 0 4px 10px rgba(0,0,0,0.3); width: 90%; max-width: 400px; text-align: center; }";
  page += "</style></head><body>";
  page += "<div class='card'>";
  page += "<h2>Temperature: " + String(currentTemp) + " °C</h2>";
  page += "<h3>Status: " + status + "</h3>";
  page += "</div></body></html>";
  return page;
}

void setup() {
  Serial.begin(115200);
  dht.begin();

  pinMode(RED, OUTPUT);
  pinMode(BLUE, OUTPUT);
  pinMode(GREEN, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  digitalWrite(BUZZER, LOW);
  // OLED ekran
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("SSD1306 OLED error!");
    while(true);
  }
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0,0);
  display.println("OLED ready!");
  display.display();
  delay(2000);

  // WiFi qoşulma
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while(WiFi.status() != WL_CONNECTED){
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected! IP: " + WiFi.localIP().toString());
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0,0);
  display.println("WiFi Connected!");

  display.println("IP Address:");
  display.println(WiFi.localIP());

  display.display();
  delay(10000); // 5 saniyə göstər

  // Web server
  server.on("/", [](){
    server.send(200, "text/html", HTMLpage());
  });
  server.begin();
}

void loop() {
  server.handleClient();
  unsigned long now = millis();

  // DHT11 oxuma
  if(now - lastRead >= readInterval){
    float temp = dht.readTemperature();
    if(!isnan(temp)) currentTemp = temp;

    // LED və buzzer status
    if(currentTemp > 25){ // Heating
      digitalWrite(RED, HIGH);
      digitalWrite(BLUE, LOW);
      digitalWrite(GREEN, LOW);
      beepInterval = 200; // tez-tez siqnal
    } else if(currentTemp < 20){ // Cooling
      digitalWrite(RED, LOW);
      digitalWrite(BLUE, HIGH);
      digitalWrite(GREEN, LOW);
      beepInterval = 800; // yavaş siqnal
    } else { // Stable
      digitalWrite(RED, LOW);
      digitalWrite(BLUE, LOW);
      digitalWrite(GREEN, HIGH);
      beepInterval = 0;
      buzzerState = false;
      digitalWrite(BUZZER, LOW);
    }

    // OLED update
    display.clearDisplay();
    display.setTextSize(2);
    display.setCursor(0,0);
    display.println("Temp: " + String(currentTemp) + " C");
    if(digitalRead(RED)) display.println("Status: issinm");
    else if(digitalRead(BLUE)) display.println("Status: Soyuma");
    else display.println("Status: Stabil");
    display.display();

    lastRead = now;
  }

  // Buzzer kontrol
  if(beepInterval > 0 && now - lastBeep >= beepInterval){
    buzzerState = !buzzerState;
    digitalWrite(BUZZER, buzzerState ? HIGH : LOW);
    lastBeep = now;
  }
}