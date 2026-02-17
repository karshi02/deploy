#include <WiFi.h>
#include <WebServer.h>
#include <esp_now.h>
#include <esp_wifi.h>

/* ===== SENSOR ===== */
#define TRIG_PIN 5
#define ECHO_PIN 18
#define BIN_HEIGHT 95

/* ===== WIFI ===== */
const char* ssid = "iPhone13";
const char* password = "09090909";

/* ===== WEB ===== */
WebServer server(80);

/* ===== STRUCT ===== */
typedef struct {
  uint8_t sender;
  uint8_t percent;
  float latitude;
  float longitude;
  char location[32];
  unsigned long lastUpdate;
} TrashData;

/* ===== GLOBAL VARIABLES ===== */
TrashData node[5];
bool simulatorEnabled = false;

/* ===== SENSOR FUNCTION ===== */
long readDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long d = pulseIn(ECHO_PIN, HIGH, 30000);
  if (d == 0) return BIN_HEIGHT;
  return d * 0.034 / 2;
}

/* ===== HTTP API ENDPOINTS ===== */
void handleUpdate() {
  if (server.hasArg("id") && server.hasArg("percent")) {
    int id = server.arg("id").toInt();
    int percent = server.arg("percent").toInt();
    
    if (id >= 1 && id <= 4) {
      node[id].percent = constrain(percent, 0, 100);
      node[id].sender = id;
      node[id].lastUpdate = millis();
      
      if (server.hasArg("lat") && server.hasArg("lng")) {
        node[id].latitude = server.arg("lat").toFloat();
        node[id].longitude = server.arg("lng").toFloat();
      }
      
      if (server.hasArg("location")) {
        String loc = server.arg("location");
        loc.toCharArray(node[id].location, 32);
      }
      
      Serial.print("✅ Updated Node ");
      Serial.print(id);
      Serial.print(" to ");
      Serial.print(percent);
      Serial.println("%");
      
      server.send(200, "application/json", "{\"status\":\"ok\",\"node\":" + String(id) + ",\"percent\":" + String(percent) + "}");
      return;
    }
  }
  server.send(400, "application/json", "{\"status\":\"error\",\"message\":\"Bad request\"}");
}

void handleAPI() {
  String json = "[";
  for (int i = 1; i <= 4; i++) {
    if (i > 1) json += ",";
    json += "{";
    json += "\"id\":" + String(i) + ",";
    json += "\"percent\":" + String(node[i].percent) + ",";
    json += "\"latitude\":" + String(node[i].latitude, 6) + ",";
    json += "\"longitude\":" + String(node[i].longitude, 6) + ",";
    json += "\"location\":\"" + String(node[i].location) + "\",";
    json += "\"online\":" + String((millis() - node[i].lastUpdate) < 10000 ? "true" : "false") + ",";
    json += "\"lastUpdate\":" + String(node[i].lastUpdate);
    json += "}";
  }
  json += "]";
  
  server.send(200, "application/json", json);
}

void handleSimulate() {
  simulatorEnabled = !simulatorEnabled;
  String message = simulatorEnabled ? "Simulator ENABLED" : "Simulator DISABLED";
  server.send(200, "text/plain", message);
  Serial.println("🔧 " + message);
}

/* ===== WEB CARD ===== */
String card(int id) {
  bool online = (millis() - node[id].lastUpdate) < 10000;
  
  String mapLink = "https://www.google.com/maps?q=" +
                   String(node[id].latitude, 6) + "," +
                   String(node[id].longitude, 6);

  int displayPercent = node[id].percent;
  displayPercent = map(displayPercent, 0, 100, 0, 80);

  String colorClass = "normal";
  if (displayPercent >= 70) colorClass = "full";
  else if (displayPercent >= 50) colorClass = "warning";

  String lastUpdate = "";
  if (node[id].lastUpdate > 0) {
    unsigned long seconds = (millis() - node[id].lastUpdate) / 1000;
    if (seconds < 60) {
      lastUpdate = "<small>อัพเดท: " + String(seconds) + " วินาทีที่แล้ว</small>";
    } else {
      unsigned long minutes = seconds / 60;
      lastUpdate = "<small>อัพเดท: " + String(minutes) + " นาทีที่แล้ว</small>";
    }
  }

  String connectionInfo = "";
  if (id == 1) connectionInfo = "<small>(Local Sensor)</small>";
  else if (id == 2) connectionInfo = "<small>(WiFi HTTP)</small>";

  return
    "<div class='card'>"
    "<h2>" + String(node[id].location) + " " + connectionInfo + "</h2>"
    "<div class='node-id'>Node " + String(id) + "</div>"
    "<div class='bar-container'>"
    "<div class='bar " + colorClass + "' style='width:" + String(displayPercent) + "%'></div>"
    "</div>"
    "<p>ระดับขยะ: <b class='percent'>" + String(displayPercent) + "%</b></p>"
    "<p>พิกัด: " + String(node[id].latitude,6) + ", " +
    String(node[id].longitude,6) + "</p>"
    "<p class='status " + String(online?"on":"off") + "'>" +
    (online?"🟢 ONLINE":"🔴 OFFLINE") + "</p>"
    + lastUpdate +
    "<a href='" + mapLink + "' target='_blank'>📍 นำทาง</a>"
    "</div>";
}

/* ===== WEB ROOT ===== */
void handleRoot() {
  String html =
  "<!DOCTYPE html><html><head>"
  "<meta charset='UTF-8'>"
  "<meta name='viewport' content='width=device-width, initial-scale=1.0'>"
  "<title>Smart Trash Dashboard</title>"
  "<style>"
  "body{font-family:'Segoe UI',sans-serif;background:linear-gradient(135deg, #667eea 0%, #764ba2 100%);margin:0;padding:20px;min-height:100vh}"
  ".container{max-width:1200px;margin:0 auto}"
  "h1{color:white;text-align:center;margin-bottom:30px;text-shadow:2px 2px 4px rgba(0,0,0,0.3)}"
  ".card{background:rgba(255,255,255,0.95);border-radius:15px;padding:20px;margin-bottom:20px;box-shadow:0 10px 30px rgba(0,0,0,0.2);transition:transform 0.3s}"
  ".card:hover{transform:translateY(-5px)}"
  ".node-id{background:#3498db;color:white;display:inline-block;padding:3px 10px;border-radius:20px;font-size:0.9em;margin-bottom:10px}"
  ".bar-container{background:#ecf0f1;height:25px;border-radius:12px;margin:15px 0;overflow:hidden}"
  ".bar{height:100%;border-radius:12px;transition:width 0.5s}"
  ".normal{background:linear-gradient(90deg, #2ecc71, #1abc9c)}"
  ".warning{background:linear-gradient(90deg, #f39c12, #e67e22)}"
  ".full{background:linear-gradient(90deg, #e74c3c, #c0392b)}"
  ".on{color:#27ae60;font-weight:bold;font-size:1.1em}"
  ".off{color:#e74c3c;font-weight:bold;font-size:1.1em}"
  "a{display:inline-block;background:#3498db;color:white;padding:10px 20px;border-radius:8px;text-decoration:none;margin-top:15px;transition:background 0.3s}"
  "a:hover{background:#2980b9}"
  ".grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(300px,1fr));gap:20px}"
  ".info-box{background:rgba(255,255,255,0.95);padding:20px;border-radius:15px;margin-bottom:30px;box-shadow:0 10px 30px rgba(0,0,0,0.1)}"
  "small{color:#7f8c8d;font-size:0.9em}"
  ".controls{margin-top:20px;text-align:center}"
  ".btn{background:#9b59b6;color:white;border:none;padding:10px 20px;border-radius:8px;cursor:pointer;margin:5px;font-size:1em}"
  ".btn:hover{background:#8e44ad}"
  "</style>"
  "<script>"
  "function updateData() {"
  "  fetch('/api')"
  "    .then(response => response.json())"
  "    .then(data => {"
  "      data.forEach(node => {"
  "        const elem = document.getElementById('node' + node.id);"
  "        if(elem) {"
  "          const percent = Math.min(80, node.percent);"
  "          elem.querySelector('.bar').style.width = percent + '%';"
  "          elem.querySelector('.percent').textContent = percent + '%';"
  "          elem.querySelector('.status').textContent = node.online ? '🟢 ONLINE' : '🔴 OFFLINE';"
  "          elem.querySelector('.status').className = 'status ' + (node.online ? 'on' : 'off');"
  "          "
  "          // อัพเดทเวลาที่แล้ว"
  "          const timeElem = elem.querySelector('.last-update');"
  "          if(timeElem) {"
  "            const seconds = Math.floor((Date.now() - node.lastUpdate) / 1000);"
  "            if(seconds < 10) {"
  "              timeElem.textContent = 'อัพเดทเมื่อสักครู่นี้';"
  "            } else if(seconds < 60) {"
  "              timeElem.textContent = 'อัพเดท: ' + seconds + ' วินาทีที่แล้ว';"
  "            } else {"
  "              const minutes = Math.floor(seconds / 60);"
  "              timeElem.textContent = 'อัพเดท: ' + minutes + ' นาทีที่แล้ว';"
  "            }"
  "          }"
  "        }"
  "      });"
  "    })"
  "    .catch(error => console.error('Error:', error));"
  "}"
  
  "function simulateData() {"
  "  fetch('/simulate')"
  "    .then(response => response.text())"
  "    .then(text => {"
  "      document.getElementById('simStatus').textContent = text;"
  "    });"
  "}"
  
  "function testNode2() {"
  "  const percent = Math.floor(Math.random() * 100);"
  "  fetch('/update?id=2&percent=' + percent + '&lat=16.198365&lng=103.273233&location=สนาม3')"
  "    .then(response => response.json())"
  "    .then(data => {"
  "      alert('Tested Node 2: ' + percent + '%');"
  "      updateData();"
  "    });"
  "}"
  
  "setInterval(updateData, 2000);"
  "window.onload = updateData;"
  "</script>"
  "</head><body>"
  "<div class='container'>"
  "<h1>🗑️ Smart Trash Dashboard</h1>"
  "<div class='info-box'>"
  "<p><b>ESP32 IP:</b> " + WiFi.localIP().toString() + "</p>"
  "<p><b>สถานะ:</b> <span id='status'>พร้อมใช้งาน</span></p>"
  "<p><b>Simulator:</b> <span id='simStatus'>Disabled</span></p>"
  "<div class='controls'>"
  "<button class='btn' onclick='simulateData()'>Toggle Simulator</button>"
  "<button class='btn' onclick='testNode2()'>Test Node 2</button>"
  "</div>"
  "</div>"
  "<div class='grid'>";

  for (int i = 1; i <= 4; i++) {
    html += "<div class='card' id='node" + String(i) + "'>" + card(i) + "</div>";
  }

  html += 
    "</div>"
    "<div style='text-align:center;color:white;margin-top:30px'>"
    "<small>อัพเดทอัตโนมัติทุก 2 วินาที | " + String(millis() / 1000) + "s</small>"
    "</div>"
    "</div></body></html>";
  server.send(200, "text/html", html);
}

/* ===== SIMULATOR ===== */
void simulateSensorData() {
  static unsigned long lastSimulation = 0;
  
  if (!simulatorEnabled || (millis() - lastSimulation < 5000)) {
    return;
  }
  
  // สุ่มข้อมูลสำหรับ Node 2-4 ถ้าไม่ได้รับข้อมูลมานานกว่า 30 วินาที
  for (int i = 2; i <= 4; i++) {
    if (millis() - node[i].lastUpdate > 30000) {
      int randomPercent = random(10, 90);
      node[i].percent = randomPercent;
      node[i].lastUpdate = millis() - random(1000, 10000); // ทำให้ดูเหมือนเพิ่งอัพเดท
      
      Serial.print("🎲 Simulated Node ");
      Serial.print(i);
      Serial.print(": ");
      Serial.print(randomPercent);
      Serial.println("%");
    }
  }
  
  lastSimulation = millis();
}

/* ===== SETUP ===== */
void setup() {
  Serial.begin(115200);
  delay(1000);
  
  Serial.println("\n==================================");
  Serial.println("       NODE 1 - WEB SERVER");
  Serial.println("==================================");
  Serial.println("Location: โรงยิม 1");
  Serial.println("==================================\n");
  
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  digitalWrite(TRIG_PIN, LOW);
  
  // เชื่อมต่อ WiFi
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  
  Serial.print("Connecting to WiFi");
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 30) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n✅ WiFi Connected!");
    Serial.print("📱 IP Address: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("\n❌ WiFi Connection Failed");
  }
  
  // ตั้งค่าข้อมูลเริ่มต้น
  randomSeed(analogRead(0)); // สำหรับ random simulator
  
  for (int i = 1; i <= 4; i++) {
    node[i].sender = i;
    node[i].percent = 0;
    node[i].lastUpdate = millis() - 60000; // เริ่มต้นแบบออฟไลน์
  }
  
  // ข้อมูลตำแหน่ง
  node[1].latitude = 16.199183;
  node[1].longitude = 103.273303;
  strcpy(node[1].location, "โรงยิม 1");
  
  node[2].latitude = 16.198365;
  node[2].longitude = 103.273233;
  strcpy(node[2].location, "สนาม 3");
  
  node[3].latitude = 16.199800;
  node[3].longitude = 103.274200;
  strcpy(node[3].location, "โรงอาหาร");
  
  node[4].latitude = 16.200100;
  node[4].longitude = 103.274600;
  strcpy(node[4].location, "สนามกีฬา");
  
  // ตั้งค่าเว็บเซิร์ฟเวอร์
  server.on("/", handleRoot);
  server.on("/api", handleAPI);
  server.on("/update", handleUpdate);
  server.on("/simulate", handleSimulate);
  server.begin();
  
  Serial.println("\n✅ Web Server Started");
  Serial.println("🌐 Open: http://" + WiFi.localIP().toString());
  Serial.println("\n📡 Endpoints:");
  Serial.println("  /           - Dashboard");
  Serial.println("  /api        - JSON data");
  Serial.println("  /update     - Update node (id, percent, lat, lng, location)");
  Serial.println("  /simulate   - Toggle simulator");
  Serial.println("\n⚡ System Ready!");
}

/* ===== LOOP ===== */
void loop() {
  server.handleClient();
  
  static unsigned long lastSensorUpdate = 0;
  static unsigned long lastStatus = 0;
  
  // อ่านเซนเซอร์ Node 1 ทุก 2 วินาที
  if (millis() - lastSensorUpdate >= 2000) {
    long distance = readDistance();
    int percent = map(distance, BIN_HEIGHT, 5, 0, 100);
    percent = constrain(percent, 0, 100);
    
    node[1].percent = percent;
    node[1].lastUpdate = millis();
    
    Serial.print("📊 Node 1: ");
    Serial.print(distance);
    Serial.print("cm = ");
    Serial.print(percent);
    Serial.println("%");
    
    lastSensorUpdate = millis();
  }
  
  // Simulate data ถ้าต้องการ
  simulateSensorData();
  
  // แสดงสถานะทุก 15 วินาที
  if (millis() - lastStatus >= 15000) {
    Serial.println("\n📡 SYSTEM STATUS:");
    Serial.println("IP: " + WiFi.localIP().toString());
    
    for (int i = 1; i <= 4; i++) {
      unsigned long seconds = (millis() - node[i].lastUpdate) / 1000;
      Serial.print("Node ");
      Serial.print(i);
      Serial.print(": ");
      Serial.print(node[i].percent);
      Serial.print("% | ");
      
      if (seconds < 10) {
        Serial.print("🟢 ");
      } else if (seconds < 30) {
        Serial.print("🟡 ");
      } else {
        Serial.print("🔴 ");
      }
      
      if (seconds < 60) {
        Serial.print(seconds);
        Serial.println("s ago");
      } else {
        Serial.print(seconds / 60);
        Serial.print("m ");
        Serial.print(seconds % 60);
        Serial.println("s ago");
      }
    }
    
    if (simulatorEnabled) {
      Serial.println("🎲 Simulator: ACTIVE");
    }
    
    lastStatus = millis();
  }
  
  delay(10);
}