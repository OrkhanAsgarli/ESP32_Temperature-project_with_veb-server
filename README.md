# ESP32 Temperature Monitor

This project demonstrates a complete ESP32-based temperature monitoring system with visual indicators, buzzer alerts, OLED display, and a real-time web interface. It uses a DHT11 temperature sensor to read environmental temperature and provides a clear way to monitor it both locally and remotely.

---

## **Features**

- **Temperature Measurement**: Uses a DHT11 sensor to measure ambient temperature.
- **LED Indicators**:
  - **Red LED** → Heating (temperature above threshold)
  - **Blue LED** → Cooling (temperature below threshold)
  - **Green LED** → Stable temperature
- **Buzzer Alerts**: Active buzzer signals based on temperature thresholds with different intervals.
- **OLED Display**: 0.96" SSD1306 OLED shows temperature and system status in real-time.
- **Web Server**: Access current temperature and status from a browser. Auto-refresh every 2 seconds ensures the latest data is always displayed.
- **Real-time Updates**: Both OLED and web interface update automatically without user intervention.

---

## **Hardware Requirements**

| Component       | Quantity | Description |
|-----------------|----------|-------------|
| ESP32 Board      | 1        | Main microcontroller |
| DHT11 Sensor     | 1        | Temperature sensor |
| Red LED          | 1        | Indicates heating |
| Blue LED         | 1        | Indicates cooling |
| Green LED        | 1        | Indicates stable temperature |
| Active Buzzer    | 1        | Audible alerts |
| 0.96" OLED (SSD1306) | 1    | Displays temperature and status |
| Jumper Wires     | As needed | Connect components |
| Breadboard       | 1        | Optional for easy wiring |

---

## **Pin Connections**

| Component | ESP32 Pin |
|-----------|-----------|
| DHT11     | 25        |
| Red LED   | 23        |
| Blue LED  | 18        |
| Green LED | 5         |
| Buzzer    | 19        |
| OLED SDA  | 21        |
| OLED SCL  | 22        |

> **Note:** SDA and SCL pins can vary depending on your ESP32 board. Adjust accordingly.

---

## **Code Functionality**

1. **Temperature Reading**:
   - The DHT11 sensor reads temperature every 2 seconds (`readInterval = 2000ms`).
   - The `currentTemp` variable stores the latest temperature value.

2. **LED Logic**:
   - Temperature > 25°C → Red LED ON, status = Heating
   - Temperature < 22°C → Blue LED ON, status = Cooling
   - 22°C ≤ Temperature ≤ 25°C → Green LED ON, status = Stable

3. **Buzzer Logic**:
   - Heating → buzzer beeps quickly (200ms interval)
   - Cooling → buzzer beeps slowly (800ms interval)
   - Stable → buzzer OFF

4. **OLED Display**:
   - Continuously shows temperature and status
   - Updates every sensor read (every 2 seconds)

5. **Web Interface**:
   - ESP32 hosts a web page displaying the latest temperature and status
   - The page refreshes automatically every 2 seconds
   - Users can view real-time data from any browser on the same network

---

# ESP32 Temperature Monitor

Bu layihə ESP32 istifadə edərək temperaturu ölçmək, LED-lərlə vəziyyəti göstərmək, buzzer ilə siqnal vermək və OLED ekran ilə məlumatları vizuallaşdırmaq üçündür. Eyni zamanda veb-server vasitəsilə real-time məlumatları görmək mümkündür.

---

## **Xüsusiyyətlər**

- DHT11 sensoru ilə temperatur ölçmə
- LED indikatorlar:
  - Qırmızı LED → Temperatur yüksək (Heating)
  - Mavi LED → Temperatur aşağı (Cooling)
  - Yaşıl LED → Temperatur stabil
- Aktif buzzer temperatur dəyişikliklərinə görə siqnal verir
- 0.96" OLED ekran üzərində temperatur və status göstərilməsi
- ESP32 web-serveri vasitəsilə real-time məlumatların görüntülənməsi
- Veb səhifə hər 2 saniyədən bir avtomatik yenilənir

---

## **Tələb olunan komponentlər**

- ESP32 board
- DHT11 sensor
- Qırmızı, mavi və yaşıl LED-lər
- Aktif buzzer
- 0.96" OLED ekran (SSD1306)
- Jumper kabellər və breadboard

---

## **Bağlantılar**

| Component | ESP32 Pin |
|-----------|-----------|
| DHT11     | 25        |
| RED LED   | 23        |
| BLUE LED  | 18        |
| GREEN LED | 5         |
| BUZZER    | 19        |
| OLED SDA  | 21 (Wire) |
| OLED SCL  | 22 (Wire) |

> **Qeyd:** SDA və SCL pinləri istifadə etdiyiniz ESP32 board-a görə dəyişə bilər.

---
   
