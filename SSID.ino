// // // // // // // #include <WiFi.h>
// // // // // // // #include <WebServer.h>
// // // // // // // #include <esp_now.h>
// // // // // // // #include <esp_wifi.h>

// // // // // // // /* ===== SENSOR ===== */
// // // // // // // #define TRIG_PIN 5
// // // // // // // #define ECHO_PIN 18
// // // // // // // #define BIN_HEIGHT 95

// // // // // // // /* ===== WIFI ===== */
// // // // // // // const char* ssid = "iPhone13";
// // // // // // // const char* password = "09090909";

// // // // // // // /* ===== WEB ===== */
// // // // // // // WebServer server(80);

// // // // // // // /* ===== STRUCT ===== */
// // // // // // // typedef struct {
// // // // // // //   uint8_t sender;
// // // // // // //   uint8_t percent;
// // // // // // //   float latitude;
// // // // // // //   float longitude;
// // // // // // //   char location[32];
// // // // // // //   unsigned long lastUpdate;
// // // // // // //   bool alertActive;      // สถานะแจ้งเตือน
// // // // // // //   unsigned long lastAlertTime;  // เวลาที่แจ้งเตือนล่าสุด
// // // // // // // } TrashData;

// // // // // // // /* ===== GLOBAL VARIABLES ===== */
// // // // // // // TrashData node[5];
// // // // // // // bool simulatorEnabled = false;
// // // // // // // bool globalAlertActive = false;  // สถานะแจ้งเตือนโดยรวม

// // // // // // // /* ===== SENSOR FUNCTION ===== */
// // // // // // // long readDistance() {
// // // // // // //   digitalWrite(TRIG_PIN, LOW);
// // // // // // //   delayMicroseconds(2);
// // // // // // //   digitalWrite(TRIG_PIN, HIGH);
// // // // // // //   delayMicroseconds(10);
// // // // // // //   digitalWrite(TRIG_PIN, LOW);

// // // // // // //   long d = pulseIn(ECHO_PIN, HIGH, 30000);
// // // // // // //   if (d == 0) return BIN_HEIGHT;
// // // // // // //   return d * 0.034 / 2;
// // // // // // // }

// // // // // // // /* ===== HTTP API ENDPOINTS ===== */
// // // // // // // void handleUpdate() {
// // // // // // //   if (server.hasArg("id") && server.hasArg("percent")) {
// // // // // // //     int id = server.arg("id").toInt();
// // // // // // //     int percent = server.arg("percent").toInt();
    
// // // // // // //     if (id >= 1 && id <= 4) {
// // // // // // //       node[id].percent = constrain(percent, 0, 100);
// // // // // // //       node[id].sender = id;
// // // // // // //       node[id].lastUpdate = millis();
      
// // // // // // //       if (server.hasArg("lat") && server.hasArg("lng")) {
// // // // // // //         node[id].latitude = server.arg("lat").toFloat();
// // // // // // //         node[id].longitude = server.arg("lng").toFloat();
// // // // // // //       }
      
// // // // // // //       if (server.hasArg("location")) {
// // // // // // //         String loc = server.arg("location");
// // // // // // //         loc.toCharArray(node[id].location, 32);
// // // // // // //       }
      
// // // // // // //       Serial.print("✅ Updated Node ");
// // // // // // //       Serial.print(id);
// // // // // // //       Serial.print(" to ");
// // // // // // //       Serial.print(percent);
// // // // // // //       Serial.println("%");
      
// // // // // // //       server.send(200, "application/json", "{\"status\":\"ok\",\"node\":" + String(id) + ",\"percent\":" + String(percent) + "}");
// // // // // // //       return;
// // // // // // //     }
// // // // // // //   }
// // // // // // //   server.send(400, "application/json", "{\"status\":\"error\",\"message\":\"Bad request\"}");
// // // // // // // }

// // // // // // // void handleAPI() {
// // // // // // //   String json = "[";
// // // // // // //   for (int i = 1; i <= 4; i++) {
// // // // // // //     if (i > 1) json += ",";
// // // // // // //     json += "{";
// // // // // // //     json += "\"id\":" + String(i) + ",";
// // // // // // //     json += "\"percent\":" + String(node[i].percent) + ",";
// // // // // // //     json += "\"latitude\":" + String(node[i].latitude, 6) + ",";
// // // // // // //     json += "\"longitude\":" + String(node[i].longitude, 6) + ",";
// // // // // // //     json += "\"location\":\"" + String(node[i].location) + "\",";
// // // // // // //     json += "\"online\":" + String((millis() - node[i].lastUpdate) < 10000 ? "true" : "false") + ",";
// // // // // // //     json += "\"alertActive\":" + String(node[i].alertActive ? "true" : "false") + ",";
// // // // // // //     json += "\"lastUpdate\":" + String(node[i].lastUpdate);
// // // // // // //     json += "}";
// // // // // // //   }
// // // // // // //   json += "]";
  
// // // // // // //   server.send(200, "application/json", json);
// // // // // // // }

// // // // // // // void handleSimulate() {
// // // // // // //   simulatorEnabled = !simulatorEnabled;
// // // // // // //   String message = simulatorEnabled ? "Simulator ENABLED" : "Simulator DISABLED";
// // // // // // //   server.send(200, "text/plain", message);
// // // // // // //   Serial.println("🔧 " + message);
// // // // // // // }

// // // // // // // void handleClearAlerts() {
// // // // // // //   for (int i = 1; i <= 4; i++) {
// // // // // // //     node[i].alertActive = false;
// // // // // // //   }
// // // // // // //   globalAlertActive = false;
// // // // // // //   server.send(200, "text/plain", "Alerts cleared");
// // // // // // //   Serial.println("🔔 All alerts cleared");
// // // // // // // }

// // // // // // // /* ===== CHECK AND SEND ALERTS ===== */
// // // // // // // void checkAndSendAlerts() {
// // // // // // //   static unsigned long lastAlertCheck = 0;
  
// // // // // // //   if (millis() - lastAlertCheck < 10000) { // ตรวจสอบทุก 10 วินาที
// // // // // // //     return;
// // // // // // //   }
  
// // // // // // //   globalAlertActive = false;
// // // // // // //   bool anyAlert = false;
  
// // // // // // //   for (int i = 1; i <= 4; i++) {
// // // // // // //     if (node[i].percent >= 85) {
// // // // // // //       if (!node[i].alertActive || (millis() - node[i].lastAlertTime > 300000)) { // 5 นาที
// // // // // // //         node[i].alertActive = true;
// // // // // // //         node[i].lastAlertTime = millis();
// // // // // // //         globalAlertActive = true;
// // // // // // //         anyAlert = true;
        
// // // // // // //         Serial.print("🚨 ALERT: Node ");
// // // // // // //         Serial.print(i);
// // // // // // //         Serial.print(" (");
// // // // // // //         Serial.print(node[i].location);
// // // // // // //         Serial.print(") is ");
// // // // // // //         Serial.print(node[i].percent);
// // // // // // //         Serial.println("% FULL!");
        
// // // // // // //         // แสดงบน Serial Monitor
// // // // // // //         Serial.println("==================================");
// // // // // // //         Serial.println("         🚨 TRASH ALERT 🚨");
// // // // // // //         Serial.println("==================================");
// // // // // // //         Serial.print("Location: ");
// // // // // // //         Serial.println(node[i].location);
// // // // // // //         Serial.print("Node: ");
// // // // // // //         Serial.println(i);
// // // // // // //         Serial.print("Level: ");
// // // // // // //         Serial.print(node[i].percent);
// // // // // // //         Serial.println("%");
// // // // // // //         Serial.print("Coordinates: ");
// // // // // // //         Serial.print(node[i].latitude, 6);
// // // // // // //         Serial.print(", ");
// // // // // // //         Serial.println(node[i].longitude, 6);
// // // // // // //         Serial.println("==================================");
// // // // // // //       }
// // // // // // //     } else if (node[i].percent < 70) {
// // // // // // //       if (node[i].alertActive) {
// // // // // // //         node[i].alertActive = false;
// // // // // // //         Serial.print("✅ Alert cleared for Node ");
// // // // // // //         Serial.println(i);
// // // // // // //       }
// // // // // // //     }
// // // // // // //   }
  
// // // // // // //   if (anyAlert) {
// // // // // // //     Serial.println("⚠️  Check dashboard for more details!");
// // // // // // //   }
  
// // // // // // //   lastAlertCheck = millis();
// // // // // // // }

// // // // // // // /* ===== WEB CARD ===== */
// // // // // // // String card(int id) {
// // // // // // //   bool online = (millis() - node[id].lastUpdate) < 10000;
  
// // // // // // //   String mapLink = "https://www.google.com/maps?q=" +
// // // // // // //                    String(node[id].latitude, 6) + "," +
// // // // // // //                    String(node[id].longitude, 6);

// // // // // // //   int displayPercent = node[id].percent;
// // // // // // //   displayPercent = map(displayPercent, 0, 100, 0, 80);

// // // // // // //   String colorClass = "normal";
// // // // // // //   String alertBadge = "";
// // // // // // //   if (node[id].percent >= 85) {
// // // // // // //     colorClass = "alert";
// // // // // // //     alertBadge = "<div class='alert-badge'>🚨 เต็ม!</div>";
// // // // // // //   } else if (displayPercent >= 70) {
// // // // // // //     colorClass = "full";
// // // // // // //   } else if (displayPercent >= 50) {
// // // // // // //     colorClass = "warning";
// // // // // // //   }

// // // // // // //   String lastUpdate = "";
// // // // // // //   if (node[id].lastUpdate > 0) {
// // // // // // //     unsigned long seconds = (millis() - node[id].lastUpdate) / 1000;
// // // // // // //     if (seconds < 60) {
// // // // // // //       lastUpdate = "<small>อัพเดท: " + String(seconds) + " วินาทีที่แล้ว</small>";
// // // // // // //     } else {
// // // // // // //       unsigned long minutes = seconds / 60;
// // // // // // //       lastUpdate = "<small>อัพเดท: " + String(minutes) + " นาทีที่แล้ว</small>";
// // // // // // //     }
// // // // // // //   }

// // // // // // //   String connectionInfo = "";
// // // // // // //   if (id == 1) connectionInfo = "<small>(Local Sensor)</small>";
// // // // // // //   else if (id == 2) connectionInfo = "<small>(WiFi HTTP)</small>";

// // // // // // //   return
// // // // // // //     "<div class='card " + String(node[id].alertActive ? "alert-card" : "") + "'>" +
// // // // // // //     alertBadge +
// // // // // // //     "<h2>" + String(node[id].location) + " " + connectionInfo + "</h2>"
// // // // // // //     "<div class='node-id'>Node " + String(id) + "</div>"
// // // // // // //     "<div class='bar-container'>"
// // // // // // //     "<div class='bar " + colorClass + "' style='width:" + String(displayPercent) + "%'></div>"
// // // // // // //     "</div>"
// // // // // // //     "<p>ระดับขยะ: <b class='percent'>" + String(node[id].percent) + "%</b></p>"
// // // // // // //     "<p>พิกัด: " + String(node[id].latitude,6) + ", " +
// // // // // // //     String(node[id].longitude,6) + "</p>"
// // // // // // //     "<p class='status " + String(online?"on":"off") + "'>" +
// // // // // // //     (online?"🟢 ONLINE":"🔴 OFFLINE") + "</p>"
// // // // // // //     + lastUpdate +
// // // // // // //     "<a href='" + mapLink + "' target='_blank'>📍 นำทาง</a>"
// // // // // // //     "</div>";
// // // // // // // }

// // // // // // // /* ===== WEB ROOT ===== */
// // // // // // // void handleRoot() {
// // // // // // //   // ตรวจสอบสถานะแจ้งเตือน
// // // // // // //   String alertMessage = "";
// // // // // // //   String alertStyle = "";
// // // // // // //   String alertNodes = "";
// // // // // // //   int alertCount = 0;
  
// // // // // // //   for (int i = 1; i <= 4; i++) {
// // // // // // //     if (node[i].percent >= 85) {
// // // // // // //       if (alertCount > 0) alertNodes += ", ";
// // // // // // //       alertNodes += "Node " + String(i) + " (" + String(node[i].location) + ")";
// // // // // // //       alertCount++;
// // // // // // //     }
// // // // // // //   }
  
// // // // // // //   if (alertCount > 0) {
// // // // // // //     alertMessage = "<div class='global-alert'>"
// // // // // // //                    "<h3>🚨 เตือน! ขยะเต็มแล้ว 🚨</h3>"
// // // // // // //                    "<p><b>" + String(alertCount) + " จุดที่ต้องเก็บขยะ:</b> " + alertNodes + "</p>"
// // // // // // //                    "<p>โปรดดำเนินการเก็บขยะโดยเร็ว</p>"
// // // // // // //                    "<button onclick='clearAlerts()' class='alert-btn'>เคลียร์การแจ้งเตือน</button>"
// // // // // // //                    "</div>";
// // // // // // //     alertStyle = "body { animation: alertBackground 2s infinite; }";
// // // // // // //   }

// // // // // // //   String html =
// // // // // // //   "<!DOCTYPE html><html><head>"
// // // // // // //   "<meta charset='UTF-8'>"
// // // // // // //   "<meta name='viewport' content='width=device-width, initial-scale=1.0'>"
// // // // // // //   "<title>Smart Trash Dashboard</title>"
// // // // // // //   "<style>"
// // // // // // //   "body{font-family:'Segoe UI',sans-serif;background:linear-gradient(135deg, #667eea 0%, #764ba2 100%);margin:0;padding:20px;min-height:100vh}"
// // // // // // //   ".container{max-width:1200px;margin:0 auto}"
// // // // // // //   "h1{color:white;text-align:center;margin-bottom:30px;text-shadow:2px 2px 4px rgba(0,0,0,0.3)}"
// // // // // // //   ".card{background:rgba(255,255,255,0.95);border-radius:15px;padding:20px;margin-bottom:20px;box-shadow:0 10px 30px rgba(0,0,0,0.2);transition:transform 0.3s;position:relative}"
// // // // // // //   ".card:hover{transform:translateY(-5px)}"
// // // // // // //   ".alert-card{border:3px solid #ff4757;animation:pulse 1.5s infinite}"
// // // // // // //   ".node-id{background:#3498db;color:white;display:inline-block;padding:3px 10px;border-radius:20px;font-size:0.9em;margin-bottom:10px}"
// // // // // // //   ".bar-container{background:#ecf0f1;height:25px;border-radius:12px;margin:15px 0;overflow:hidden}"
// // // // // // //   ".bar{height:100%;border-radius:12px;transition:width 0.5s}"
// // // // // // //   ".normal{background:linear-gradient(90deg, #2ecc71, #1abc9c)}"
// // // // // // //   ".warning{background:linear-gradient(90deg, #f39c12, #e67e22)}"
// // // // // // //   ".full{background:linear-gradient(90deg, #e74c3c, #c0392b)}"
// // // // // // //   ".alert{background:linear-gradient(90deg, #ff3838, #ff0000);animation:pulse 1s infinite}"
// // // // // // //   ".on{color:#27ae60;font-weight:bold;font-size:1.1em}"
// // // // // // //   ".off{color:#e74c3c;font-weight:bold;font-size:1.1em}"
// // // // // // //   "a{display:inline-block;background:#3498db;color:white;padding:10px 20px;border-radius:8px;text-decoration:none;margin-top:15px;transition:background 0.3s}"
// // // // // // //   "a:hover{background:#2980b9}"
// // // // // // //   ".grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(300px,1fr));gap:20px}"
// // // // // // //   ".info-box{background:rgba(255,255,255,0.95);padding:20px;border-radius:15px;margin-bottom:30px;box-shadow:0 10px 30px rgba(0,0,0,0.1)}"
// // // // // // //   "small{color:#7f8c8d;font-size:0.9em}"
// // // // // // //   ".controls{margin-top:20px;text-align:center}"
// // // // // // //   ".btn{background:#9b59b6;color:white;border:none;padding:10px 20px;border-radius:8px;cursor:pointer;margin:5px;font-size:1em}"
// // // // // // //   ".btn:hover{background:#8e44ad}"
// // // // // // //   ".global-alert{background:linear-gradient(135deg, #ff7676, #ff3838);color:white;padding:20px;border-radius:15px;margin-bottom:30px;text-align:center;animation:pulse 2s infinite;box-shadow:0 10px 30px rgba(255,56,56,0.4)}"
// // // // // // //   ".alert-btn{background:white;color:#ff3838;border:none;padding:10px 20px;border-radius:8px;cursor:pointer;margin-top:15px;font-weight:bold;font-size:1em}"
// // // // // // //   ".alert-btn:hover{background:#f8f8f8}"
// // // // // // //   ".alert-badge{position:absolute;top:10px;right:10px;background:#ff3838;color:white;padding:5px 10px;border-radius:15px;font-size:0.8em;font-weight:bold;animation:pulse 1s infinite}"
  
// // // // // // //   "@keyframes pulse{"
// // // // // // //   "0%{transform:scale(1);box-shadow:0 0 0 0 rgba(255,56,56,0.7)}"
// // // // // // //   "70%{transform:scale(1.02);box-shadow:0 0 0 10px rgba(255,56,56,0)}"
// // // // // // //   "100%{transform:scale(1);box-shadow:0 0 0 0 rgba(255,56,56,0)}"
// // // // // // //   "}"
  
// // // // // // //   "@keyframes alertBackground{"
// // // // // // //   "0%{background:linear-gradient(135deg, #667eea 0%, #764ba2 100%)}"
// // // // // // //   "50%{background:linear-gradient(135deg, #ff7676 0%, #ff3838 100%)}"
// // // // // // //   "100%{background:linear-gradient(135deg, #667eea 0%, #764ba2 100%)}"
// // // // // // //   "}"
// // // // // // //   "</style>"
// // // // // // //   "<script>"
// // // // // // //   "function updateData() {"
// // // // // // //   "  fetch('/api')"
// // // // // // //   "    .then(response => response.json())"
// // // // // // //   "    .then(data => {"
// // // // // // //   "      let hasAlert = false;"
// // // // // // //   "      let alertNodes = [];"
// // // // // // //   "      "
// // // // // // //   "      data.forEach(node => {"
// // // // // // //   "        const elem = document.getElementById('node' + node.id);"
// // // // // // //   "        if(elem) {"
// // // // // // //   "          const percent = Math.min(80, node.percent);"
// // // // // // //   "          elem.querySelector('.bar').style.width = percent + '%';"
// // // // // // //   "          elem.querySelector('.percent').textContent = node.percent + '%';"
// // // // // // //   "          elem.querySelector('.status').textContent = node.online ? '🟢 ONLINE' : '🔴 OFFLINE';"
// // // // // // //   "          elem.querySelector('.status').className = 'status ' + (node.online ? 'on' : 'off');"
// // // // // // //   "          "
// // // // // // //   "          // อัพเดทสถานะแจ้งเตือน"
// // // // // // //   "          if(node.percent >= 85) {"
// // // // // // //   "            elem.classList.add('alert-card');"
// // // // // // //   "            if(!elem.querySelector('.alert-badge')) {"
// // // // // // //   "              const badge = document.createElement('div');"
// // // // // // //   "              badge.className = 'alert-badge';"
// // // // // // //   "              badge.textContent = '🚨 เต็ม!';"
// // // // // // //   "              elem.prepend(badge);"
// // // // // // //   "            }"
// // // // // // //   "            hasAlert = true;"
// // // // // // //   "            alertNodes.push('Node ' + node.id + ' (' + node.location + ')');"
// // // // // // //   "          } else {"
// // // // // // //   "            elem.classList.remove('alert-card');"
// // // // // // //   "            const badge = elem.querySelector('.alert-badge');"
// // // // // // //   "            if(badge) badge.remove();"
// // // // // // //   "          }"
// // // // // // //   "        }"
// // // // // // //   "      });"
// // // // // // //   "      "
// // // // // // //   "      // แสดงข้อความเตือนส่วนกลาง"
// // // // // // //   "      const alertDiv = document.getElementById('globalAlert');"
// // // // // // //   "      if(hasAlert) {"
// // // // // // //   "        if(!alertDiv) {"
// // // // // // //   "          const container = document.querySelector('.container');"
// // // // // // //   "          const alertHTML = '<div id=\"globalAlert\" class=\"global-alert\">' +"
// // // // // // //   "            '<h3>🚨 เตือน! ขยะเต็มแล้ว 🚨</h3>' +"
// // // // // // //   "            '<p><b>' + alertNodes.length + ' จุดที่ต้องเก็บขยะ:</b> ' + alertNodes.join(', ') + '</p>' +"
// // // // // // //   "            '<p>โปรดดำเนินการเก็บขยะโดยเร็ว</p>' +"
// // // // // // //   "            '<button onclick=\"clearAlerts()\" class=\"alert-btn\">เคลียร์การแจ้งเตือน</button>' +"
// // // // // // //   "            '</div>';"
// // // // // // //   "          container.insertAdjacentHTML('afterbegin', alertHTML);"
// // // // // // //   "        } else {"
// // // // // // //   "          alertDiv.querySelector('p:nth-child(2)').innerHTML = '<b>' + alertNodes.length + ' จุดที่ต้องเก็บขยะ:</b> ' + alertNodes.join(', ');"
// // // // // // //   "        }"
// // // // // // //   "      } else if(alertDiv) {"
// // // // // // //   "        alertDiv.remove();"
// // // // // // //   "      }"
// // // // // // //   "    })"
// // // // // // //   "    .catch(error => console.error('Error:', error));"
// // // // // // //   "}"
  
// // // // // // //   "function clearAlerts() {"
// // // // // // //   "  fetch('/clearalerts')"
// // // // // // //   "    .then(response => response.text())"
// // // // // // //   "    .then(text => {"
// // // // // // //   "      alert('เคลียร์การแจ้งเตือนแล้ว');"
// // // // // // //   "      updateData();"
// // // // // // //   "    });"
// // // // // // //   "}"
  
// // // // // // //   "function simulateData() {"
// // // // // // //   "  fetch('/simulate')"
// // // // // // //   "    .then(response => response.text())"
// // // // // // //   "    .then(text => {"
// // // // // // //   "      document.getElementById('simStatus').textContent = text;"
// // // // // // //   "    });"
// // // // // // //   "}"
  
// // // // // // //   "function testNode2() {"
// // // // // // //   "  const percent = Math.floor(Math.random() * 100);"
// // // // // // //   "  fetch('/update?id=2&percent=' + percent + '&lat=16.198365&lng=103.273233&location=สนาม3')"
// // // // // // //   "    .then(response => response.json())"
// // // // // // //   "    .then(data => {"
// // // // // // //   "      alert('Tested Node 2: ' + percent + '%');"
// // // // // // //   "      updateData();"
// // // // // // //   "    });"
// // // // // // //   "}"
  
// // // // // // //   "function testAlert() {"
// // // // // // //   "  fetch('/update?id=1&percent=90&lat=16.199183&lng=103.273303&location=โรงยิม1')"
// // // // // // //   "    .then(response => response.json())"
// // // // // // //   "    .then(data => {"
// // // // // // //   "      alert('Test Alert: Node 1 at 90%');"
// // // // // // //   "      updateData();"
// // // // // // //   "    });"
// // // // // // //   "}"
  
// // // // // // //   "setInterval(updateData, 2000);"
// // // // // // //   "window.onload = updateData;"
// // // // // // //   "</script>"
// // // // // // //   "</head><body>"
// // // // // // //   "<div class='container'>"
// // // // // // //   "<h1>🗑️ Smart Trash Dashboard</h1>"
// // // // // // //   "<div class='info-box'>"
// // // // // // //   "<p><b>ESP32 IP:</b> " + WiFi.localIP().toString() + "</p>"
// // // // // // //   "<p><b>สถานะ:</b> <span id='status'>พร้อมใช้งาน</span></p>"
// // // // // // //   "<p><b>Simulator:</b> <span id='simStatus'>Disabled</span></p>"
// // // // // // //   "<div class='controls'>"
// // // // // // //   "<button class='btn' onclick='simulateData()'>Toggle Simulator</button>"
// // // // // // //   "<button class='btn' onclick='testNode2()'>Test Node 2</button>"
// // // // // // //   "<button class='btn' onclick='testAlert()' style='background:#ff3838'>Test Alert</button>"
// // // // // // //   "</div>"
// // // // // // //   "</div>" +
// // // // // // //   alertMessage +
// // // // // // //   "<div class='grid'>";

// // // // // // //   for (int i = 1; i <= 4; i++) {
// // // // // // //     html += "<div class='card' id='node" + String(i) + "'>" + card(i) + "</div>";
// // // // // // //   }

// // // // // // //   html += 
// // // // // // //     "</div>"
// // // // // // //     "<div style='text-align:center;color:white;margin-top:30px'>"
// // // // // // //     "<small>อัพเดทอัตโนมัติทุก 2 วินาที | " + String(millis() / 1000) + "s</small><br>"
// // // // // // //     "<small>ระบบแจ้งเตือน: ขยะเกิน 85% จะแจ้งเตือนทันที</small>"
// // // // // // //     "</div>"
// // // // // // //     "</div></body></html>";
// // // // // // //   server.send(200, "text/html", html);
// // // // // // // }

// // // // // // // /* ===== SIMULATOR ===== */
// // // // // // // void simulateSensorData() {
// // // // // // //   static unsigned long lastSimulation = 0;
  
// // // // // // //   if (!simulatorEnabled || (millis() - lastSimulation < 5000)) {
// // // // // // //     return;
// // // // // // //   }
  
// // // // // // //   // สุ่มข้อมูลสำหรับ Node 2-4 ถ้าไม่ได้รับข้อมูลมานานกว่า 30 วินาที
// // // // // // //   for (int i = 2; i <= 4; i++) {
// // // // // // //     if (millis() - node[i].lastUpdate > 30000) {
// // // // // // //       int randomPercent = random(10, 90);
// // // // // // //       node[i].percent = randomPercent;
// // // // // // //       node[i].lastUpdate = millis() - random(1000, 10000); // ทำให้ดูเหมือนเพิ่งอัพเดท
      
// // // // // // //       Serial.print("🎲 Simulated Node ");
// // // // // // //       Serial.print(i);
// // // // // // //       Serial.print(": ");
// // // // // // //       Serial.print(randomPercent);
// // // // // // //       Serial.println("%");
// // // // // // //     }
// // // // // // //   }
  
// // // // // // //   lastSimulation = millis();
// // // // // // // }

// // // // // // // /* ===== SETUP ===== */
// // // // // // // void setup() {
// // // // // // //   Serial.begin(115200);
// // // // // // //   delay(1000);
  
// // // // // // //   Serial.println("\n==================================");
// // // // // // //   Serial.println("       NODE 1 - WEB SERVER");
// // // // // // //   Serial.println("==================================");
// // // // // // //   Serial.println("Location: โรงยิม 1");
// // // // // // //   Serial.println("==================================\n");
  
// // // // // // //   pinMode(TRIG_PIN, OUTPUT);
// // // // // // //   pinMode(ECHO_PIN, INPUT);
// // // // // // //   digitalWrite(TRIG_PIN, LOW);
  
// // // // // // //   // เชื่อมต่อ WiFi
// // // // // // //   WiFi.mode(WIFI_STA);
// // // // // // //   WiFi.begin(ssid, password);
  
// // // // // // //   Serial.print("Connecting to WiFi");
// // // // // // //   int attempts = 0;
// // // // // // //   while (WiFi.status() != WL_CONNECTED && attempts < 30) {
// // // // // // //     delay(500);
// // // // // // //     Serial.print(".");
// // // // // // //     attempts++;
// // // // // // //   }
  
// // // // // // //   if (WiFi.status() == WL_CONNECTED) {
// // // // // // //     Serial.println("\n✅ WiFi Connected!");
// // // // // // //     Serial.print("📱 IP Address: ");
// // // // // // //     Serial.println(WiFi.localIP());
// // // // // // //   } else {
// // // // // // //     Serial.println("\n❌ WiFi Connection Failed");
// // // // // // //   }
  
// // // // // // //   // ตั้งค่าข้อมูลเริ่มต้น
// // // // // // //   randomSeed(analogRead(0)); // สำหรับ random simulator
  
// // // // // // //   for (int i = 1; i <= 4; i++) {
// // // // // // //     node[i].sender = i;
// // // // // // //     node[i].percent = 0;
// // // // // // //     node[i].lastUpdate = millis() - 60000; // เริ่มต้นแบบออฟไลน์
// // // // // // //     node[i].alertActive = false;
// // // // // // //     node[i].lastAlertTime = 0;
// // // // // // //   }
  
// // // // // // //   // ข้อมูลตำแหน่ง
// // // // // // //   node[1].latitude = 16.199183;
// // // // // // //   node[1].longitude = 103.273303;
// // // // // // //   strcpy(node[1].location, "โรงยิม 1");
  
// // // // // // //   node[2].latitude = 16.198365;
// // // // // // //   node[2].longitude = 103.273233;
// // // // // // //   strcpy(node[2].location, "สนาม 3");
  
// // // // // // //   node[3].latitude = 16.199800;
// // // // // // //   node[3].longitude = 103.274200;
// // // // // // //   strcpy(node[3].location, "โรงอาหาร");
  
// // // // // // //   node[4].latitude = 16.200100;
// // // // // // //   node[4].longitude = 103.274600;
// // // // // // //   strcpy(node[4].location, "สนามกีฬา");
  
// // // // // // //   // ตั้งค่าเว็บเซิร์ฟเวอร์
// // // // // // //   server.on("/", handleRoot);
// // // // // // //   server.on("/api", handleAPI);
// // // // // // //   server.on("/update", handleUpdate);
// // // // // // //   server.on("/simulate", handleSimulate);
// // // // // // //   server.on("/clearalerts", handleClearAlerts);
// // // // // // //   server.begin();
  
// // // // // // //   Serial.println("\n✅ Web Server Started");
// // // // // // //   Serial.println("🌐 Open: http://" + WiFi.localIP().toString());
// // // // // // //   Serial.println("\n📡 Endpoints:");
// // // // // // //   Serial.println("  /           - Dashboard");
// // // // // // //   Serial.println("  /api        - JSON data");
// // // // // // //   Serial.println("  /update     - Update node (id, percent, lat, lng, location)");
// // // // // // //   Serial.println("  /simulate   - Toggle simulator");
// // // // // // //   Serial.println("  /clearalerts - Clear all alerts");
// // // // // // //   Serial.println("\n🚨 Alert System: Notifies when trash > 85%");
// // // // // // //   Serial.println("⚡ System Ready!");
// // // // // // // }

// // // // // // // /* ===== LOOP ===== */
// // // // // // // void loop() {
// // // // // // //   server.handleClient();
  
// // // // // // //   static unsigned long lastSensorUpdate = 0;
// // // // // // //   static unsigned long lastStatus = 0;
  
// // // // // // //   // อ่านเซนเซอร์ Node 1 ทุก 2 วินาที
// // // // // // //   if (millis() - lastSensorUpdate >= 2000) {
// // // // // // //     long distance = readDistance();
// // // // // // //     int percent = map(distance, BIN_HEIGHT, 5, 0, 100);
// // // // // // //     percent = constrain(percent, 0, 100);
    
// // // // // // //     node[1].percent = percent;
// // // // // // //     node[1].lastUpdate = millis();
    
// // // // // // //     Serial.print("📊 Node 1: ");
// // // // // // //     Serial.print(distance);
// // // // // // //     Serial.print("cm = ");
// // // // // // //     Serial.print(percent);
// // // // // // //     Serial.println("%");
    
// // // // // // //     lastSensorUpdate = millis();
// // // // // // //   }
  
// // // // // // //   // Simulate data ถ้าต้องการ
// // // // // // //   simulateSensorData();
  
// // // // // // //   // ตรวจสอบและส่งการแจ้งเตือน
// // // // // // //   checkAndSendAlerts();
  
// // // // // // //   // แสดงสถานะทุก 15 วินาที
// // // // // // //   if (millis() - lastStatus >= 15000) {
// // // // // // //     Serial.println("\n📡 SYSTEM STATUS:");
// // // // // // //     Serial.println("IP: " + WiFi.localIP().toString());
    
// // // // // // //     for (int i = 1; i <= 4; i++) {
// // // // // // //       unsigned long seconds = (millis() - node[i].lastUpdate) / 1000;
// // // // // // //       Serial.print("Node ");
// // // // // // //       Serial.print(i);
// // // // // // //       Serial.print(" (");
// // // // // // //       Serial.print(node[i].location);
// // // // // // //       Serial.print("): ");
// // // // // // //       Serial.print(node[i].percent);
// // // // // // //       Serial.print("% ");
      
// // // // // // //       if (node[i].percent >= 85) {
// // // // // // //         Serial.print("🚨 ALERT!");
// // // // // // //       }
      
// // // // // // //       Serial.print(" | ");
      
// // // // // // //       if (seconds < 10) {
// // // // // // //         Serial.print("🟢 ");
// // // // // // //       } else if (seconds < 30) {
// // // // // // //         Serial.print("🟡 ");
// // // // // // //       } else {
// // // // // // //         Serial.print("🔴 ");
// // // // // // //       }
      
// // // // // // //       if (seconds < 60) {
// // // // // // //         Serial.print(seconds);
// // // // // // //         Serial.println("s ago");
// // // // // // //       } else {
// // // // // // //         Serial.print(seconds / 60);
// // // // // // //         Serial.print("m ");
// // // // // // //         Serial.print(seconds % 60);
// // // // // // //         Serial.println("s ago");
// // // // // // //       }
// // // // // // //     }
    
// // // // // // //     if (globalAlertActive) {
// // // // // // //       Serial.println("🚨 SYSTEM ALERT: One or more bins are over 85%!");
// // // // // // //     }
    
// // // // // // //     if (simulatorEnabled) {
// // // // // // //       Serial.println("🎲 Simulator: ACTIVE");
// // // // // // //     }
    
// // // // // // //     lastStatus = millis();
// // // // // // //   }
  
// // // // // // //   delay(10);
// // // // // // // }
// // // // // // #include <WiFi.h>
// // // // // // #include <WebServer.h>
// // // // // // #include <esp_now.h>
// // // // // // #include <esp_wifi.h>

// // // // // // /* ===== SENSOR ===== */
// // // // // // #define TRIG_PIN 5
// // // // // // #define ECHO_PIN 18
// // // // // // #define BIN_HEIGHT 95

// // // // // // /* ===== WIFI ===== */
// // // // // // const char* ssid = "iPhone13";
// // // // // // const char* password = "09090909";

// // // // // // /* ===== WEB ===== */
// // // // // // WebServer server(80);

// // // // // // /* ===== STRUCT ===== */
// // // // // // typedef struct {
// // // // // //   uint8_t sender;
// // // // // //   uint8_t percent;
// // // // // //   float latitude;
// // // // // //   float longitude;
// // // // // //   char location[32];
// // // // // //   unsigned long lastUpdate;
// // // // // //   bool alertActive;      // สถานะแจ้งเตือน
// // // // // //   unsigned long lastAlertTime;  // เวลาที่แจ้งเตือนล่าสุด
// // // // // //   bool alertTriggered;   // เพิ่มสถานะว่าเคยแจ้งเตือนไปแล้วหรือยัง
// // // // // // } TrashData;

// // // // // // /* ===== GLOBAL VARIABLES ===== */
// // // // // // TrashData node[5];
// // // // // // bool simulatorEnabled = false;
// // // // // // bool globalAlertActive = false;  // สถานะแจ้งเตือนโดยรวม

// // // // // // /* ===== SENSOR FUNCTION ===== */
// // // // // // long readDistance() {
// // // // // //   digitalWrite(TRIG_PIN, LOW);
// // // // // //   delayMicroseconds(2);
// // // // // //   digitalWrite(TRIG_PIN, HIGH);
// // // // // //   delayMicroseconds(10);
// // // // // //   digitalWrite(TRIG_PIN, LOW);

// // // // // //   long d = pulseIn(ECHO_PIN, HIGH, 30000);
// // // // // //   if (d == 0) return BIN_HEIGHT;
// // // // // //   return d * 0.034 / 2;
// // // // // // }

// // // // // // /* ===== HTTP API ENDPOINTS ===== */
// // // // // // void handleUpdate() {
// // // // // //   if (server.hasArg("id") && server.hasArg("percent")) {
// // // // // //     int id = server.arg("id").toInt();
// // // // // //     int percent = server.arg("percent").toInt();
    
// // // // // //     if (id >= 1 && id <= 4) {
// // // // // //       node[id].percent = constrain(percent, 0, 100);
// // // // // //       node[id].sender = id;
// // // // // //       node[id].lastUpdate = millis();
      
// // // // // //       if (server.hasArg("lat") && server.hasArg("lng")) {
// // // // // //         node[id].latitude = server.arg("lat").toFloat();
// // // // // //         node[id].longitude = server.arg("lng").toFloat();
// // // // // //       }
      
// // // // // //       if (server.hasArg("location")) {
// // // // // //         String loc = server.arg("location");
// // // // // //         loc.toCharArray(node[id].location, 32);
// // // // // //       }
      
// // // // // //       Serial.print("✅ Updated Node ");
// // // // // //       Serial.print(id);
// // // // // //       Serial.print(" to ");
// // // // // //       Serial.print(percent);
// // // // // //       Serial.println("%");
      
// // // // // //       server.send(200, "application/json", "{\"status\":\"ok\",\"node\":" + String(id) + ",\"percent\":" + String(percent) + "}");
// // // // // //       return;
// // // // // //     }
// // // // // //   }
// // // // // //   server.send(400, "application/json", "{\"status\":\"error\",\"message\":\"Bad request\"}");
// // // // // // }

// // // // // // void handleAPI() {
// // // // // //   String json = "[";
// // // // // //   for (int i = 1; i <= 4; i++) {
// // // // // //     if (i > 1) json += ",";
// // // // // //     json += "{";
// // // // // //     json += "\"id\":" + String(i) + ",";
// // // // // //     json += "\"percent\":" + String(node[i].percent) + ",";
// // // // // //     json += "\"latitude\":" + String(node[i].latitude, 6) + ",";
// // // // // //     json += "\"longitude\":" + String(node[i].longitude, 6) + ",";
// // // // // //     json += "\"location\":\"" + String(node[i].location) + "\",";
// // // // // //     json += "\"online\":" + String((millis() - node[i].lastUpdate) < 10000 ? "true" : "false") + ",";
// // // // // //     json += "\"alertActive\":" + String(node[i].alertActive ? "true" : "false") + ",";
// // // // // //     json += "\"alertTriggered\":" + String(node[i].alertTriggered ? "true" : "false") + ",";
// // // // // //     json += "\"lastUpdate\":" + String(node[i].lastUpdate);
// // // // // //     json += "}";
// // // // // //   }
// // // // // //   json += "]";
  
// // // // // //   server.send(200, "application/json", json);
// // // // // // }

// // // // // // void handleSimulate() {
// // // // // //   simulatorEnabled = !simulatorEnabled;
// // // // // //   String message = simulatorEnabled ? "Simulator ENABLED" : "Simulator DISABLED";
// // // // // //   server.send(200, "text/plain", message);
// // // // // //   Serial.println("🔧 " + message);
// // // // // // }

// // // // // // void handleClearAlerts() {
// // // // // //   for (int i = 1; i <= 4; i++) {
// // // // // //     node[i].alertActive = false;
// // // // // //     node[i].alertTriggered = false;
// // // // // //   }
// // // // // //   globalAlertActive = false;
// // // // // //   server.send(200, "text/plain", "Alerts cleared");
// // // // // //   Serial.println("🔔 All alerts cleared");
// // // // // // }

// // // // // // /* ===== CHECK AND SEND ALERTS ===== */
// // // // // // void checkAndSendAlerts() {
// // // // // //   static unsigned long lastAlertCheck = 0;
  
// // // // // //   if (millis() - lastAlertCheck < 10000) { // ตรวจสอบทุก 10 วินาที
// // // // // //     return;
// // // // // //   }
  
// // // // // //   globalAlertActive = false;
  
// // // // // //   for (int i = 1; i <= 4; i++) {
// // // // // //     if (node[i].percent >= 85) {
// // // // // //       if (!node[i].alertActive) {
// // // // // //         node[i].alertActive = true;
// // // // // //         node[i].alertTriggered = true;
// // // // // //         node[i].lastAlertTime = millis();
// // // // // //         globalAlertActive = true;
        
// // // // // //         Serial.print("🚨 ALERT: Node ");
// // // // // //         Serial.print(i);
// // // // // //         Serial.print(" (");
// // // // // //         Serial.print(node[i].location);
// // // // // //         Serial.print(") is ");
// // // // // //         Serial.print(node[i].percent);
// // // // // //         Serial.println("% FULL!");
        
// // // // // //         // แสดงบน Serial Monitor
// // // // // //         Serial.println("==================================");
// // // // // //         Serial.println("         🚨 TRASH ALERT 🚨");
// // // // // //         Serial.println("==================================");
// // // // // //         Serial.print("Location: ");
// // // // // //         Serial.println(node[i].location);
// // // // // //         Serial.print("Node: ");
// // // // // //         Serial.println(i);
// // // // // //         Serial.print("Level: ");
// // // // // //         Serial.print(node[i].percent);
// // // // // //         Serial.println("%");
// // // // // //         Serial.print("Coordinates: ");
// // // // // //         Serial.print(node[i].latitude, 6);
// // // // // //         Serial.print(", ");
// // // // // //         Serial.println(node[i].longitude, 6);
// // // // // //         Serial.println("==================================");
// // // // // //       }
// // // // // //     } else if (node[i].percent < 70) {
// // // // // //       if (node[i].alertActive) {
// // // // // //         node[i].alertActive = false;
// // // // // //         Serial.print("✅ Alert cleared for Node ");
// // // // // //         Serial.println(i);
// // // // // //       }
// // // // // //     }
// // // // // //   }
  
// // // // // //   lastAlertCheck = millis();
// // // // // // }

// // // // // // /* ===== WEB CARD ===== */
// // // // // // String card(int id) {
// // // // // //   bool online = (millis() - node[id].lastUpdate) < 10000;
  
// // // // // //   String mapLink = "https://www.google.com/maps?q=" +
// // // // // //                    String(node[id].latitude, 6) + "," +
// // // // // //                    String(node[id].longitude, 6);

// // // // // //   int displayPercent = node[id].percent;
// // // // // //   displayPercent = map(displayPercent, 0, 100, 0, 80);

// // // // // //   String colorClass = "normal";
// // // // // //   String alertBadge = "";
// // // // // //   if (node[id].percent >= 85) {
// // // // // //     colorClass = "alert";
// // // // // //     alertBadge = "<div class='alert-badge'>🚨 เต็ม!</div>";
// // // // // //   } else if (displayPercent >= 70) {
// // // // // //     colorClass = "full";
// // // // // //   } else if (displayPercent >= 50) {
// // // // // //     colorClass = "warning";
// // // // // //   }

// // // // // //   String lastUpdate = "";
// // // // // //   if (node[id].lastUpdate > 0) {
// // // // // //     unsigned long seconds = (millis() - node[id].lastUpdate) / 1000;
// // // // // //     if (seconds < 60) {
// // // // // //       lastUpdate = "<small>อัพเดท: " + String(seconds) + " วินาทีที่แล้ว</small>";
// // // // // //     } else {
// // // // // //       unsigned long minutes = seconds / 60;
// // // // // //       lastUpdate = "<small>อัพเดท: " + String(minutes) + " นาทีที่แล้ว</small>";
// // // // // //     }
// // // // // //   }

// // // // // //   String connectionInfo = "";
// // // // // //   if (id == 1) connectionInfo = "<small>(Local Sensor)</small>";
// // // // // //   else if (id == 2) connectionInfo = "<small>(WiFi HTTP)</small>";

// // // // // //   return
// // // // // //     "<div class='card " + String(node[id].alertActive ? "alert-card" : "") + "'>" +
// // // // // //     alertBadge +
// // // // // //     "<h2>" + String(node[id].location) + " " + connectionInfo + "</h2>"
// // // // // //     "<div class='node-id'>Node " + String(id) + "</div>"
// // // // // //     "<div class='bar-container'>"
// // // // // //     "<div class='bar " + colorClass + "' style='width:" + String(displayPercent) + "%'></div>"
// // // // // //     "</div>"
// // // // // //     "<p>ระดับขยะ: <b class='percent'>" + String(node[id].percent) + "%</b></p>"
// // // // // //     "<p>พิกัด: " + String(node[id].latitude,6) + ", " +
// // // // // //     String(node[id].longitude,6) + "</p>"
// // // // // //     "<p class='status " + String(online?"on":"off") + "'>" +
// // // // // //     (online?"🟢 ONLINE":"🔴 OFFLINE") + "</p>"
// // // // // //     + lastUpdate +
// // // // // //     "<a href='" + mapLink + "' target='_blank'>📍 นำทาง</a>"
// // // // // //     "</div>";
// // // // // // }

// // // // // // /* ===== WEB ROOT ===== */
// // // // // // void handleRoot() {
// // // // // //   String html =
// // // // // //   "<!DOCTYPE html><html><head>"
// // // // // //   "<meta charset='UTF-8'>"
// // // // // //   "<meta name='viewport' content='width=device-width, initial-scale=1.0'>"
// // // // // //   "<title>Smart Trash Dashboard</title>"
// // // // // //   "<style>"
// // // // // //   "body{font-family:'Segoe UI',sans-serif;background:linear-gradient(135deg, #667eea 0%, #764ba2 100%);margin:0;padding:20px;min-height:100vh}"
// // // // // //   ".container{max-width:1200px;margin:0 auto}"
// // // // // //   "h1{color:white;text-align:center;margin-bottom:30px;text-shadow:2px 2px 4px rgba(0,0,0,0.3)}"
// // // // // //   ".card{background:rgba(255,255,255,0.95);border-radius:15px;padding:20px;margin-bottom:20px;box-shadow:0 10px 30px rgba(0,0,0,0.2);transition:transform 0.3s;position:relative}"
// // // // // //   ".card:hover{transform:translateY(-5px)}"
// // // // // //   ".alert-card{border:3px solid #ff4757;animation:pulse 1.5s infinite}"
// // // // // //   ".node-id{background:#3498db;color:white;display:inline-block;padding:3px 10px;border-radius:20px;font-size:0.9em;margin-bottom:10px}"
// // // // // //   ".bar-container{background:#ecf0f1;height:25px;border-radius:12px;margin:15px 0;overflow:hidden}"
// // // // // //   ".bar{height:100%;border-radius:12px;transition:width 0.5s}"
// // // // // //   ".normal{background:linear-gradient(90deg, #2ecc71, #1abc9c)}"
// // // // // //   ".warning{background:linear-gradient(90deg, #f39c12, #e67e22)}"
// // // // // //   ".full{background:linear-gradient(90deg, #e74c3c, #c0392b)}"
// // // // // //   ".alert{background:linear-gradient(90deg, #ff3838, #ff0000);animation:pulse 1s infinite}"
// // // // // //   ".on{color:#27ae60;font-weight:bold;font-size:1.1em}"
// // // // // //   ".off{color:#e74c3c;font-weight:bold;font-size:1.1em}"
// // // // // //   "a{display:inline-block;background:#3498db;color:white;padding:10px 20px;border-radius:8px;text-decoration:none;margin-top:15px;transition:background 0.3s}"
// // // // // //   "a:hover{background:#2980b9}"
// // // // // //   ".grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(300px,1fr));gap:20px}"
// // // // // //   ".info-box{background:rgba(255,255,255,0.95);padding:20px;border-radius:15px;margin-bottom:30px;box-shadow:0 10px 30px rgba(0,0,0,0.1)}"
// // // // // //   "small{color:#7f8c8d;font-size:0.9em}"
// // // // // //   ".controls{margin-top:20px;text-align:center}"
// // // // // //   ".btn{background:#9b59b6;color:white;border:none;padding:10px 20px;border-radius:8px;cursor:pointer;margin:5px;font-size:1em}"
// // // // // //   ".btn:hover{background:#8e44ad}"
// // // // // //   ".alert-badge{position:absolute;top:10px;right:10px;background:#ff3838;color:white;padding:5px 10px;border-radius:15px;font-size:0.8em;font-weight:bold;animation:pulse 1s infinite}"
  
// // // // // //   "/* Pop-up Alert Styles */"
// // // // // //   ".alert-overlay{position:fixed;top:0;left:0;right:0;bottom:0;background:rgba(0,0,0,0.7);z-index:9999;display:none;justify-content:center;align-items:center}"
// // // // // //   ".alert-popup{background:white;padding:30px;border-radius:20px;max-width:500px;width:90%;text-align:center;animation:popupIn 0.5s cubic-bezier(0.175,0.885,0.32,1.275)}"
// // // // // //   ".alert-popup h2{color:#ff3838;margin-top:0;font-size:2em}"
// // // // // //   ".alert-popup .location{font-size:1.5em;color:#2c3e50;margin:15px 0}"
// // // // // //   ".alert-popup .level{font-size:4em;color:#ff3838;margin:10px 0;font-weight:bold}"
// // // // // //   ".alert-popup .coordinates{color:#7f8c8d;margin:10px 0}"
// // // // // //   ".alert-popup .time{color:#7f8c8d;font-size:0.9em;margin-top:20px}"
// // // // // //   ".alert-close-btn{background:#ff3838;color:white;border:none;padding:12px 30px;border-radius:10px;cursor:pointer;font-size:1.1em;margin-top:20px;font-weight:bold}"
// // // // // //   ".alert-close-btn:hover{background:#ff0000}"
// // // // // //   ".alert-sound{display:none}"
  
// // // // // //   "@keyframes pulse{"
// // // // // //   "0%{transform:scale(1);box-shadow:0 0 0 0 rgba(255,56,56,0.7)}"
// // // // // //   "70%{transform:scale(1.02);box-shadow:0 0 0 10px rgba(255,56,56,0)}"
// // // // // //   "100%{transform:scale(1);box-shadow:0 0 0 0 rgba(255,56,56,0)}"
// // // // // //   "}"
  
// // // // // //   "@keyframes popupIn{"
// // // // // //   "0%{transform:scale(0) rotate(-10deg);opacity:0}"
// // // // // //   "70%{transform:scale(1.1) rotate(5deg)}"
// // // // // //   "100%{transform:scale(1) rotate(0deg);opacity:1}"
// // // // // //   "}"
  
// // // // // //   "@keyframes shake{"
// // // // // //   "0%,100%{transform:translateX(0)}"
// // // // // //   "10%,30%,50%,70%,90%{transform:translateX(-10px)}"
// // // // // //   "20%,40%,60%,80%{transform:translateX(10px)}"
// // // // // //   "}"
// // // // // //   "</style>"
// // // // // //   "<script>"
// // // // // //   "let shownAlerts = {};"
// // // // // //   "let audioContext = null;"
// // // // // //   "let alarmSound = null;"
// // // // // //   ""
// // // // // //   "function playAlertSound() {"
// // // // // //   "  try {"
// // // // // //   "    if(!audioContext) {"
// // // // // //   "      audioContext = new (window.AudioContext || window.webkitAudioContext)();"
// // // // // //   "    }"
// // // // // //   "    "
// // // // // //   "    const oscillator = audioContext.createOscillator();"
// // // // // //   "    const gainNode = audioContext.createGain();"
// // // // // //   "    "
// // // // // //   "    oscillator.connect(gainNode);"
// // // // // //   "    gainNode.connect(audioContext.destination);"
// // // // // //   "    "
// // // // // //   "    oscillator.frequency.setValueAtTime(800, audioContext.currentTime);"
// // // // // //   "    oscillator.frequency.setValueAtTime(1000, audioContext.currentTime + 0.1);"
// // // // // //   "    oscillator.frequency.setValueAtTime(800, audioContext.currentTime + 0.2);"
// // // // // //   "    "
// // // // // //   "    gainNode.gain.setValueAtTime(0.3, audioContext.currentTime);"
// // // // // //   "    gainNode.gain.exponentialRampToValueAtTime(0.01, audioContext.currentTime + 0.5);"
// // // // // //   "    "
// // // // // //   "    oscillator.start(audioContext.currentTime);"
// // // // // //   "    oscillator.stop(audioContext.currentTime + 0.5);"
// // // // // //   "  } catch(e) {"
// // // // // //   "    console.log('Cannot play sound:', e);"
// // // // // //   "  }"
// // // // // //   "}"
// // // // // //   ""
// // // // // //   "function showAlertPopup(node) {"
// // // // // //   "  if(shownAlerts[node.id]) return;"
// // // // // //   "  "
// // // // // //   "  shownAlerts[node.id] = true;"
// // // // // //   "  "
// // // // // //   "  const popupHTML = `"
// // // // // //   "    <div class='alert-overlay' id='alertPopup${node.id}'>"
// // // // // //   "      <div class='alert-popup' style='animation: popupIn 0.5s, shake 0.5s 0.5s;'>"
// // // // // //   "        <h2>🚨 เเจ้งเตือนด่วน! 🚨</h2>"
// // // // // //   "        <div class='location'>${node.location}</div>"
// // // // // //   "        <div class='level'>${node.percent}%</div>"
// // // // // //   "        <p><b>ถังขยะเต็มแล้ว!</b></p>"
// // // // // //   "        <p class='coordinates'>พิกัด: ${node.latitude.toFixed(6)}, ${node.longitude.toFixed(6)}</p>"
// // // // // //   "        <p>โปรดรีบดำเนินการเก็บขยะจากจุดนี้</p>"
// // // // // //   "        <p class='time'>เวลาแจ้งเตือน: ${new Date().toLocaleTimeString('th-TH')}</p>"
// // // // // //   "        <button class='alert-close-btn' onclick='closeAlert(${node.id})'>"
// // // // // //   "          👍 เข้าใจแล้ว"
// // // // // //   "        </button>"
// // // // // //   "      </div>"
// // // // // //   "      <audio class='alert-sound' autoplay>"
// // // // // //   "        <source src='https://assets.mixkit.co/sfx/preview/mixkit-alarm-digital-clock-beep-989.mp3' type='audio/mpeg'>"
// // // // // //   "      </audio>"
// // // // // //   "    </div>"
// // // // // //   "  `;"
// // // // // //   "  "
// // // // // //   "  document.body.insertAdjacentHTML('beforeend', popupHTML);"
// // // // // //   "  const popup = document.getElementById(`alertPopup${node.id}`);"
// // // // // //   "  popup.style.display = 'flex';"
// // // // // //   "  "
// // // // // //   "  // เล่นเสียงเตือน"
// // // // // //   "  playAlertSound();"
// // // // // //   "  "
// // // // // //   "  // ทำให้หน้าจอกระพริบ"
// // // // // //   "  document.body.style.animation = 'none';"
// // // // // //   "  setTimeout(() => {"
// // // // // //   "    document.body.style.animation = 'flashBackground 0.5s 3';"
// // // // // //   "  }, 10);"
// // // // // //   "}"
// // // // // //   ""
// // // // // //   "function closeAlert(nodeId) {"
// // // // // //   "  const popup = document.getElementById(`alertPopup${nodeId}`);"
// // // // // //   "  if(popup) {"
// // // // // //   "    popup.style.opacity = '0';"
// // // // // //   "    popup.style.transform = 'scale(0.8)';"
// // // // // //   "    popup.style.transition = 'all 0.3s';"
// // // // // //   "    "
// // // // // //   "    setTimeout(() => {"
// // // // // //   "      popup.remove();"
// // // // // //   "      delete shownAlerts[nodeId];"
// // // // // //   "    }, 300);"
// // // // // //   "  }"
// // // // // //   "  "
// // // // // //   "  // หยุดการกระพริบของพื้นหลัง"
// // // // // //   "  document.body.style.animation = '';"
// // // // // //   "}"
// // // // // //   ""
// // // // // //   "function updateData() {"
// // // // // //   "  fetch('/api')"
// // // // // //   "    .then(response => response.json())"
// // // // // //   "    .then(data => {"
// // // // // //   "      data.forEach(node => {"
// // // // // //   "        const elem = document.getElementById('node' + node.id);"
// // // // // //   "        if(elem) {"
// // // // // //   "          const percent = Math.min(80, node.percent);"
// // // // // //   "          elem.querySelector('.bar').style.width = percent + '%';"
// // // // // //   "          elem.querySelector('.percent').textContent = node.percent + '%';"
// // // // // //   "          elem.querySelector('.status').textContent = node.online ? '🟢 ONLINE' : '🔴 OFFLINE';"
// // // // // //   "          elem.querySelector('.status').className = 'status ' + (node.online ? 'on' : 'off');"
// // // // // //   "          "
// // // // // //   "          // อัพเดทสถานะแจ้งเตือน"
// // // // // //   "          if(node.percent >= 85) {"
// // // // // //   "            elem.classList.add('alert-card');"
// // // // // //   "            if(!elem.querySelector('.alert-badge')) {"
// // // // // //   "              const badge = document.createElement('div');"
// // // // // //   "              badge.className = 'alert-badge';"
// // // // // //   "              badge.textContent = '🚨 เต็ม!';"
// // // // // //   "              elem.prepend(badge);"
// // // // // //   "            }"
// // // // // //   "            "
// // // // // //   "            // แสดง pop-up ถ้ายังไม่เคยแสดง"
// // // // // //   "            if(!shownAlerts[node.id] && node.alertTriggered) {"
// // // // // //   "              setTimeout(() => showAlertPopup(node), 100);"
// // // // // //   "            }"
// // // // // //   "          } else {"
// // // // // //   "            elem.classList.remove('alert-card');"
// // // // // //   "            const badge = elem.querySelector('.alert-badge');"
// // // // // //   "            if(badge) badge.remove();"
// // // // // //   "            "
// // // // // //   "            // ลบ pop-up ถ้ามี"
// // // // // //   "            if(shownAlerts[node.id]) {"
// // // // // //   "              closeAlert(node.id);"
// // // // // //   "            }"
// // // // // //   "          }"
// // // // // //   "        }"
// // // // // //   "      });"
// // // // // //   "    })"
// // // // // //   "    .catch(error => console.error('Error:', error));"
// // // // // //   "}"
// // // // // //   ""
// // // // // //   "function clearAlerts() {"
// // // // // //   "  fetch('/clearalerts')"
// // // // // //   "    .then(response => response.text())"
// // // // // //   "    .then(text => {"
// // // // // //   "      alert('เคลียร์การแจ้งเตือนแล้ว');"
// // // // // //   "      // ปิด pop-up ทั้งหมด"
// // // // // //   "      Object.keys(shownAlerts).forEach(nodeId => {"
// // // // // //   "        closeAlert(nodeId);"
// // // // // //   "      });"
// // // // // //   "      shownAlerts = {};"
// // // // // //   "      updateData();"
// // // // // //   "    });"
// // // // // //   "}"
// // // // // //   ""
// // // // // //   "function simulateData() {"
// // // // // //   "  fetch('/simulate')"
// // // // // //   "    .then(response => response.text())"
// // // // // //   "    .then(text => {"
// // // // // //   "      document.getElementById('simStatus').textContent = text;"
// // // // // //   "    });"
// // // // // //   "}"
// // // // // //   ""
// // // // // //   "function testNode2() {"
// // // // // //   "  const percent = Math.floor(Math.random() * 100);"
// // // // // //   "  fetch('/update?id=2&percent=' + percent + '&lat=16.198365&lng=103.273233&location=สนาม3')"
// // // // // //   "    .then(response => response.json())"
// // // // // //   "    .then(data => {"
// // // // // //   "      alert('Tested Node 2: ' + percent + '%');"
// // // // // //   "      updateData();"
// // // // // //   "    });"
// // // // // //   "}"
// // // // // //   ""
// // // // // //   "function testAlert() {"
// // // // // //   "  const nodes = ["
// // // // // //   "    {id:1, location:'โรงยิม 1', lat:16.199183, lng:103.273303},"
// // // // // //   "    {id:2, location:'สนาม 3', lat:16.198365, lng:103.273233},"
// // // // // //   "    {id:3, location:'โรงอาหาร', lat:16.199800, lng:103.274200},"
// // // // // //   "    {id:4, location:'สนามกีฬา', lat:16.200100, lng:103.274600}"
// // // // // //   "  ];"
// // // // // //   "  "
// // // // // //   "  const randomNode = nodes[Math.floor(Math.random() * nodes.length)];"
// // // // // //   "  fetch('/update?id=' + randomNode.id + '&percent=90&lat=' + randomNode.lat + '&lng=' + randomNode.lng + '&location=' + randomNode.location)"
// // // // // //   "    .then(response => response.json())"
// // // // // //   "    .then(data => {"
// // // // // //   "      updateData();"
// // // // // //   "    });"
// // // // // //   "}"
// // // // // //   ""
// // // // // //   "function testMultipleAlerts() {"
// // // // // //   "  // ทดสอบหลายถังเต็มพร้อมกัน"
// // // // // //   "  fetch('/update?id=1&percent=92&lat=16.199183&lng=103.273303&location=โรงยิม1')"
// // // // // //   "    .then(() => fetch('/update?id=3&percent=88&lat=16.199800&lng=103.274200&location=โรงอาหาร'))"
// // // // // //   "    .then(() => {"
// // // // // //   "      setTimeout(updateData, 500);"
// // // // // //   "    });"
// // // // // //   "}"
// // // // // //   ""
// // // // // //   "// เพิ่มสไตล์สำหรับพื้นหลังกระพริบ"
// // // // // //   "const style = document.createElement('style');"
// // // // // //   "style.textContent = `"
// // // // // //   "  @keyframes flashBackground {"
// // // // // //   "    0%, 100% { background: linear-gradient(135deg, #667eea 0%, #764ba2 100%); }"
// // // // // //   "    50% { background: linear-gradient(135deg, #ff7676 0%, #ff3838 100%); }"
// // // // // //   "  }"
// // // // // //   "`;"
// // // // // //   "document.head.appendChild(style);"
// // // // // //   ""
// // // // // //   "setInterval(updateData, 2000);"
// // // // // //   "window.onload = updateData;"
// // // // // //   ""
// // // // // //   "// อนุญาตให้เล่นเสียงได้เมื่อผู้ใช้คลิกที่หน้าเว็บ"
// // // // // //   "document.addEventListener('click', function() {"
// // // // // //   "  if(audioContext && audioContext.state === 'suspended') {"
// // // // // //   "    audioContext.resume();"
// // // // // //   "  }"
// // // // // //   "}, {once: true});"
// // // // // //   "</script>"
// // // // // //   "</head><body>"
// // // // // //   "<div class='container'>"
// // // // // //   "<h1>🗑️ Smart Trash Dashboard</h1>"
// // // // // //   "<div class='info-box'>"
// // // // // //   "<p><b>ESP32 IP:</b> " + WiFi.localIP().toString() + "</p>"
// // // // // //   "<p><b>สถานะ:</b> <span id='status'>พร้อมใช้งาน</span></p>"
// // // // // //   "<p><b>Simulator:</b> <span id='simStatus'>Disabled</span></p>"
// // // // // //   "<div class='controls'>"
// // // // // //   "<button class='btn' onclick='simulateData()'>Toggle Simulator</button>"
// // // // // //   "<button class='btn' onclick='testNode2()'>Test Node 2</button>"
// // // // // //   "<button class='btn' onclick='testAlert()' style='background:#ff3838'>Test Alert</button>"
// // // // // //   "<button class='btn' onclick='testMultipleAlerts()' style='background:#ff6b6b'>Test Multiple Alerts</button>"
// // // // // //   "<button class='btn' onclick='clearAlerts()' style='background:#27ae60'>Clear All Alerts</button>"
// // // // // //   "</div>"
// // // // // //   "</div>"
// // // // // //   "<div class='grid'>";

// // // // // //   for (int i = 1; i <= 4; i++) {
// // // // // //     html += "<div class='card' id='node" + String(i) + "'>" + card(i) + "</div>";
// // // // // //   }

// // // // // //   html += 
// // // // // //     "</div>"
// // // // // //     "<div style='text-align:center;color:white;margin-top:30px'>"
// // // // // //     "<small>อัพเดทอัตโนมัติทุก 2 วินาที | " + String(millis() / 1000) + "s</small><br>"
// // // // // //     "<small>🚨 เมื่อขยะเกิน 85% จะมี pop-up แจ้งเตือนเด้งขึ้นมาทันที</small>"
// // // // // //     "</div>"
// // // // // //     "</div></body></html>";
// // // // // //   server.send(200, "text/html", html);
// // // // // // }

// // // // // // /* ===== SIMULATOR ===== */
// // // // // // void simulateSensorData() {
// // // // // //   static unsigned long lastSimulation = 0;
  
// // // // // //   if (!simulatorEnabled || (millis() - lastSimulation < 5000)) {
// // // // // //     return;
// // // // // //   }
  
// // // // // //   // สุ่มข้อมูลสำหรับ Node 2-4 ถ้าไม่ได้รับข้อมูลมานานกว่า 30 วินาที
// // // // // //   for (int i = 2; i <= 4; i++) {
// // // // // //     if (millis() - node[i].lastUpdate > 30000) {
// // // // // //       int randomPercent = random(10, 90);
// // // // // //       node[i].percent = randomPercent;
// // // // // //       node[i].lastUpdate = millis() - random(1000, 10000); // ทำให้ดูเหมือนเพิ่งอัพเดท
      
// // // // // //       Serial.print("🎲 Simulated Node ");
// // // // // //       Serial.print(i);
// // // // // //       Serial.print(": ");
// // // // // //       Serial.print(randomPercent);
// // // // // //       Serial.println("%");
// // // // // //     }
// // // // // //   }
  
// // // // // //   lastSimulation = millis();
// // // // // // }

// // // // // // /* ===== SETUP ===== */
// // // // // // void setup() {
// // // // // //   Serial.begin(115200);
// // // // // //   delay(1000);
  
// // // // // //   Serial.println("\n==================================");
// // // // // //   Serial.println("       NODE 1 - WEB SERVER");
// // // // // //   Serial.println("==================================");
// // // // // //   Serial.println("Location: โรงยิม 1");
// // // // // //   Serial.println("==================================\n");
  
// // // // // //   pinMode(TRIG_PIN, OUTPUT);
// // // // // //   pinMode(ECHO_PIN, INPUT);
// // // // // //   digitalWrite(TRIG_PIN, LOW);
  
// // // // // //   // เชื่อมต่อ WiFi
// // // // // //   WiFi.mode(WIFI_STA);
// // // // // //   WiFi.begin(ssid, password);
  
// // // // // //   Serial.print("Connecting to WiFi");
// // // // // //   int attempts = 0;
// // // // // //   while (WiFi.status() != WL_CONNECTED && attempts < 30) {
// // // // // //     delay(500);
// // // // // //     Serial.print(".");
// // // // // //     attempts++;
// // // // // //   }
  
// // // // // //   if (WiFi.status() == WL_CONNECTED) {
// // // // // //     Serial.println("\n✅ WiFi Connected!");
// // // // // //     Serial.print("📱 IP Address: ");
// // // // // //     Serial.println(WiFi.localIP());
// // // // // //   } else {
// // // // // //     Serial.println("\n❌ WiFi Connection Failed");
// // // // // //   }
  
// // // // // //   // ตั้งค่าข้อมูลเริ่มต้น
// // // // // //   randomSeed(analogRead(0)); // สำหรับ random simulator
  
// // // // // //   for (int i = 1; i <= 4; i++) {
// // // // // //     node[i].sender = i;
// // // // // //     node[i].percent = 0;
// // // // // //     node[i].lastUpdate = millis() - 60000; // เริ่มต้นแบบออฟไลน์
// // // // // //     node[i].alertActive = false;
// // // // // //     node[i].alertTriggered = false;
// // // // // //     node[i].lastAlertTime = 0;
// // // // // //   }
  
// // // // // //   // ข้อมูลตำแหน่ง
// // // // // //   node[1].latitude = 16.199183;
// // // // // //   node[1].longitude = 103.273303;
// // // // // //   strcpy(node[1].location, "โรงยิม 1");
  
// // // // // //   node[2].latitude = 16.198365;
// // // // // //   node[2].longitude = 103.273233;
// // // // // //   strcpy(node[2].location, "สนาม 3");
  
// // // // // //   node[3].latitude = 16.199800;
// // // // // //   node[3].longitude = 103.274200;
// // // // // //   strcpy(node[3].location, "โรงอาหาร");
  
// // // // // //   node[4].latitude = 16.200100;
// // // // // //   node[4].longitude = 103.274600;
// // // // // //   strcpy(node[4].location, "สนามกีฬา");
  
// // // // // //   // ตั้งค่าเว็บเซิร์ฟเวอร์
// // // // // //   server.on("/", handleRoot);
// // // // // //   server.on("/api", handleAPI);
// // // // // //   server.on("/update", handleUpdate);
// // // // // //   server.on("/simulate", handleSimulate);
// // // // // //   server.on("/clearalerts", handleClearAlerts);
// // // // // //   server.begin();
  
// // // // // //   Serial.println("\n✅ Web Server Started");
// // // // // //   Serial.println("🌐 Open: http://" + WiFi.localIP().toString());
// // // // // //   Serial.println("\n📡 Endpoints:");
// // // // // //   Serial.println("  /           - Dashboard");
// // // // // //   Serial.println("  /api        - JSON data");
// // // // // //   Serial.println("  /update     - Update node (id, percent, lat, lng, location)");
// // // // // //   Serial.println("  /simulate   - Toggle simulator");
// // // // // //   Serial.println("  /clearalerts - Clear all alerts");
// // // // // //   Serial.println("\n🚨 Alert System Features:");
// // // // // //   Serial.println("  - Pop-up notification when trash > 85%");
// // // // // //   Serial.println("  - Sound alert");
// // // // // //   Serial.println("  - Screen flashing effect");
// // // // // //   Serial.println("  - Multiple alerts support");
// // // // // //   Serial.println("\n⚡ System Ready!");
// // // // // // }

// // // // // // /* ===== LOOP ===== */
// // // // // // void loop() {
// // // // // //   server.handleClient();
  
// // // // // //   static unsigned long lastSensorUpdate = 0;
// // // // // //   static unsigned long lastStatus = 0;
  
// // // // // //   // อ่านเซนเซอร์ Node 1 ทุก 2 วินาที
// // // // // //   if (millis() - lastSensorUpdate >= 2000) {
// // // // // //     long distance = readDistance();
// // // // // //     int percent = map(distance, BIN_HEIGHT, 5, 0, 100);
// // // // // //     percent = constrain(percent, 0, 100);
    
// // // // // //     node[1].percent = percent;
// // // // // //     node[1].lastUpdate = millis();
    
// // // // // //     Serial.print("📊 Node 1: ");
// // // // // //     Serial.print(distance);
// // // // // //     Serial.print("cm = ");
// // // // // //     Serial.print(percent);
// // // // // //     Serial.println("%");
    
// // // // // //     lastSensorUpdate = millis();
// // // // // //   }
  
// // // // // //   // Simulate data ถ้าต้องการ
// // // // // //   simulateSensorData();
  
// // // // // //   // ตรวจสอบและส่งการแจ้งเตือน
// // // // // //   checkAndSendAlerts();
  
// // // // // //   // แสดงสถานะทุก 15 วินาที
// // // // // //   if (millis() - lastStatus >= 15000) {
// // // // // //     Serial.println("\n📡 SYSTEM STATUS:");
// // // // // //     Serial.println("IP: " + WiFi.localIP().toString());
    
// // // // // //     for (int i = 1; i <= 4; i++) {
// // // // // //       unsigned long seconds = (millis() - node[i].lastUpdate) / 1000;
// // // // // //       Serial.print("Node ");
// // // // // //       Serial.print(i);
// // // // // //       Serial.print(" (");
// // // // // //       Serial.print(node[i].location);
// // // // // //       Serial.print("): ");
// // // // // //       Serial.print(node[i].percent);
// // // // // //       Serial.print("% ");
      
// // // // // //       if (node[i].percent >= 85) {
// // // // // //         Serial.print("🚨 ALERT!");
// // // // // //       }
      
// // // // // //       Serial.print(" | ");
      
// // // // // //       if (seconds < 10) {
// // // // // //         Serial.print("🟢 ");
// // // // // //       } else if (seconds < 30) {
// // // // // //         Serial.print("🟡 ");
// // // // // //       } else {
// // // // // //         Serial.print("🔴 ");
// // // // // //       }
      
// // // // // //       if (seconds < 60) {
// // // // // //         Serial.print(seconds);
// // // // // //         Serial.println("s ago");
// // // // // //       } else {
// // // // // //         Serial.print(seconds / 60);
// // // // // //         Serial.print("m ");
// // // // // //         Serial.print(seconds % 60);
// // // // // //         Serial.println("s ago");
// // // // // //       }
// // // // // //     }
    
// // // // // //     if (globalAlertActive) {
// // // // // //       Serial.println("🚨 SYSTEM ALERT: One or more bins are over 85%!");
// // // // // //     }
    
// // // // // //     if (simulatorEnabled) {
// // // // // //       Serial.println("🎲 Simulator: ACTIVE");
// // // // // //     }
    
// // // // // //     lastStatus = millis();
// // // // // //   }
  
// // // // // //   delay(10);
// // // // // // }
// // // // // #include <WiFi.h>
// // // // // #include <WebServer.h>
// // // // // #include <esp_now.h>
// // // // // #include <esp_wifi.h>

// // // // // /* ===== SENSOR ===== */
// // // // // #define TRIG_PIN 5
// // // // // #define ECHO_PIN 18
// // // // // #define BIN_HEIGHT 95

// // // // // /* ===== WIFI ===== */
// // // // // const char* ssid = "iPhone13";
// // // // // const char* password = "09090909";

// // // // // /* ===== WEB ===== */
// // // // // WebServer server(80);

// // // // // /* ===== STRUCT ===== */
// // // // // typedef struct {
// // // // //   uint8_t sender;
// // // // //   uint8_t percent;
// // // // //   float latitude;
// // // // //   float longitude;
// // // // //   char location[32];
// // // // //   unsigned long lastUpdate;
// // // // //   bool alertActive;
// // // // //   unsigned long lastAlertTime;
// // // // //   bool alertTriggered;
// // // // // } TrashData;

// // // // // /* ===== GLOBAL VARIABLES ===== */
// // // // // TrashData node[5];
// // // // // bool simulatorEnabled = false;
// // // // // bool globalAlertActive = false;

// // // // // /* ===== SENSOR FUNCTION ===== */
// // // // // long readDistance() {
// // // // //   digitalWrite(TRIG_PIN, LOW);
// // // // //   delayMicroseconds(2);
// // // // //   digitalWrite(TRIG_PIN, HIGH);
// // // // //   delayMicroseconds(10);
// // // // //   digitalWrite(TRIG_PIN, LOW);

// // // // //   long d = pulseIn(ECHO_PIN, HIGH, 30000);
// // // // //   if (d == 0) return BIN_HEIGHT;
// // // // //   return d * 0.034 / 2;
// // // // // }

// // // // // /* ===== HTTP API ENDPOINTS ===== */
// // // // // void handleUpdate() {
// // // // //   if (server.hasArg("id") && server.hasArg("percent")) {
// // // // //     int id = server.arg("id").toInt();
// // // // //     int percent = server.arg("percent").toInt();
    
// // // // //     if (id >= 1 && id <= 4) {
// // // // //       node[id].percent = constrain(percent, 0, 100);
// // // // //       node[id].sender = id;
// // // // //       node[id].lastUpdate = millis();
      
// // // // //       if (server.hasArg("lat") && server.hasArg("lng")) {
// // // // //         node[id].latitude = server.arg("lat").toFloat();
// // // // //         node[id].longitude = server.arg("lng").toFloat();
// // // // //       }
      
// // // // //       if (server.hasArg("location")) {
// // // // //         String loc = server.arg("location");
// // // // //         loc.toCharArray(node[id].location, 32);
// // // // //       }
      
// // // // //       // ตั้งค่า alertTriggered เมื่อเกิน 85%
// // // // //       if (percent >= 85 && !node[id].alertTriggered) {
// // // // //         node[id].alertTriggered = true;
// // // // //         node[id].alertActive = true;
// // // // //         node[id].lastAlertTime = millis();
// // // // //       } else if (percent < 70) {
// // // // //         node[id].alertTriggered = false;
// // // // //         node[id].alertActive = false;
// // // // //       }
      
// // // // //       Serial.print("✅ Updated Node ");
// // // // //       Serial.print(id);
// // // // //       Serial.print(" to ");
// // // // //       Serial.print(percent);
// // // // //       Serial.println("%");
      
// // // // //       server.send(200, "application/json", "{\"status\":\"ok\",\"node\":" + String(id) + ",\"percent\":" + String(percent) + "}");
// // // // //       return;
// // // // //     }
// // // // //   }
// // // // //   server.send(400, "application/json", "{\"status\":\"error\",\"message\":\"Bad request\"}");
// // // // // }

// // // // // void handleAPI() {
// // // // //   String json = "[";
// // // // //   for (int i = 1; i <= 4; i++) {
// // // // //     if (i > 1) json += ",";
// // // // //     json += "{";
// // // // //     json += "\"id\":" + String(i) + ",";
// // // // //     json += "\"percent\":" + String(node[i].percent) + ",";
// // // // //     json += "\"latitude\":" + String(node[i].latitude, 6) + ",";
// // // // //     json += "\"longitude\":" + String(node[i].longitude, 6) + ",";
// // // // //     json += "\"location\":\"" + String(node[i].location) + "\",";
// // // // //     json += "\"online\":" + String((millis() - node[i].lastUpdate) < 10000 ? "true" : "false") + ",";
// // // // //     json += "\"alertActive\":" + String(node[i].alertActive ? "true" : "false") + ",";
// // // // //     json += "\"alertTriggered\":" + String(node[i].alertTriggered ? "true" : "false") + ",";
// // // // //     json += "\"lastUpdate\":" + String(node[i].lastUpdate);
// // // // //     json += "}";
// // // // //   }
// // // // //   json += "]";
  
// // // // //   server.send(200, "application/json", json);
// // // // // }

// // // // // void handleSimulate() {
// // // // //   simulatorEnabled = !simulatorEnabled;
// // // // //   String message = simulatorEnabled ? "Simulator ENABLED" : "Simulator DISABLED";
// // // // //   server.send(200, "text/plain", message);
// // // // //   Serial.println("🔧 " + message);
// // // // // }

// // // // // void handleClearAlerts() {
// // // // //   for (int i = 1; i <= 4; i++) {
// // // // //     node[i].alertActive = false;
// // // // //     node[i].alertTriggered = false;
// // // // //   }
// // // // //   globalAlertActive = false;
// // // // //   server.send(200, "text/plain", "Alerts cleared");
// // // // //   Serial.println("🔔 All alerts cleared");
// // // // // }

// // // // // /* ===== CHECK AND SEND ALERTS ===== */
// // // // // void checkAndSendAlerts() {
// // // // //   static unsigned long lastAlertCheck = 0;
  
// // // // //   if (millis() - lastAlertCheck < 5000) { // ตรวจสอบทุก 5 วินาที
// // // // //     return;
// // // // //   }
  
// // // // //   globalAlertActive = false;
  
// // // // //   for (int i = 1; i <= 4; i++) {
// // // // //     if (node[i].percent >= 85 && !node[i].alertTriggered) {
// // // // //       node[i].alertActive = true;
// // // // //       node[i].alertTriggered = true;
// // // // //       node[i].lastAlertTime = millis();
// // // // //       globalAlertActive = true;
      
// // // // //       Serial.print("🚨 ALERT: Node ");
// // // // //       Serial.print(i);
// // // // //       Serial.print(" (");
// // // // //       Serial.print(node[i].location);
// // // // //       Serial.print(") is ");
// // // // //       Serial.print(node[i].percent);
// // // // //       Serial.println("% FULL!");
      
// // // // //       Serial.println("==================================");
// // // // //       Serial.println("         🚨 TRASH ALERT 🚨");
// // // // //       Serial.println("==================================");
// // // // //       Serial.print("Location: ");
// // // // //       Serial.println(node[i].location);
// // // // //       Serial.print("Node: ");
// // // // //       Serial.println(i);
// // // // //       Serial.print("Level: ");
// // // // //       Serial.print(node[i].percent);
// // // // //       Serial.println("%");
// // // // //       Serial.println("==================================");
// // // // //     } else if (node[i].percent < 70 && node[i].alertActive) {
// // // // //       node[i].alertActive = false;
// // // // //       node[i].alertTriggered = false;
// // // // //       Serial.print("✅ Alert cleared for Node ");
// // // // //       Serial.println(i);
// // // // //     }
// // // // //   }
  
// // // // //   lastAlertCheck = millis();
// // // // // }

// // // // // /* ===== WEB CARD ===== */
// // // // // String card(int id) {
// // // // //   bool online = (millis() - node[id].lastUpdate) < 10000;
  
// // // // //   String mapLink = "https://www.google.com/maps?q=" +
// // // // //                    String(node[id].latitude, 6) + "," +
// // // // //                    String(node[id].longitude, 6);

// // // // //   int displayPercent = node[id].percent;

// // // // //   String colorClass = "normal";
// // // // //   String alertBadge = "";
// // // // //   if (node[id].percent >= 85) {
// // // // //     colorClass = "alert";
// // // // //     alertBadge = "<div class='alert-badge'>🚨 เต็ม!</div>";
// // // // //   } else if (displayPercent >= 70) {
// // // // //     colorClass = "full";
// // // // //   } else if (displayPercent >= 50) {
// // // // //     colorClass = "warning";
// // // // //   }

// // // // //   String lastUpdate = "";
// // // // //   if (node[id].lastUpdate > 0) {
// // // // //     unsigned long seconds = (millis() - node[id].lastUpdate) / 1000;
// // // // //     if (seconds < 60) {
// // // // //       lastUpdate = "<small>อัพเดท: " + String(seconds) + " วินาทีที่แล้ว</small>";
// // // // //     } else {
// // // // //       unsigned long minutes = seconds / 60;
// // // // //       lastUpdate = "<small>อัพเดท: " + String(minutes) + " นาทีที่แล้ว</small>";
// // // // //     }
// // // // //   }

// // // // //   String connectionInfo = "";
// // // // //   if (id == 1) connectionInfo = "<small>(Local Sensor)</small>";
// // // // //   else if (id == 2) connectionInfo = "<small>(WiFi HTTP)</small>";

// // // // //   return
// // // // //     "<div class='card " + String(node[id].alertActive ? "alert-card" : "") + "' id='node-card-" + String(id) + "'>" +
// // // // //     alertBadge +
// // // // //     "<h2>" + String(node[id].location) + " " + connectionInfo + "</h2>"
// // // // //     "<div class='node-id'>Node " + String(id) + "</div>"
// // // // //     "<div class='bar-container'>"
// // // // //     "<div class='bar " + colorClass + "' style='width:" + String(displayPercent > 100 ? 100 : displayPercent) + "%'></div>"
// // // // //     "</div>"
// // // // //     "<p>ระดับขยะ: <b class='percent'>" + String(node[id].percent) + "%</b></p>"
// // // // //     "<p>พิกัด: " + String(node[id].latitude,6) + ", " +
// // // // //     String(node[id].longitude,6) + "</p>"
// // // // //     "<p class='status " + String(online?"on":"off") + "'>" +
// // // // //     (online?"🟢 ONLINE":"🔴 OFFLINE") + "</p>"
// // // // //     + lastUpdate +
// // // // //     "<a href='" + mapLink + "' target='_blank'>📍 นำทาง</a>"
// // // // //     "</div>";
// // // // // }

// // // // // /* ===== WEB ROOT ===== */
// // // // // void handleRoot() {
// // // // //   String html =
// // // // //   "<!DOCTYPE html><html><head>"
// // // // //   "<meta charset='UTF-8'>"
// // // // //   "<meta name='viewport' content='width=device-width, initial-scale=1.0'>"
// // // // //   "<title>Smart Trash Dashboard</title>"
// // // // //   "<style>"
// // // // //   "body{font-family:'Segoe UI',sans-serif;background:linear-gradient(135deg, #667eea 0%, #764ba2 100%);margin:0;padding:20px;min-height:100vh}"
// // // // //   ".container{max-width:1200px;margin:0 auto}"
// // // // //   "h1{color:white;text-align:center;margin-bottom:30px;text-shadow:2px 2px 4px rgba(0,0,0,0.3)}"
// // // // //   ".card{background:rgba(255,255,255,0.95);border-radius:15px;padding:20px;margin-bottom:20px;box-shadow:0 10px 30px rgba(0,0,0,0.2);transition:transform 0.3s;position:relative}"
// // // // //   ".card:hover{transform:translateY(-5px)}"
// // // // //   ".alert-card{border:3px solid #ff4757;animation:pulse 1.5s infinite}"
// // // // //   ".node-id{background:#3498db;color:white;display:inline-block;padding:3px 10px;border-radius:20px;font-size:0.9em;margin-bottom:10px}"
// // // // //   ".bar-container{background:#ecf0f1;height:25px;border-radius:12px;margin:15px 0;overflow:hidden}"
// // // // //   ".bar{height:100%;border-radius:12px;transition:width 0.5s}"
// // // // //   ".normal{background:linear-gradient(90deg, #2ecc71, #1abc9c)}"
// // // // //   ".warning{background:linear-gradient(90deg, #f39c12, #e67e22)}"
// // // // //   ".full{background:linear-gradient(90deg, #e74c3c, #c0392b)}"
// // // // //   ".alert{background:linear-gradient(90deg, #ff3838, #ff0000);animation:pulse 1s infinite}"
// // // // //   ".on{color:#27ae60;font-weight:bold;font-size:1.1em}"
// // // // //   ".off{color:#e74c3c;font-weight:bold;font-size:1.1em}"
// // // // //   "a{display:inline-block;background:#3498db;color:white;padding:10px 20px;border-radius:8px;text-decoration:none;margin-top:15px;transition:background 0.3s}"
// // // // //   "a:hover{background:#2980b9}"
// // // // //   ".grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(300px,1fr));gap:20px}"
// // // // //   ".info-box{background:rgba(255,255,255,0.95);padding:20px;border-radius:15px;margin-bottom:30px;box-shadow:0 10px 30px rgba(0,0,0,0.1)}"
// // // // //   "small{color:#7f8c8d;font-size:0.9em}"
// // // // //   ".controls{margin-top:20px;text-align:center}"
// // // // //   ".btn{background:#9b59b6;color:white;border:none;padding:10px 20px;border-radius:8px;cursor:pointer;margin:5px;font-size:1em}"
// // // // //   ".btn:hover{background:#8e44ad}"
// // // // //   ".alert-badge{position:absolute;top:10px;right:10px;background:#ff3838;color:white;padding:5px 10px;border-radius:15px;font-size:0.8em;font-weight:bold;animation:pulse 1s infinite}"
  
// // // // //   "/* Pop-up Alert Styles */"
// // // // //   "#alertModal{display:none;position:fixed;z-index:1000;left:0;top:0;width:100%;height:100%;background-color:rgba(0,0,0,0.7)}"
// // // // //   ".modal-content{background-color:#fff;margin:15% auto;padding:30px;border-radius:20px;width:80%;max-width:500px;box-shadow:0 10px 40px rgba(0,0,0,0.3);animation:modalFadeIn 0.5s}"
// // // // //   ".modal-header{display:flex;justify-content:space-between;align-items:center;margin-bottom:20px}"
// // // // //   ".modal-header h2{color:#ff3838;margin:0}"
// // // // //   ".close-btn{color:#aaa;font-size:28px;font-weight:bold;cursor:pointer;transition:color 0.3s}"
// // // // //   ".close-btn:hover{color:#ff3838}"
// // // // //   ".alert-content{padding:20px 0;text-align:center}"
// // // // //   ".alert-icon{font-size:60px;margin-bottom:20px}"
// // // // //   ".alert-location{font-size:24px;color:#2c3e50;margin-bottom:10px}"
// // // // //   ".alert-percent{font-size:48px;color:#ff3838;font-weight:bold;margin:20px 0}"
// // // // //   ".alert-coordinates{color:#7f8c8d;margin-bottom:20px}"
// // // // //   ".alert-time{color:#7f8c8d;font-size:14px;margin-top:20px}"
// // // // //   ".modal-footer{text-align:center;margin-top:20px}"
// // // // //   ".modal-btn{background:#ff3838;color:white;border:none;padding:12px 30px;border-radius:10px;cursor:pointer;font-size:16px;font-weight:bold;margin:0 10px}"
// // // // //   ".modal-btn:hover{background:#ff0000}"
  
// // // // //   "@keyframes pulse{"
// // // // //   "0%{transform:scale(1);box-shadow:0 0 0 0 rgba(255,56,56,0.7)}"
// // // // //   "70%{transform:scale(1.02);box-shadow:0 0 0 10px rgba(255,56,56,0)}"
// // // // //   "100%{transform:scale(1);box-shadow:0 0 0 0 rgba(255,56,56,0)}"
// // // // //   "}"
  
// // // // //   "@keyframes modalFadeIn{"
// // // // //   "from{opacity:0;transform:translateY(-50px) scale(0.8)}"
// // // // //   "to{opacity:1;transform:translateY(0) scale(1)}"
// // // // //   "}"
  
// // // // //   "@keyframes flashBackground{"
// // // // //   "0%,100%{background:linear-gradient(135deg, #667eea 0%, #764ba2 100%)}"
// // // // //   "50%{background:linear-gradient(135deg, #ff7676 0%, #ff3838 100%)}"
// // // // //   "}"
  
// // // // //   ".flashing{animation:flashBackground 1s 3}"
// // // // //   "</style>"
// // // // //   "</head><body>"
// // // // //   "<div id='alertModal'>"
// // // // //   "  <div class='modal-content'>"
// // // // //   "    <div class='modal-header'>"
// // // // //   "      <h2>🚨 เเจ้งเตือนด่วน!</h2>"
// // // // //   "      <span class='close-btn' onclick='closeModal()'>&times;</span>"
// // // // //   "    </div>"
// // // // //   "    <div class='alert-content'>"
// // // // //   "      <div class='alert-icon'>🗑️🔥</div>"
// // // // //   "      <div class='alert-location' id='alertLocation'></div>"
// // // // //   "      <div class='alert-percent' id='alertPercent'></div>"
// // // // //   "      <p><b>ถังขยะเต็มแล้ว!</b></p>"
// // // // //   "      <div class='alert-coordinates' id='alertCoordinates'></div>"
// // // // //   "      <p>โปรดรีบดำเนินการเก็บขยะจากจุดนี้</p>"
// // // // //   "      <div class='alert-time' id='alertTime'></div>"
// // // // //   "    </div>"
// // // // //   "    <div class='modal-footer'>"
// // // // //   "      <button class='modal-btn' onclick='closeModal()'>ปิดการแจ้งเตือน</button>"
// // // // //   "      <button class='modal-btn' onclick='clearThisAlert()' style='background:#27ae60'>เคลียร์ถังนี้</button>"
// // // // //   "    </div>"
// // // // //   "  </div>"
// // // // //   "</div>"
// // // // //   "<div class='container'>"
// // // // //   "<h1>🗑️ Smart Trash Dashboard</h1>"
// // // // //   "<div class='info-box'>"
// // // // //   "<p><b>ESP32 IP:</b> " + WiFi.localIP().toString() + "</p>"
// // // // //   "<p><b>สถานะ:</b> <span id='statusText'>พร้อมใช้งาน</span></p>"
// // // // //   "<p><b>Simulator:</b> <span id='simStatus'>Disabled</span></p>"
// // // // //   "<div class='controls'>"
// // // // //   "<button class='btn' onclick='toggleSimulator()'>Toggle Simulator</button>"
// // // // //   "<button class='btn' onclick='testNode2()'>Test Node 2</button>"
// // // // //   "<button class='btn' onclick='testAlert()' style='background:#ff3838'>Test Alert</button>"
// // // // //   "<button class='btn' onclick='clearAllAlerts()' style='background:#27ae60'>Clear All Alerts</button>"
// // // // //   "</div>"
// // // // //   "</div>"
// // // // //   "<div class='grid'>";

// // // // //   for (int i = 1; i <= 4; i++) {
// // // // //     html += card(i);
// // // // //   }

// // // // //   html += 
// // // // //     "</div>"
// // // // //     "<div style='text-align:center;color:white;margin-top:30px'>"
// // // // //     "<small>อัพเดทอัตโนมัติทุก 2 วินาที | " + String(millis() / 1000) + "s</small><br>"
// // // // //     "<small>🚨 เมื่อขยะเกิน 85% จะมี pop-up แจ้งเตือนเด้งขึ้นมาทันที</small>"
// // // // //     "</div>"
// // // // //     "<script>"
// // // // //     "let currentAlertNode = null;"
// // // // //     "let alertHistory = [];"
// // // // //     ""
// // // // //     "function showAlert(node) {"
// // // // //     "  if(!node || !node.alertTriggered) return;"
// // // // //     "  "
// // // // //     "  currentAlertNode = node;"
// // // // //     "  document.getElementById('alertLocation').textContent = node.location;"
// // // // //     "  document.getElementById('alertPercent').textContent = node.percent + '%';"
// // // // //     "  document.getElementById('alertCoordinates').textContent = 'พิกัด: ' + node.latitude.toFixed(6) + ', ' + node.longitude.toFixed(6);"
// // // // //     "  document.getElementById('alertTime').textContent = 'เวลา: ' + new Date().toLocaleTimeString('th-TH');"
// // // // //     "  "
// // // // //     "  const modal = document.getElementById('alertModal');"
// // // // //     "  modal.style.display = 'block';"
// // // // //     "  "
// // // // //     "  // ทำให้พื้นหลังกระพริบ"
// // // // //     "  document.body.classList.add('flashing');"
// // // // //     "  "
// // // // //     "  // บันทึกประวัติ"
// // // // //     "  alertHistory.push({"
// // // // //     "    node: node.id,"
// // // // //     "    location: node.location,"
// // // // //     "    percent: node.percent,"
// // // // //     "    time: new Date().toLocaleTimeString('th-TH')"
// // // // //     "  });"
// // // // //     "  "
// // // // //     "  // เล่นเสียงเตือน (ถ้าต้องการ)"
// // // // //     "  playAlertSound();"
// // // // //     "}"
// // // // //     ""
// // // // //     "function playAlertSound() {"
// // // // //     "  try {"
// // // // //     "    const audio = new Audio('https://assets.mixkit.co/sfx/preview/mixkit-alarm-digital-clock-beep-989.mp3');"
// // // // //     "    audio.volume = 0.5;"
// // // // //     "    audio.play();"
// // // // //     "  } catch(e) {"
// // // // //     "    console.log('Could not play sound:', e);"
// // // // //     "  }"
// // // // //     "}"
// // // // //     ""
// // // // //     "function closeModal() {"
// // // // //     "  document.getElementById('alertModal').style.display = 'none';"
// // // // //     "  document.body.classList.remove('flashing');"
// // // // //     "}"
// // // // //     ""
// // // // //     "function clearThisAlert() {"
// // // // //     "  if(currentAlertNode) {"
// // // // //     "    fetch('/update?id=' + currentAlertNode.id + '&percent=30')"
// // // // //     "      .then(() => {"
// // // // //     "        updateData();"
// // // // //     "        closeModal();"
// // // // //     "      });"
// // // // //     "  }"
// // // // //     "}"
// // // // //     ""
// // // // //     "function toggleSimulator() {"
// // // // //     "  fetch('/simulate')"
// // // // //     "    .then(response => response.text())"
// // // // //     "    .then(text => {"
// // // // //     "      document.getElementById('simStatus').textContent = text;"
// // // // //     "      alert('Simulator: ' + text);"
// // // // //     "    });"
// // // // //     "}"
// // // // //     ""
// // // // //     "function testNode2() {"
// // // // //     "  const percent = Math.floor(Math.random() * 100);"
// // // // //     "  fetch('/update?id=2&percent=' + percent + '&lat=16.198365&lng=103.273233&location=สนาม3')"
// // // // //     "    .then(response => response.json())"
// // // // //     "    .then(data => {"
// // // // //     "      alert('Tested Node 2: ' + percent + '%');"
// // // // //     "      updateData();"
// // // // //     "    });"
// // // // //     "}"
// // // // //     ""
// // // // //     "function testAlert() {"
// // // // //     "  const testPercent = 92;"
// // // // //     "  const randomNode = Math.floor(Math.random() * 4) + 1;"
// // // // //     "  "
// // // // //     "  let lat, lng, location;"
// // // // //     "  switch(randomNode) {"
// // // // //     "    case 1: lat=16.199183; lng=103.273303; location='โรงยิม1'; break;"
// // // // //     "    case 2: lat=16.198365; lng=103.273233; location='สนาม3'; break;"
// // // // //     "    case 3: lat=16.199800; lng=103.274200; location='โรงอาหาร'; break;"
// // // // //     "    case 4: lat=16.200100; lng=103.274600; location='สนามกีฬา'; break;"
// // // // //     "  }"
// // // // //     "  "
// // // // //     "  fetch('/update?id=' + randomNode + '&percent=' + testPercent + '&lat=' + lat + '&lng=' + lng + '&location=' + location)"
// // // // //     "    .then(() => {"
// // // // //     "      alert('Test Alert: Node ' + randomNode + ' at ' + testPercent + '%');"
// // // // //     "      updateData();"
// // // // //     "    });"
// // // // //     "}"
// // // // //     ""
// // // // //     "function clearAllAlerts() {"
// // // // //     "  fetch('/clearalerts')"
// // // // //     "    .then(() => {"
// // // // //     "      alert('เคลียร์การแจ้งเตือนทั้งหมดแล้ว');"
// // // // //     "      updateData();"
// // // // //     "      closeModal();"
// // // // //     "    });"
// // // // //     "}"
// // // // //     ""
// // // // //     "function updateData() {"
// // // // //     "  fetch('/api')"
// // // // //     "    .then(response => response.json())"
// // // // //     "    .then(data => {"
// // // // //     "      let hasNewAlert = false;"
// // // // //     "      let latestAlertNode = null;"
// // // // //     "      "
// // // // //     "      data.forEach(node => {"
// // // // //     "        const card = document.getElementById('node-card-' + node.id);"
// // // // //     "        if(card) {"
// // // // //     "          // อัพเดทเปอร์เซ็นต์"
// // // // //     "          const percent = node.percent > 100 ? 100 : node.percent;"
// // // // //     "          card.querySelector('.bar').style.width = percent + '%';"
// // // // //     "          card.querySelector('.percent').textContent = node.percent + '%';"
// // // // //     "          "
// // // // //     "          // อัพเดทสถานะออนไลน์"
// // // // //     "          card.querySelector('.status').textContent = node.online ? '🟢 ONLINE' : '🔴 OFFLINE';"
// // // // //     "          card.querySelector('.status').className = 'status ' + (node.online ? 'on' : 'off');"
// // // // //     "          "
// // // // //     "          // อัพเดทสีและสถานะแจ้งเตือน"
// // // // //     "          if(node.percent >= 85) {"
// // // // //     "            card.classList.add('alert-card');"
// // // // //     "            card.querySelector('.bar').className = 'bar alert';"
// // // // //     "            "
// // // // //     "            // เพิ่ม badge ถ้ายังไม่มี"
// // // // //     "            if(!card.querySelector('.alert-badge')) {"
// // // // //     "              const badge = document.createElement('div');"
// // // // //     "              badge.className = 'alert-badge';"
// // // // //     "              badge.textContent = '🚨 เต็ม!';"
// // // // //     "              card.prepend(badge);"
// // // // //     "            }"
// // // // //     "            "
// // // // //     "            // ตรวจสอบว่าเป็น alert ใหม่หรือไม่"
// // // // //     "            if(node.alertTriggered && !alertHistory.find(h => h.node === node.id && h.percent === node.percent)) {"
// // // // //     "              hasNewAlert = true;"
// // // // //     "              latestAlertNode = node;"
// // // // //     "            }"
// // // // //     "          } else {"
// // // // //     "            card.classList.remove('alert-card');"
// // // // //     "            card.querySelector('.bar').className = 'bar ' + "
// // // // //     "              (node.percent >= 70 ? 'full' : "
// // // // //     "               node.percent >= 50 ? 'warning' : 'normal');"
// // // // //     "            "
// // // // //     "            // ลบ badge"
// // // // //     "            const badge = card.querySelector('.alert-badge');"
// // // // //     "            if(badge) badge.remove();"
// // // // //     "          }"
// // // // //     "        }"
// // // // //     "      });"
// // // // //     "      "
// // // // //     "      // แสดง pop-up ถ้ามี alert ใหม่"
// // // // //     "      if(hasNewAlert && latestAlertNode) {"
// // // // //     "        setTimeout(() => showAlert(latestAlertNode), 500);"
// // // // //     "      }"
// // // // //     "      "
// // // // //     "      // อัพเดทสถานะโดยรวม"
// // // // //     "      const activeAlerts = data.filter(node => node.percent >= 85).length;"
// // // // //     "      document.getElementById('statusText').textContent = "
// // // // //     "        activeAlerts > 0 ? "
// // // // //     "        '🚨 มี ' + activeAlerts + ' ถังเต็ม!' : "
// // // // //     "        'พร้อมใช้งาน';"
// // // // //     "      "
// // // // //     "      document.getElementById('statusText').style.color = activeAlerts > 0 ? '#ff3838' : '#27ae60';"
// // // // //     "    })"
// // // // //     "    .catch(error => console.error('Error:', error));"
// // // // //     "}"
// // // // //     ""
// // // // //     "// อัพเดทข้อมูลทุก 2 วินาที"
// // // // //     "setInterval(updateData, 2000);"
// // // // //     ""
// // // // //     "// โหลดข้อมูลครั้งแรก"
// // // // //     "window.onload = function() {"
// // // // //     "  updateData();"
// // // // //     "  // ตรวจสอบว่ามี alert อยู่แล้วหรือไม่"
// // // // //     "  setTimeout(() => {"
// // // // //     "    fetch('/api')"
// // // // //     "      .then(response => response.json())"
// // // // //     "      .then(data => {"
// // // // //     "        const firstAlert = data.find(node => node.percent >= 85);"
// // // // //     "        if(firstAlert) {"
// // // // //     "          setTimeout(() => showAlert(firstAlert), 1000);"
// // // // //     "        }"
// // // // //     "      });"
// // // // //     "  }, 1000);"
// // // // //     "}"
// // // // //     ""
// // // // //     "// ปิด modal เมื่อคลิกนอก pop-up"
// // // // //     "window.onclick = function(event) {"
// // // // //     "  const modal = document.getElementById('alertModal');"
// // // // //     "  if(event.target == modal) {"
// // // // //     "    closeModal();"
// // // // //     "  }"
// // // // //     "}"
// // // // //     ""
// // // // //     "// ปิด modal ด้วยปุ่ม ESC"
// // // // //     "document.addEventListener('keydown', function(event) {"
// // // // //     "  if(event.key === 'Escape') {"
// // // // //     "    closeModal();"
// // // // //     "  }"
// // // // //     "});"
// // // // //     "</script>"
// // // // //     "</body></html>";
    
// // // // //   server.send(200, "text/html", html);
// // // // // }

// // // // // /* ===== SIMULATOR ===== */
// // // // // void simulateSensorData() {
// // // // //   static unsigned long lastSimulation = 0;
  
// // // // //   if (!simulatorEnabled || (millis() - lastSimulation < 5000)) {
// // // // //     return;
// // // // //   }
  
// // // // //   // สุ่มข้อมูลสำหรับ Node 2-4
// // // // //   for (int i = 2; i <= 4; i++) {
// // // // //     if (millis() - node[i].lastUpdate > 30000) {
// // // // //       int randomPercent = random(10, 90);
// // // // //       node[i].percent = randomPercent;
// // // // //       node[i].lastUpdate = millis() - random(1000, 10000);
      
// // // // //       // สุ่มให้เกิด alert บ้าง
// // // // //       if (randomPercent >= 85 && !node[i].alertTriggered) {
// // // // //         node[i].alertTriggered = true;
// // // // //         node[i].alertActive = true;
// // // // //         node[i].lastAlertTime = millis();
// // // // //       }
      
// // // // //       Serial.print("🎲 Simulated Node ");
// // // // //       Serial.print(i);
// // // // //       Serial.print(": ");
// // // // //       Serial.print(randomPercent);
// // // // //       Serial.println("%");
// // // // //     }
// // // // //   }
  
// // // // //   lastSimulation = millis();
// // // // // }

// // // // // /* ===== SETUP ===== */
// // // // // void setup() {
// // // // //   Serial.begin(115200);
// // // // //   delay(1000);
  
// // // // //   Serial.println("\n==================================");
// // // // //   Serial.println("       NODE 1 - WEB SERVER");
// // // // //   Serial.println("==================================");
// // // // //   Serial.println("Location: โรงยิม 1");
// // // // //   Serial.println("==================================\n");
  
// // // // //   pinMode(TRIG_PIN, OUTPUT);
// // // // //   pinMode(ECHO_PIN, INPUT);
// // // // //   digitalWrite(TRIG_PIN, LOW);
  
// // // // //   // เชื่อมต่อ WiFi
// // // // //   WiFi.mode(WIFI_STA);
// // // // //   WiFi.begin(ssid, password);
  
// // // // //   Serial.print("Connecting to WiFi");
// // // // //   int attempts = 0;
// // // // //   while (WiFi.status() != WL_CONNECTED && attempts < 30) {
// // // // //     delay(500);
// // // // //     Serial.print(".");
// // // // //     attempts++;
// // // // //   }
  
// // // // //   if (WiFi.status() == WL_CONNECTED) {
// // // // //     Serial.println("\n✅ WiFi Connected!");
// // // // //     Serial.print("📱 IP Address: ");
// // // // //     Serial.println(WiFi.localIP());
// // // // //   } else {
// // // // //     Serial.println("\n❌ WiFi Connection Failed");
// // // // //   }
  
// // // // //   // ตั้งค่าข้อมูลเริ่มต้น
// // // // //   randomSeed(analogRead(0));
  
// // // // //   for (int i = 1; i <= 4; i++) {
// // // // //     node[i].sender = i;
// // // // //     node[i].percent = 0;
// // // // //     node[i].lastUpdate = millis() - 60000;
// // // // //     node[i].alertActive = false;
// // // // //     node[i].alertTriggered = false;
// // // // //     node[i].lastAlertTime = 0;
// // // // //   }
  
// // // // //   // ข้อมูลตำแหน่ง
// // // // //   node[1].latitude = 16.199183;
// // // // //   node[1].longitude = 103.273303;
// // // // //   strcpy(node[1].location, "โรงยิม 1");
  
// // // // //   node[2].latitude = 16.198365;
// // // // //   node[2].longitude = 103.273233;
// // // // //   strcpy(node[2].location, "สนาม 3");
  
// // // // //   node[3].latitude = 16.199800;
// // // // //   node[3].longitude = 103.274200;
// // // // //   strcpy(node[3].location, "โรงอาหาร");
  
// // // // //   node[4].latitude = 16.200100;
// // // // //   node[4].longitude = 103.274600;
// // // // //   strcpy(node[4].location, "สนามกีฬา");
  
// // // // //   // ตั้งค่าเว็บเซิร์ฟเวอร์
// // // // //   server.on("/", handleRoot);
// // // // //   server.on("/api", handleAPI);
// // // // //   server.on("/update", handleUpdate);
// // // // //   server.on("/simulate", handleSimulate);
// // // // //   server.on("/clearalerts", handleClearAlerts);
// // // // //   server.begin();
  
// // // // //   Serial.println("\n✅ Web Server Started");
// // // // //   Serial.println("🌐 Open: http://" + WiFi.localIP().toString());
// // // // //   Serial.println("\n🚨 Alert System Ready!");
// // // // //   Serial.println("⚠️  Pop-up will appear when trash > 85%");
// // // // // }

// // // // // /* ===== LOOP ===== */
// // // // // void loop() {
// // // // //   server.handleClient();
  
// // // // //   static unsigned long lastSensorUpdate = 0;
// // // // //   static unsigned long lastStatus = 0;
  
// // // // //   // อ่านเซนเซอร์ Node 1 ทุก 2 วินาที
// // // // //   if (millis() - lastSensorUpdate >= 2000) {
// // // // //     long distance = readDistance();
// // // // //     int percent = map(distance, BIN_HEIGHT, 5, 0, 100);
// // // // //     percent = constrain(percent, 0, 100);
    
// // // // //     // ตั้งค่า alert ถ้าเกิน 85%
// // // // //     if (percent >= 85 && !node[1].alertTriggered) {
// // // // //       node[1].alertTriggered = true;
// // // // //       node[1].alertActive = true;
// // // // //       node[1].lastAlertTime = millis();
// // // // //     } else if (percent < 70 && node[1].alertActive) {
// // // // //       node[1].alertActive = false;
// // // // //       node[1].alertTriggered = false;
// // // // //     }
    
// // // // //     node[1].percent = percent;
// // // // //     node[1].lastUpdate = millis();
    
// // // // //     Serial.print("📊 Node 1: ");
// // // // //     Serial.print(distance);
// // // // //     Serial.print("cm = ");
// // // // //     Serial.print(percent);
// // // // //     Serial.println("%");
    
// // // // //     lastSensorUpdate = millis();
// // // // //   }
  
// // // // //   // Simulate data ถ้าต้องการ
// // // // //   simulateSensorData();
  
// // // // //   // ตรวจสอบและส่งการแจ้งเตือน
// // // // //   checkAndSendAlerts();
  
// // // // //   // แสดงสถานะทุก 10 วินาที
// // // // //   if (millis() - lastStatus >= 10000) {
// // // // //     int alertCount = 0;
// // // // //     Serial.println("\n📡 SYSTEM STATUS:");
    
// // // // //     for (int i = 1; i <= 4; i++) {
// // // // //       if (node[i].percent >= 85) alertCount++;
// // // // //       Serial.printf("Node %d (%s): %d%% %s\n", 
// // // // //         i, node[i].location, node[i].percent,
// // // // //         node[i].percent >= 85 ? "🚨" : "");
// // // // //     }
    
// // // // //     if (alertCount > 0) {
// // // // //       Serial.printf("🚨 ALERT: %d bins are full!\n", alertCount);
// // // // //     }
    
// // // // //     lastStatus = millis();
// // // // //   }
  
// // // // //   delay(10);
// // // // // }
// // // // #include <WiFi.h>
// // // // #include <WebServer.h>
// // // // #include <esp_now.h>
// // // // #include <esp_wifi.h>

// // // // /* ===== SENSOR ===== */
// // // // #define TRIG_PIN 5
// // // // #define ECHO_PIN 18
// // // // #define BIN_HEIGHT 95

// // // // /* ===== WIFI ===== */
// // // // const char* ssid = "iPhone13";
// // // // const char* password = "09090909";

// // // // /* ===== WEB ===== */
// // // // WebServer server(80);

// // // // /* ===== STRUCT ===== */
// // // // typedef struct {
// // // //   uint8_t sender;
// // // //   uint8_t percent;
// // // //   float latitude;
// // // //   float longitude;
// // // //   char location[32];
// // // //   unsigned long lastUpdate;
// // // //   bool alertActive;
// // // //   unsigned long lastAlertTime;
// // // //   bool alertTriggered;
// // // // } TrashData;

// // // // /* ===== GLOBAL VARIABLES ===== */
// // // // TrashData node[5];
// // // // bool simulatorEnabled = false;
// // // // bool globalAlertActive = false;
// // // // unsigned long lastNotificationTime = 0;

// // // // /* ===== SENSOR FUNCTION ===== */
// // // // long readDistance() {
// // // //   digitalWrite(TRIG_PIN, LOW);
// // // //   delayMicroseconds(2);
// // // //   digitalWrite(TRIG_PIN, HIGH);
// // // //   delayMicroseconds(10);
// // // //   digitalWrite(TRIG_PIN, LOW);

// // // //   long d = pulseIn(ECHO_PIN, HIGH, 30000);
// // // //   if (d == 0) return BIN_HEIGHT;
// // // //   return d * 0.034 / 2;
// // // // }

// // // // /* ===== HTTP API ENDPOINTS ===== */
// // // // void handleUpdate() {
// // // //   if (server.hasArg("id") && server.hasArg("percent")) {
// // // //     int id = server.arg("id").toInt();
// // // //     int percent = server.arg("percent").toInt();
    
// // // //     if (id >= 1 && id <= 4) {
// // // //       node[id].percent = constrain(percent, 0, 100);
// // // //       node[id].sender = id;
// // // //       node[id].lastUpdate = millis();
      
// // // //       if (server.hasArg("lat") && server.hasArg("lng")) {
// // // //         node[id].latitude = server.arg("lat").toFloat();
// // // //         node[id].longitude = server.arg("lng").toFloat();
// // // //       }
      
// // // //       if (server.hasArg("location")) {
// // // //         String loc = server.arg("location");
// // // //         loc.toCharArray(node[id].location, 32);
// // // //       }
      
// // // //       // ตั้งค่า alert ถ้าเกิน 85%
// // // //       if (percent >= 85 && !node[id].alertTriggered) {
// // // //         node[id].alertTriggered = true;
// // // //         node[id].alertActive = true;
// // // //         node[id].lastAlertTime = millis();
// // // //       } else if (percent < 70 && node[id].alertActive) {
// // // //         node[id].alertActive = false;
// // // //         node[id].alertTriggered = false;
// // // //       }
      
// // // //       Serial.print("✅ Updated Node ");
// // // //       Serial.print(id);
// // // //       Serial.print(" to ");
// // // //       Serial.print(percent);
// // // //       Serial.println("%");
      
// // // //       server.send(200, "application/json", "{\"status\":\"ok\",\"node\":" + String(id) + ",\"percent\":" + String(percent) + "}");
// // // //       return;
// // // //     }
// // // //   }
// // // //   server.send(400, "application/json", "{\"status\":\"error\",\"message\":\"Bad request\"}");
// // // // }

// // // // void handleAPI() {
// // // //   String json = "[";
// // // //   for (int i = 1; i <= 4; i++) {
// // // //     if (i > 1) json += ",";
// // // //     json += "{";
// // // //     json += "\"id\":" + String(i) + ",";
// // // //     json += "\"percent\":" + String(node[i].percent) + ",";
// // // //     json += "\"latitude\":" + String(node[i].latitude, 6) + ",";
// // // //     json += "\"longitude\":" + String(node[i].longitude, 6) + ",";
// // // //     json += "\"location\":\"" + String(node[i].location) + "\",";
// // // //     json += "\"online\":" + String((millis() - node[i].lastUpdate) < 10000 ? "true" : "false") + ",";
// // // //     json += "\"alertActive\":" + String(node[i].alertActive ? "true" : "false") + ",";
// // // //     json += "\"alertTriggered\":" + String(node[i].alertTriggered ? "true" : "false") + ",";
// // // //     json += "\"lastUpdate\":" + String(node[i].lastUpdate);
// // // //     json += "}";
// // // //   }
// // // //   json += "]";
  
// // // //   server.send(200, "application/json", json);
// // // // }

// // // // void handleSimulate() {
// // // //   simulatorEnabled = !simulatorEnabled;
// // // //   String message = simulatorEnabled ? "Simulator ENABLED" : "Simulator DISABLED";
// // // //   server.send(200, "text/plain", message);
// // // //   Serial.println("🔧 " + message);
// // // // }

// // // // void handleClearAlerts() {
// // // //   for (int i = 1; i <= 4; i++) {
// // // //     node[i].alertActive = false;
// // // //     node[i].alertTriggered = false;
// // // //   }
// // // //   globalAlertActive = false;
// // // //   server.send(200, "text/plain", "Alerts cleared");
// // // //   Serial.println("🔔 All alerts cleared");
// // // // }

// // // // void handleResetNode() {
// // // //   if (server.hasArg("id")) {
// // // //     int id = server.arg("id").toInt();
// // // //     if (id >= 1 && id <= 4) {
// // // //       node[id].percent = 0;
// // // //       node[id].alertActive = false;
// // // //       node[id].alertTriggered = false;
// // // //       node[id].lastUpdate = millis();
      
// // // //       server.send(200, "application/json", "{\"status\":\"ok\",\"message\":\"Node " + String(id) + " reset\"}");
// // // //       Serial.println("🔄 Node " + String(id) + " reset");
// // // //       return;
// // // //     }
// // // //   }
// // // //   server.send(400, "application/json", "{\"status\":\"error\",\"message\":\"Bad request\"}");
// // // // }

// // // // /* ===== CHECK AND SEND ALERTS ===== */
// // // // void checkAndSendAlerts() {
// // // //   static unsigned long lastAlertCheck = 0;
  
// // // //   if (millis() - lastAlertCheck < 5000) {
// // // //     return;
// // // //   }
  
// // // //   globalAlertActive = false;
  
// // // //   for (int i = 1; i <= 4; i++) {
// // // //     if (node[i].percent >= 85 && !node[i].alertTriggered) {
// // // //       node[i].alertActive = true;
// // // //       node[i].alertTriggered = true;
// // // //       node[i].lastAlertTime = millis();
// // // //       globalAlertActive = true;
      
// // // //       Serial.print("🚨 ALERT: Node ");
// // // //       Serial.print(i);
// // // //       Serial.print(" (");
// // // //       Serial.print(node[i].location);
// // // //       Serial.print(") is ");
// // // //       Serial.print(node[i].percent);
// // // //       Serial.println("% FULL!");
      
// // // //       Serial.println("==================================");
// // // //       Serial.println("         🚨 TRASH ALERT 🚨");
// // // //       Serial.println("==================================");
// // // //       Serial.print("Location: ");
// // // //       Serial.println(node[i].location);
// // // //       Serial.print("Node: ");
// // // //       Serial.println(i);
// // // //       Serial.print("Level: ");
// // // //       Serial.print(node[i].percent);
// // // //       Serial.println("%");
// // // //       Serial.print("Coordinates: ");
// // // //       Serial.print(node[i].latitude, 6);
// // // //       Serial.print(", ");
// // // //       Serial.println(node[i].longitude, 6);
// // // //       Serial.println("==================================");
      
// // // //       // อัพเดทเวลาการแจ้งเตือนล่าสุด
// // // //       lastNotificationTime = millis();
// // // //     } else if (node[i].percent < 70 && node[i].alertActive) {
// // // //       node[i].alertActive = false;
// // // //       node[i].alertTriggered = false;
// // // //       Serial.print("✅ Alert cleared for Node ");
// // // //       Serial.println(i);
// // // //     }
// // // //   }
  
// // // //   lastAlertCheck = millis();
// // // // }

// // // // /* ===== WEB CARD ===== */
// // // // String card(int id) {
// // // //   bool online = (millis() - node[id].lastUpdate) < 10000;
// // // //   unsigned long secondsAgo = (millis() - node[id].lastUpdate) / 1000;
  
// // // //   String mapLink = "https://www.google.com/maps?q=" +
// // // //                    String(node[id].latitude, 6) + "," +
// // // //                    String(node[id].longitude, 6);

// // // //   int displayPercent = node[id].percent;

// // // //   String colorClass = "normal";
// // // //   String alertBadge = "";
// // // //   String statusIcon = "🟢";
// // // //   String statusText = "ปกติ";
  
// // // //   if (node[id].percent >= 85) {
// // // //     colorClass = "alert";
// // // //     alertBadge = "<div class='alert-badge'><i class='fas fa-exclamation-triangle'></i> เต็มแล้ว!</div>";
// // // //     statusIcon = "🔴";
// // // //     statusText = "เต็มแล้ว!";
// // // //   } else if (displayPercent >= 70) {
// // // //     colorClass = "warning";
// // // //     statusIcon = "🟡";
// // // //     statusText = "เกือบเต็ม";
// // // //   } else if (displayPercent >= 50) {
// // // //     colorClass = "normal";
// // // //     statusIcon = "🟢";
// // // //     statusText = "ปานกลาง";
// // // //   } else {
// // // //     colorClass = "good";
// // // //     statusIcon = "🟢";
// // // //     statusText = "ว่าง";
// // // //   }

// // // //   String lastUpdate = "";
// // // //   if (secondsAgo < 60) {
// // // //     lastUpdate = "อัพเดท " + String(secondsAgo) + " วินาทีที่แล้ว";
// // // //   } else if (secondsAgo < 3600) {
// // // //     lastUpdate = "อัพเดท " + String(secondsAgo / 60) + " นาทีที่แล้ว";
// // // //   } else {
// // // //     lastUpdate = "อัพเดท " + String(secondsAgo / 3600) + " ชั่วโมงที่แล้ว";
// // // //   }

// // // //   String connectionInfo = "";
// // // //   if (id == 1) connectionInfo = "<small class='connection-label'><i class='fas fa-microchip'></i> เซ็นเซอร์ในตัว</small>";
// // // //   else if (id == 2) connectionInfo = "<small class='connection-label'><i class='fas fa-wifi'></i> WiFi HTTP</small>";

// // // //   String actionButtons = "";
// // // //   if (node[id].percent >= 85) {
// // // //     actionButtons = 
// // // //       "<div class='action-buttons'>"
// // // //       "<button class='action-btn reset-btn' onclick='resetNode(" + String(id) + ")'><i class='fas fa-redo'></i> รีเซ็ต</button>"
// // // //       "<button class='action-btn clear-btn' onclick='clearNodeAlert(" + String(id) + ")'><i class='fas fa-check'></i> จัดการแล้ว</button>"
// // // //       "</div>";
// // // //   }

// // // //   return
// // // //     "<div class='card " + String(node[id].alertActive ? "alert-card" : "") + "' id='node-card-" + String(id) + "'>" +
// // // //     alertBadge +
// // // //     "<div class='card-header'>"
// // // //     "<h3><i class='fas fa-trash-alt'></i> " + String(node[id].location) + "</h3>"
// // // //     + connectionInfo +
// // // //     "</div>"
// // // //     "<div class='node-info'>"
// // // //     "<div class='node-id'><i class='fas fa-microchip'></i> Node " + String(id) + "</div>"
// // // //     "<div class='status-display'>"
// // // //     "<span class='status-icon'>" + statusIcon + "</span>"
// // // //     "<span class='status-text'>" + statusText + "</span>"
// // // //     "</div>"
// // // //     "</div>"
    
// // // //     "<div class='progress-container'>"
// // // //     "<div class='progress-labels'>"
// // // //     "<span>ระดับขยะ:</span>"
// // // //     "<span class='percent-display'>" + String(node[id].percent) + "%</span>"
// // // //     "</div>"
// // // //     "<div class='progress-bar'>"
// // // //     "<div class='progress-fill " + colorClass + "' style='width:" + String(displayPercent > 100 ? 100 : displayPercent) + "%'></div>"
// // // //     "</div>"
// // // //     "<div class='progress-markers'>"
// // // //     "<span>0%</span><span>50%</span><span>100%</span>"
// // // //     "</div>"
// // // //     "</div>"
    
// // // //     "<div class='card-details'>"
// // // //     "<div class='detail-row'>"
// // // //     "<i class='fas fa-map-marker-alt'></i>"
// // // //     "<span>พิกัด: " + String(node[id].latitude, 6) + ", " + String(node[id].longitude, 6) + "</span>"
// // // //     "</div>"
// // // //     "<div class='detail-row'>"
// // // //     "<i class='fas fa-clock'></i>"
// // // //     "<span>" + lastUpdate + "</span>"
// // // //     "</div>"
// // // //     "<div class='detail-row'>"
// // // //     "<i class='fas fa-satellite-dish'></i>"
// // // //     "<span class='connection-status " + String(online?"online":"offline") + "'>" + (online?"ออนไลน์":"ออฟไลน์") + "</span>"
// // // //     "</div>"
// // // //     "</div>"
    
// // // //     + actionButtons +
    
// // // //     "<div class='card-footer'>"
// // // //     "<a href='" + mapLink + "' target='_blank' class='map-link'><i class='fas fa-directions'></i> นำทาง</a>"
// // // //     "<button class='info-btn' onclick='showNodeDetails(" + String(id) + ")'><i class='fas fa-info-circle'></i> รายละเอียด</button>"
// // // //     "</div>"
// // // //     "</div>";
// // // // }

// // // // /* ===== WEB ROOT ===== */
// // // // void handleRoot() {
// // // //   // นับจำนวนถังที่เต็ม
// // // //   int fullBins = 0;
// // // //   int warningBins = 0;
// // // //   int totalPercent = 0;
  
// // // //   for (int i = 1; i <= 4; i++) {
// // // //     totalPercent += node[i].percent;
// // // //     if (node[i].percent >= 85) fullBins++;
// // // //     else if (node[i].percent >= 70) warningBins++;
// // // //   }
  
// // // //   int avgPercent = totalPercent / 4;
  
// // // //   String systemStatus = "ปกติ";
// // // //   String statusColor = "#27ae60";
// // // //   String statusIcon = "🟢";
  
// // // //   if (fullBins > 0) {
// // // //     systemStatus = "มี " + String(fullBins) + " ถังเต็ม";
// // // //     statusColor = "#ff3838";
// // // //     statusIcon = "🔴";
// // // //   } else if (warningBins > 0) {
// // // //     systemStatus = "มี " + String(warningBins) + " ถังเกือบเต็ม";
// // // //     statusColor = "#f39c12";
// // // //     statusIcon = "🟡";
// // // //   }

// // // //   String html =
// // // //   "<!DOCTYPE html><html><head>"
// // // //   "<meta charset='UTF-8'>"
// // // //   "<meta name='viewport' content='width=device-width, initial-scale=1.0'>"
// // // //   "<title>ระบบจัดการถังขยะอัจฉริยะ</title>"
// // // //   "<link rel='stylesheet' href='https://cdnjs.cloudflare.com/ajax/libs/font-awesome/6.0.0/css/all.min.css'>"
// // // //   "<style>"
// // // //   "* { margin: 0; padding: 0; box-sizing: border-box; }"
  
// // // //   "body {"
// // // //   "  font-family: 'Segoe UI', 'Prompt', sans-serif;"
// // // //   "  background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);"
// // // //   "  min-height: 100vh;"
// // // //   "  padding: 20px;"
// // // //   "  color: #333;"
// // // //   "}"
  
// // // //   ".container {"
// // // //   "  max-width: 1400px;"
// // // //   "  margin: 0 auto;"
// // // //   "}"
  
// // // //   "/* Header Styles */"
// // // //   ".header {"
// // // //   "  background: rgba(255, 255, 255, 0.95);"
// // // //   "  border-radius: 20px;"
// // // //   "  padding: 25px;"
// // // //   "  margin-bottom: 30px;"
// // // //   "  box-shadow: 0 10px 30px rgba(0, 0, 0, 0.1);"
// // // //   "  backdrop-filter: blur(10px);"
// // // //   "}"
  
// // // //   ".header-content {"
// // // //   "  display: flex;"
// // // //   "  justify-content: space-between;"
// // // //   "  align-items: center;"
// // // //   "  flex-wrap: wrap;"
// // // //   "  gap: 20px;"
// // // //   "}"
  
// // // //   ".title-section h1 {"
// // // //   "  color: #2c3e50;"
// // // //   "  margin-bottom: 10px;"
// // // //   "  font-size: 28px;"
// // // //   "}"
  
// // // //   ".title-section p {"
// // // //   "  color: #7f8c8d;"
// // // //   "  font-size: 14px;"
// // // //   "}"
  
// // // //   ".stats-section {"
// // // //   "  display: flex;"
// // // //   "  gap: 20px;"
// // // //   "  flex-wrap: wrap;"
// // // //   "}"
  
// // // //   ".stat-item {"
// // // //   "  background: #f8f9fa;"
// // // //   "  padding: 15px 20px;"
// // // //   "  border-radius: 12px;"
// // // //   "  text-align: center;"
// // // //   "  min-width: 120px;"
// // // //   "}"
  
// // // //   ".stat-value {"
// // // //   "  font-size: 28px;"
// // // //   "  font-weight: bold;"
// // // //   "  color: #2c3e50;"
// // // //   "}"
  
// // // //   ".stat-label {"
// // // //   "  font-size: 12px;"
// // // //   "  color: #7f8c8d;"
// // // //   "  margin-top: 5px;"
// // // //   "}"
  
// // // //   ".system-status {"
// // // //   "  background: " + String(statusColor) + ";"
// // // //   "  color: white;"
// // // //   "  padding: 12px 25px;"
// // // //   "  border-radius: 12px;"
// // // //   "  font-weight: bold;"
// // // //   "  display: flex;"
// // // //   "  align-items: center;"
// // // //   "  gap: 10px;"
// // // //   "}"
  
// // // //   "/* Controls */"
// // // //   ".controls-section {"
// // // //   "  background: rgba(255, 255, 255, 0.95);"
// // // //   "  border-radius: 20px;"
// // // //   "  padding: 20px;"
// // // //   "  margin-bottom: 30px;"
// // // //   "  box-shadow: 0 10px 30px rgba(0, 0, 0, 0.1);"
// // // //   "}"
  
// // // //   ".controls-title {"
// // // //   "  margin-bottom: 15px;"
// // // //   "  color: #2c3e50;"
// // // //   "  font-size: 18px;"
// // // //   "}"
  
// // // //   ".controls-grid {"
// // // //   "  display: grid;"
// // // //   "  grid-template-columns: repeat(auto-fit, minmax(200px, 1fr));"
// // // //   "  gap: 15px;"
// // // //   "}"
  
// // // //   ".control-btn {"
// // // //   "  background: #3498db;"
// // // //   "  color: white;"
// // // //   "  border: none;"
// // // //   "  padding: 12px 20px;"
// // // //   "  border-radius: 10px;"
// // // //   "  cursor: pointer;"
// // // //   "  font-size: 14px;"
// // // //   "  font-weight: 500;"
// // // //   "  display: flex;"
// // // //   "  align-items: center;"
// // // //   "  justify-content: center;"
// // // //   "  gap: 8px;"
// // // //   "  transition: all 0.3s;"
// // // //   "}"
  
// // // //   ".control-btn:hover {"
// // // //   "  transform: translateY(-2px);"
// // // //   "  box-shadow: 0 5px 15px rgba(52, 152, 219, 0.3);"
// // // //   "}"
  
// // // //   ".control-btn.danger { background: #ff3838; }"
// // // //   ".control-btn.danger:hover { box-shadow: 0 5px 15px rgba(255, 56, 56, 0.3); }"
// // // //   ".control-btn.warning { background: #f39c12; }"
// // // //   ".control-btn.warning:hover { box-shadow: 0 5px 15px rgba(243, 156, 18, 0.3); }"
// // // //   ".control-btn.success { background: #27ae60; }"
// // // //   ".control-btn.success:hover { box-shadow: 0 5px 15px rgba(39, 174, 96, 0.3); }"
  
// // // //   "/* Cards Grid */"
// // // //   ".cards-grid {"
// // // //   "  display: grid;"
// // // //   "  grid-template-columns: repeat(auto-fit, minmax(350px, 1fr));"
// // // //   "  gap: 25px;"
// // // //   "  margin-bottom: 30px;"
// // // //   "}"
  
// // // //   "/* Card Styles */"
// // // //   ".card {"
// // // //   "  background: rgba(255, 255, 255, 0.95);"
// // // //   "  border-radius: 20px;"
// // // //   "  padding: 25px;"
// // // //   "  box-shadow: 0 10px 30px rgba(0, 0, 0, 0.1);"
// // // //   "  transition: all 0.3s;"
// // // //   "  position: relative;"
// // // //   "  overflow: hidden;"
// // // //   "}"
  
// // // //   ".card:hover {"
// // // //   "  transform: translateY(-5px);"
// // // //   "  box-shadow: 0 15px 40px rgba(0, 0, 0, 0.15);"
// // // //   "}"
  
// // // //   ".alert-card {"
// // // //   "  border: 3px solid #ff3838;"
// // // //   "  animation: pulse 2s infinite;"
// // // //   "}"
  
// // // //   ".alert-badge {"
// // // //   "  position: absolute;"
// // // //   "  top: 15px;"
// // // //   "  right: 15px;"
// // // //   "  background: #ff3838;"
// // // //   "  color: white;"
// // // //   "  padding: 8px 15px;"
// // // //   "  border-radius: 20px;"
// // // //   "  font-size: 12px;"
// // // //   "  font-weight: bold;"
// // // //   "  display: flex;"
// // // //   "  align-items: center;"
// // // //   "  gap: 5px;"
// // // //   "  animation: pulse 1s infinite;"
// // // //   "  z-index: 1;"
// // // //   "}"
  
// // // //   ".card-header {"
// // // //   "  margin-bottom: 20px;"
// // // //   "}"
  
// // // //   ".card-header h3 {"
// // // //   "  color: #2c3e50;"
// // // //   "  font-size: 20px;"
// // // //   "  margin-bottom: 5px;"
// // // //   "  display: flex;"
// // // //   "  align-items: center;"
// // // //   "  gap: 10px;"
// // // //   "}"
  
// // // //   ".connection-label {"
// // // //   "  background: #e8f4fc;"
// // // //   "  color: #3498db;"
// // // //   "  padding: 4px 10px;"
// // // //   "  border-radius: 12px;"
// // // //   "  font-size: 12px;"
// // // //   "  display: inline-flex;"
// // // //   "  align-items: center;"
// // // //   "  gap: 5px;"
// // // //   "}"
  
// // // //   ".node-info {"
// // // //   "  display: flex;"
// // // //   "  justify-content: space-between;"
// // // //   "  align-items: center;"
// // // //   "  margin-bottom: 20px;"
// // // //   "}"
  
// // // //   ".node-id {"
// // // //   "  background: #e8f4fc;"
// // // //   "  color: #3498db;"
// // // //   "  padding: 6px 12px;"
// // // //   "  border-radius: 15px;"
// // // //   "  font-size: 13px;"
// // // //   "  font-weight: 500;"
// // // //   "  display: inline-flex;"
// // // //   "  align-items: center;"
// // // //   "  gap: 6px;"
// // // //   "}"
  
// // // //   ".status-display {"
// // // //   "  display: flex;"
// // // //   "  align-items: center;"
// // // //   "  gap: 8px;"
// // // //   "}"
  
// // // //   ".status-icon { font-size: 18px; }"
// // // //   ".status-text { font-size: 14px; font-weight: 500; }"
  
// // // //   "/* Progress Bar */"
// // // //   ".progress-container {"
// // // //   "  margin-bottom: 25px;"
// // // //   "}"
  
// // // //   ".progress-labels {"
// // // //   "  display: flex;"
// // // //   "  justify-content: space-between;"
// // // //   "  align-items: center;"
// // // //   "  margin-bottom: 8px;"
// // // //   "  font-size: 14px;"
// // // //   "}"
  
// // // //   ".percent-display {"
// // // //   "  font-size: 24px;"
// // // //   "  font-weight: bold;"
// // // //   "  color: #2c3e50;"
// // // //   "}"
  
// // // //   ".progress-bar {"
// // // //   "  height: 20px;"
// // // //   "  background: #ecf0f1;"
// // // //   "  border-radius: 10px;"
// // // //   "  overflow: hidden;"
// // // //   "  margin-bottom: 5px;"
// // // //   "}"
  
// // // //   ".progress-fill {"
// // // //   "  height: 100%;"
// // // //   "  border-radius: 10px;"
// // // //   "  transition: width 0.5s;"
// // // //   "}"
  
// // // //   ".progress-fill.good { background: linear-gradient(90deg, #2ecc71, #27ae60); }"
// // // //   ".progress-fill.normal { background: linear-gradient(90deg, #3498db, #2980b9); }"
// // // //   ".progress-fill.warning { background: linear-gradient(90deg, #f39c12, #e67e22); }"
// // // //   ".progress-fill.alert { background: linear-gradient(90deg, #ff3838, #ff0000); animation: pulse 1s infinite; }"
  
// // // //   ".progress-markers {"
// // // //   "  display: flex;"
// // // //   "  justify-content: space-between;"
// // // //   "  font-size: 12px;"
// // // //   "  color: #7f8c8d;"
// // // //   "}"
  
// // // //   "/* Card Details */"
// // // //   ".card-details {"
// // // //   "  margin-bottom: 20px;"
// // // //   "}"
  
// // // //   ".detail-row {"
// // // //   "  display: flex;"
// // // //   "  align-items: center;"
// // // //   "  gap: 10px;"
// // // //   "  margin-bottom: 10px;"
// // // //   "  font-size: 14px;"
// // // //   "}"
  
// // // //   ".detail-row i {"
// // // //   "  color: #3498db;"
// // // //   "  width: 16px;"
// // // //   "}"
  
// // // //   ".connection-status {"
// // // //   "  padding: 3px 10px;"
// // // //   "  border-radius: 12px;"
// // // //   "  font-size: 12px;"
// // // //   "  font-weight: 500;"
// // // //   "}"
  
// // // //   ".connection-status.online { background: #d5f4e6; color: #27ae60; }"
// // // //   ".connection-status.offline { background: #fdeaea; color: #e74c3c; }"
  
// // // //   "/* Action Buttons */"
// // // //   ".action-buttons {"
// // // //   "  display: flex;"
// // // //   "  gap: 10px;"
// // // //   "  margin-bottom: 20px;"
// // // //   "}"
  
// // // //   ".action-btn {"
// // // //   "  flex: 1;"
// // // //   "  padding: 10px;"
// // // //   "  border: none;"
// // // //   "  border-radius: 10px;"
// // // //   "  cursor: pointer;"
// // // //   "  font-size: 14px;"
// // // //   "  font-weight: 500;"
// // // //   "  display: flex;"
// // // //   "  align-items: center;"
// // // //   "  justify-content: center;"
// // // //   "  gap: 8px;"
// // // //   "  transition: all 0.3s;"
// // // //   "}"
  
// // // //   ".reset-btn {"
// // // //   "  background: #f8f9fa;"
// // // //   "  color: #3498db;"
// // // //   "  border: 1px solid #3498db;"
// // // //   "}"
  
// // // //   ".reset-btn:hover { background: #e8f4fc; }"
  
// // // //   ".clear-btn {"
// // // //   "  background: #27ae60;"
// // // //   "  color: white;"
// // // //   "}"
  
// // // //   ".clear-btn:hover { background: #229954; }"
  
// // // //   "/* Card Footer */"
// // // //   ".card-footer {"
// // // //   "  display: flex;"
// // // //   "  gap: 10px;"
// // // //   "}"
  
// // // //   ".map-link, .info-btn {"
// // // //   "  flex: 1;"
// // // //   "  text-align: center;"
// // // //   "  padding: 10px;"
// // // //   "  border-radius: 10px;"
// // // //   "  text-decoration: none;"
// // // //   "  font-size: 14px;"
// // // //   "  font-weight: 500;"
// // // //   "  transition: all 0.3s;"
// // // //   "  display: flex;"
// // // //   "  align-items: center;"
// // // //   "  justify-content: center;"
// // // //   "  gap: 8px;"
// // // //   "}"
  
// // // //   ".map-link {"
// // // //   "  background: #3498db;"
// // // //   "  color: white;"
// // // //   "}"
  
// // // //   ".map-link:hover {"
// // // //   "  background: #2980b9;"
// // // //   "  transform: translateY(-2px);"
// // // //   "}"
  
// // // //   ".info-btn {"
// // // //   "  background: #f8f9fa;"
// // // //   "  color: #7f8c8d;"
// // // //   "  border: 1px solid #ddd;"
// // // //   "  cursor: pointer;"
// // // //   "}"
  
// // // //   ".info-btn:hover {"
// // // //   "  background: #e8e8e8;"
// // // //   "  transform: translateY(-2px);"
// // // //   "}"
  
// // // //   "/* Footer */"
// // // //   ".footer {"
// // // //   "  text-align: center;"
// // // //   "  color: white;"
// // // //   "  margin-top: 40px;"
// // // //   "  padding: 20px;"
// // // //   "  font-size: 14px;"
// // // //   "}"
  
// // // //   ".footer-info {"
// // // //   "  display: flex;"
// // // //   "  justify-content: center;"
// // // //   "  gap: 30px;"
// // // //   "  margin-bottom: 10px;"
// // // //   "  flex-wrap: wrap;"
// // // //   "}"
  
// // // //   "/* Notification */"
// // // //   ".notification {"
// // // //   "  position: fixed;"
// // // //   "  top: 20px;"
// // // //   "  right: 20px;"
// // // //   "  background: #ff3838;"
// // // //   "  color: white;"
// // // //   "  padding: 20px 25px;"
// // // //   "  border-radius: 15px;"
// // // //   "  box-shadow: 0 10px 30px rgba(255, 56, 56, 0.3);"
// // // //   "  z-index: 1000;"
// // // //   "  animation: slideIn 0.5s, pulse 2s infinite;"
// // // //   "  max-width: 400px;"
// // // //   "  display: none;"
// // // //   "}"
  
// // // //   ".notification-content {"
// // // //   "  display: flex;"
// // // //   "  align-items: center;"
// // // //   "  gap: 15px;"
// // // //   "}"
  
// // // //   ".notification-icon { font-size: 28px; }"
  
// // // //   ".notification-text h4 {"
// // // //   "  margin: 0 0 5px 0;"
// // // //   "  font-size: 16px;"
// // // //   "}"
  
// // // //   ".notification-text p {"
// // // //   "  margin: 0;"
// // // //   "  font-size: 14px;"
// // // //   "  opacity: 0.9;"
// // // //   "}"
  
// // // //   ".close-notification {"
// // // //   "  background: none;"
// // // //   "  border: none;"
// // // //   "  color: white;"
// // // //   "  font-size: 20px;"
// // // //   "  cursor: pointer;"
// // // //   "  padding: 0;"
// // // //   "  margin-left: 10px;"
// // // //   "}"
  
// // // //   "/* Animations */"
// // // //   "@keyframes pulse {"
// // // //   "  0% { box-shadow: 0 0 0 0 rgba(255, 56, 56, 0.7); }"
// // // //   "  70% { box-shadow: 0 0 0 15px rgba(255, 56, 56, 0); }"
// // // //   "  100% { box-shadow: 0 0 0 0 rgba(255, 56, 56, 0); }"
// // // //   "}"
  
// // // //   "@keyframes slideIn {"
// // // //   "  from { transform: translateX(100%); opacity: 0; }"
// // // //   "  to { transform: translateX(0); opacity: 1; }"
// // // //   "}"
  
// // // //   "/* Responsive */"
// // // //   "@media (max-width: 768px) {"
// // // //   "  .cards-grid { grid-template-columns: 1fr; }"
// // // //   "  .header-content { flex-direction: column; }"
// // // //   "  .stats-section { justify-content: center; }"
// // // //   "}"
// // // //   "</style>"
// // // //   "</head><body>"
  
// // // //   "<div class='notification' id='notification'>"
// // // //   "  <div class='notification-content'>"
// // // //   "    <div class='notification-icon'>🚨</div>"
// // // //   "    <div class='notification-text'>"
// // // //   "      <h4 id='notificationTitle'></h4>"
// // // //   "      <p id='notificationMessage'></p>"
// // // //   "    </div>"
// // // //   "  </div>"
// // // //   "  <button class='close-notification' onclick='closeNotification()'>&times;</button>"
// // // //   "</div>"
  
// // // //   "<div class='container'>"
  
// // // //   "<div class='header'>"
// // // //   "<div class='header-content'>"
// // // //   "<div class='title-section'>"
// // // //   "<h1><i class='fas fa-trash-alt'></i> ระบบจัดการถังขยะอัจฉริยะ</h1>"
// // // //   "<p>สถานะการใช้งานเรียลไทม์ • อัพเดทอัตโนมัติ</p>"
// // // //   "</div>"
// // // //   "<div class='stats-section'>"
// // // //   "<div class='stat-item'>"
// // // //   "<div class='stat-value'>" + String(avgPercent) + "%</div>"
// // // //   "<div class='stat-label'>ระดับขยะเฉลี่ย</div>"
// // // //   "</div>"
// // // //   "<div class='stat-item'>"
// // // //   "<div class='stat-value'>" + String(fullBins) + "</div>"
// // // //   "<div class='stat-label'>ถังที่เต็มแล้ว</div>"
// // // //   "</div>"
// // // //   "<div class='stat-item'>"
// // // //   "<div class='stat-value'>4</div>"
// // // //   "<div class='stat-label'>จำนวนถังทั้งหมด</div>"
// // // //   "</div>"
// // // //   "<div class='system-status'>"
// // // //   "<span class='status-icon'>" + statusIcon + "</span>"
// // // //   "<span>" + systemStatus + "</span>"
// // // //   "</div>"
// // // //   "</div>"
// // // //   "</div>"
// // // //   "</div>"
  
// // // //   "<div class='controls-section'>"
// // // //   "<h3 class='controls-title'><i class='fas fa-cogs'></i> การควบคุมระบบ</h3>"
// // // //   "<div class='controls-grid'>"
// // // //   "<button class='control-btn' onclick='toggleSimulator()'>"
// // // //   "<i class='fas fa-play'></i> เปิด/ปิด Simulator"
// // // //   "</button>"
// // // //   "<button class='control-btn warning' onclick='testAlert()'>"
// // // //   "<i class='fas fa-bell'></i> ทดสอบการแจ้งเตือน"
// // // //   "</button>"
// // // //   "<button class='control-btn danger' onclick='testFullAlert()'>"
// // // //   "<i class='fas fa-exclamation-triangle'></i> ทดสอบถังเต็ม"
// // // //   "</button>"
// // // //   "<button class='control-btn success' onclick='clearAllAlerts()'>"
// // // //   "<i class='fas fa-check-circle'></i> เคลียร์การแจ้งเตือนทั้งหมด"
// // // //   "</button>"
// // // //   "<button class='control-btn' onclick='refreshData()'>"
// // // //   "<i class='fas fa-sync-alt'></i> รีเฟรชข้อมูล"
// // // //   "</button>"
// // // //   "<button class='control-btn' onclick='showSystemInfo()'>"
// // // //   "<i class='fas fa-info-circle'></i> ข้อมูลระบบ"
// // // //   "</button>"
// // // //   "</div>"
// // // //   "</div>"
  
// // // //   "<div class='cards-grid'>";

// // // //   for (int i = 1; i <= 4; i++) {
// // // //     html += card(i);
// // // //   }

// // // //   html += 
// // // //     "</div>"
    
// // // //     "<div class='footer'>"
// // // //     "<div class='footer-info'>"
// // // //     "<span><i class='fas fa-wifi'></i> IP: " + WiFi.localIP().toString() + "</span>"
// // // //     "<span><i class='fas fa-clock'></i> อัพเดทล่าสุด: <span id='updateTime'>0</span> วินาทีที่แล้ว</span>"
// // // //     "<span><i class='fas fa-server'></i> ระบบพร้อมใช้งาน</span>"
// // // //     "</div>"
// // // //     "<p>ระบบจัดการถังขยะอัจฉริยะ • © 2024 Smart Trash Management System</p>"
// // // //     "</div>"
    
// // // //     "</div>"
    
// // // //     "<script>"
// // // //     "let lastUpdateTime = 0;"
// // // //     "let notificationTimeout = null;"
// // // //     "let alertHistory = [];"
// // // //     ""
// // // //     "function showNotification(title, message) {"
// // // //     "  const notification = document.getElementById('notification');"
// // // //     "  const titleEl = document.getElementById('notificationTitle');"
// // // //     "  const messageEl = document.getElementById('notificationMessage');"
// // // //     "  "
// // // //     "  titleEl.textContent = title;"
// // // //     "  messageEl.textContent = message;"
// // // //     "  notification.style.display = 'block';"
// // // //     "  "
// // // //     "  // อัพเดทเสียงเตือน"
// // // //     "  playNotificationSound();"
// // // //     "  "
// // // //     "  // ปิดอัตโนมัติหลังจาก 10 วินาที"
// // // //     "  if (notificationTimeout) clearTimeout(notificationTimeout);"
// // // //     "  notificationTimeout = setTimeout(() => {"
// // // //     "    notification.style.display = 'none';"
// // // //     "  }, 10000);"
// // // //     "}"
// // // //     ""
// // // //     "function closeNotification() {"
// // // //     "  document.getElementById('notification').style.display = 'none';"
// // // //     "  if (notificationTimeout) clearTimeout(notificationTimeout);"
// // // //     "}"
// // // //     ""
// // // //     "function playNotificationSound() {"
// // // //     "  try {"
// // // //     "    const audio = new Audio('https://assets.mixkit.co/sfx/preview/mixkit-alarm-digital-clock-beep-989.mp3');"
// // // //     "    audio.volume = 0.5;"
// // // //     "    audio.play();"
// // // //     "  } catch(e) {"
// // // //     "    console.log('Could not play sound');"
// // // //     "  }"
// // // //     "}"
// // // //     ""
// // // //     "function updateData() {"
// // // //     "  fetch('/api')"
// // // //     "    .then(response => response.json())"
// // // //     "    .then(data => {"
// // // //     "      let hasNewAlert = false;"
// // // //     "      let newAlertNode = null;"
// // // //     "      let fullBins = 0;"
// // // //     "      "
// // // //     "      data.forEach(node => {"
// // // //     "        const card = document.getElementById('node-card-' + node.id);"
// // // //     "        if (card) {"
// // // //     "          // อัพเดทเปอร์เซ็นต์"
// // // //     "          const percent = node.percent > 100 ? 100 : node.percent;"
// // // //     "          card.querySelector('.progress-fill').style.width = percent + '%';"
// // // //     "          card.querySelector('.percent-display').textContent = node.percent + '%';"
// // // //     "          "
// // // //     "          // อัพเดทสถานะ"
// // // //     "          if (node.percent >= 85) {"
// // // //     "            fullBins++;"
// // // //     "            card.classList.add('alert-card');"
// // // //     "            card.querySelector('.progress-fill').className = 'progress-fill alert';"
// // // //     "            card.querySelector('.status-icon').textContent = '🔴';"
// // // //     "            card.querySelector('.status-text').textContent = 'เต็มแล้ว!';"
// // // //     "            "
// // // //     "            // ตรวจสอบว่าเป็น alert ใหม่หรือไม่"
// // // //     "            if (node.alertTriggered && !alertHistory.includes(node.id + '-' + node.percent)) {"
// // // //     "              hasNewAlert = true;"
// // // //     "              newAlertNode = node;"
// // // //     "              alertHistory.push(node.id + '-' + node.percent);"
// // // //     "            }"
// // // //     "          } else if (node.percent >= 70) {"
// // // //     "            card.classList.remove('alert-card');"
// // // //     "            card.querySelector('.progress-fill').className = 'progress-fill warning';"
// // // //     "            card.querySelector('.status-icon').textContent = '🟡';"
// // // //     "            card.querySelector('.status-text').textContent = 'เกือบเต็ม';"
// // // //     "          } else if (node.percent >= 50) {"
// // // //     "            card.classList.remove('alert-card');"
// // // //     "            card.querySelector('.progress-fill').className = 'progress-fill normal';"
// // // //     "            card.querySelector('.status-icon').textContent = '🟢';"
// // // //     "            card.querySelector('.status-text').textContent = 'ปานกลาง';"
// // // //     "          } else {"
// // // //     "            card.classList.remove('alert-card');"
// // // //     "            card.querySelector('.progress-fill').className = 'progress-fill good';"
// // // //     "            card.querySelector('.status-icon').textContent = '🟢';"
// // // //     "            card.querySelector('.status-text').textContent = 'ว่าง';"
// // // //     "          }"
// // // //     "          "
// // // //     "          // อัพเดทสถานะออนไลน์"
// // // //     "          const statusEl = card.querySelector('.connection-status');"
// // // //     "          statusEl.textContent = node.online ? 'ออนไลน์' : 'ออฟไลน์';"
// // // //     "          statusEl.className = 'connection-status ' + (node.online ? 'online' : 'offline');"
// // // //     "          "
// // // //     "          // อัพเดทเวลา"
// // // //     "          const secondsAgo = Math.floor((Date.now() - node.lastUpdate) / 1000);"
// // // //     "          const timeEl = card.querySelector('.detail-row:nth-child(2) span');"
// // // //     "          if (secondsAgo < 60) {"
// // // //     "            timeEl.textContent = 'อัพเดท ' + secondsAgo + ' วินาทีที่แล้ว';"
// // // //     "          } else if (secondsAgo < 3600) {"
// // // //     "            timeEl.textContent = 'อัพเดท ' + Math.floor(secondsAgo / 60) + ' นาทีที่แล้ว';"
// // // //     "          } else {"
// // // //     "            timeEl.textContent = 'อัพเดท ' + Math.floor(secondsAgo / 3600) + ' ชั่วโมงที่แล้ว';"
// // // //     "          }"
// // // //     "        }"
// // // //     "      });"
// // // //     "      "
// // // //     "      // อัพเดทสถิติ"
// // // //     "      document.querySelector('.stat-item:nth-child(1) .stat-value').textContent = "
// // // //     "        Math.floor(data.reduce((sum, node) => sum + node.percent, 0) / data.length) + '%';"
// // // //     "      document.querySelector('.stat-item:nth-child(2) .stat-value').textContent = fullBins;"
// // // //     "      "
// // // //     "      // อัพเดทสถานะระบบ"
// // // //     "      const statusEl = document.querySelector('.system-status');"
// // // //     "      if (fullBins > 0) {"
// // // //     "        statusEl.style.background = '#ff3838';"
// // // //     "        statusEl.innerHTML = '<span class=\"status-icon\">🔴</span><span>มี ' + fullBins + ' ถังเต็ม</span>';"
// // // //     "      } else if (data.some(n => n.percent >= 70)) {"
// // // //     "        statusEl.style.background = '#f39c12';"
// // // //     "        statusEl.innerHTML = '<span class=\"status-icon\">🟡</span><span>มีถังเกือบเต็ม</span>';"
// // // //     "      } else {"
// // // //     "        statusEl.style.background = '#27ae60';"
// // // //     "        statusEl.innerHTML = '<span class=\"status-icon\">🟢</span><span>ระบบปกติ</span>';"
// // // //     "      }"
// // // //     "      "
// // // //     "      // แสดงการแจ้งเตือนถ้ามี alert ใหม่"
// // // //     "      if (hasNewAlert && newAlertNode) {"
// // // //     "        setTimeout(() => {"
// // // //     "          showNotification("
// // // //     "            '🚨 ถังขยะเต็มแล้ว!',"
// // // //     "            'ถังขยะที่ ' + newAlertNode.location + ' เต็มแล้ว ' + newAlertNode.percent + '% โปรดรีบดำเนินการเก็บขยะ'"
// // // //     "          );"
// // // //     "        }, 500);"
// // // //     "      }"
// // // //     "      "
// // // //     "      // อัพเดทเวลาล่าสุด"
// // // //     "      lastUpdateTime = Date.now();"
// // // //     "      document.getElementById('updateTime').textContent = '0';"
// // // //     "    })"
// // // //     "    .catch(error => console.error('Error:', error));"
// // // //     "}"
// // // //     ""
// // // //     "function toggleSimulator() {"
// // // //     "  fetch('/simulate')"
// // // //     "    .then(response => response.text())"
// // // //     "    .then(text => {"
// // // //     "      alert('สถานะ Simulator: ' + text);"
// // // //     "      updateData();"
// // // //     "    });"
// // // //     "}"
// // // //     ""
// // // //     "function testAlert() {"
// // // //     "  const randomNode = Math.floor(Math.random() * 4) + 1;"
// // // //     "  const testPercent = 92;"
// // // //     "  "
// // // //     "  fetch('/update?id=' + randomNode + '&percent=' + testPercent)"
// // // //     "    .then(() => {"
// // // //     "      showNotification('🔔 ทดสอบการแจ้งเตือน', 'กำลังทดสอบการแจ้งเตือนสำหรับ Node ' + randomNode);"
// // // //     "      setTimeout(updateData, 1000);"
// // // //     "    });"
// // // //     "}"
// // // //     ""
// // // //     "function testFullAlert() {"
// // // //     "  showNotification("
// // // //     "    '🚨 ทดสอบ: ถังขยะเต็มแล้ว!',"
// // // //     "    'ถังขยะที่ โรงยิม 1 เต็มแล้ว 95% โปรดรีบดำเนินการเก็บขยะ'"
// // // //     "  );"
// // // //     "}"
// // // //     ""
// // // //     "function clearAllAlerts() {"
// // // //     "  if (confirm('คุณต้องการเคลียร์การแจ้งเตือนทั้งหมดใช่หรือไม่?')) {"
// // // //     "    fetch('/clearalerts')"
// // // //     "      .then(() => {"
// // // //     "        showNotification('✅ เคลียร์การแจ้งเตือน', 'เคลียร์การแจ้งเตือนทั้งหมดแล้ว');"
// // // //     "        alertHistory = [];"
// // // //     "        updateData();"
// // // //     "      });"
// // // //     "  }"
// // // //     "}"
// // // //     ""
// // // //     "function resetNode(nodeId) {"
// // // //     "  if (confirm('คุณต้องการรีเซ็ตถังขยะหมายเลข ' + nodeId + ' ใช่หรือไม่?')) {"
// // // //     "    fetch('/resetnode?id=' + nodeId)"
// // // //     "      .then(() => {"
// // // //     "        showNotification('🔄 รีเซ็ตถังขยะ', 'รีเซ็ตถังขยะหมายเลข ' + nodeId + ' แล้ว');"
// // // //     "        updateData();"
// // // //     "      });"
// // // //     "  }"
// // // //     "}"
// // // //     ""
// // // //     "function clearNodeAlert(nodeId) {"
// // // //     "  if (confirm('ยืนยันว่าจัดการถังขยะหมายเลข ' + nodeId + ' แล้วใช่หรือไม่?')) {"
// // // //     "    fetch('/update?id=' + nodeId + '&percent=30')"
// // // //     "      .then(() => {"
// // // //     "        showNotification('✅ จัดการถังขยะแล้ว', 'บันทึกการจัดการถังขยะหมายเลข ' + nodeId + ' แล้ว');"
// // // //     "        updateData();"
// // // //     "      });"
// // // //     "  }"
// // // //     "}"
// // // //     ""
// // // //     "function showNodeDetails(nodeId) {"
// // // //     "  alert('รายละเอียดถังขยะหมายเลข ' + nodeId + '\\n' +"
// // // //     "        'สถานที่: ' + document.querySelector('#node-card-' + nodeId + ' h3').textContent + '\\n' +"
// // // //     "        'ระดับขยะ: ' + document.querySelector('#node-card-' + nodeId + ' .percent-display').textContent + '\\n' +"
// // // //     "        'สถานะ: ' + document.querySelector('#node-card-' + nodeId + ' .status-text').textContent);"
// // // //     "}"
// // // //     ""
// // // //     "function refreshData() {"
// // // //     "  updateData();"
// // // //     "  showNotification('🔄 รีเฟรชข้อมูล', 'กำลังอัพเดทข้อมูลล่าสุด...');"
// // // //     "}"
// // // //     ""
// // // //     "function showSystemInfo() {"
// // // //     "  alert("
// // // //     "    'ข้อมูลระบบ\\n\\n' +"
// // // //     "    'ESP32 IP: " + WiFi.localIP().toString() + "\\n' +"
// // // //     "    'จำนวนถัง: 4 ถัง\\n' +"
// // // //     "    'ระบบแจ้งเตือน: 85%+\\n' +"
// // // //     "    'อัพเดทอัตโนมัติ: ทุก 2 วินาที'"
// // // //     "  );"
// // // //     "}"
// // // //     ""
// // // //     "// อัพเดทข้อมูลทุก 2 วินาที"
// // // //     "setInterval(updateData, 2000);"
// // // //     ""
// // // //     "// อัพเดทเวลาที่แล้วทุก 1 วินาที"
// // // //     "setInterval(() => {"
// // // //     "  if (lastUpdateTime > 0) {"
// // // //     "    const seconds = Math.floor((Date.now() - lastUpdateTime) / 1000);"
// // // //     "    document.getElementById('updateTime').textContent = seconds;"
// // // //     "  }"
// // // //     "}, 1000);"
// // // //     ""
// // // //     "// โหลดข้อมูลครั้งแรก"
// // // //     "window.onload = function() {"
// // // //     "  updateData();"
// // // //     "  showNotification('🚀 ระบบพร้อมใช้งาน', 'ระบบจัดการถังขยะอัจฉริยะเริ่มทำงานแล้ว');"
// // // //     "}"
// // // //     ""
// // // //     "// ปิด notification เมื่อคลิกที่พื้นหลัง"
// // // //     "document.addEventListener('click', function(event) {"
// // // //     "  const notification = document.getElementById('notification');"
// // // //     "  if (event.target === notification) {"
// // // //     "    closeNotification();"
// // // //     "  }"
// // // //     "});"
// // // //     "</script>"
// // // //     "</body></html>";
    
// // // //   server.send(200, "text/html", html);
// // // // }

// // // // /* ===== SIMULATOR ===== */
// // // // void simulateSensorData() {
// // // //   static unsigned long lastSimulation = 0;
  
// // // //   if (!simulatorEnabled || (millis() - lastSimulation < 5000)) {
// // // //     return;
// // // //   }
  
// // // //   for (int i = 2; i <= 4; i++) {
// // // //     if (millis() - node[i].lastUpdate > 30000) {
// // // //       int randomPercent = random(10, 90);
// // // //       node[i].percent = randomPercent;
// // // //       node[i].lastUpdate = millis() - random(1000, 10000);
      
// // // //       if (randomPercent >= 85 && !node[i].alertTriggered) {
// // // //         node[i].alertTriggered = true;
// // // //         node[i].alertActive = true;
// // // //         node[i].lastAlertTime = millis();
// // // //       }
      
// // // //       Serial.print("🎲 Simulated Node ");
// // // //       Serial.print(i);
// // // //       Serial.print(": ");
// // // //       Serial.print(randomPercent);
// // // //       Serial.println("%");
// // // //     }
// // // //   }
  
// // // //   lastSimulation = millis();
// // // // }

// // // // /* ===== SETUP ===== */
// // // // void setup() {
// // // //   Serial.begin(115200);
// // // //   delay(1000);
  
// // // //   Serial.println("\n" + String("=").repeat(40));
// // // //   Serial.println("     ระบบจัดการถังขยะอัจฉริยะ");
// // // //   Serial.println("" + String("=").repeat(40));
// // // //   Serial.println("📍 สถานที่: โรงยิม 1");
// // // //   Serial.println("📡 โหมด: Node 1 - Web Server");
// // // //   Serial.println("" + String("=").repeat(40) + "\n");
  
// // // //   pinMode(TRIG_PIN, OUTPUT);
// // // //   pinMode(ECHO_PIN, INPUT);
// // // //   digitalWrite(TRIG_PIN, LOW);
  
// // // //   // เชื่อมต่อ WiFi
// // // //   WiFi.mode(WIFI_STA);
// // // //   WiFi.begin(ssid, password);
  
// // // //   Serial.print("กำลังเชื่อมต่อ WiFi");
// // // //   int attempts = 0;
// // // //   while (WiFi.status() != WL_CONNECTED && attempts < 30) {
// // // //     delay(500);
// // // //     Serial.print(".");
// // // //     attempts++;
// // // //   }
  
// // // //   if (WiFi.status() == WL_CONNECTED) {
// // // //     Serial.println("\n✅ เชื่อมต่อ WiFi สำเร็จ!");
// // // //     Serial.print("📱 ที่อยู่ IP: ");
// // // //     Serial.println(WiFi.localIP());
// // // //   } else {
// // // //     Serial.println("\n❌ การเชื่อมต่อ WiFi ล้มเหลว");
// // // //   }
  
// // // //   // ตั้งค่าข้อมูลเริ่มต้น
// // // //   randomSeed(analogRead(0));
  
// // // //   for (int i = 1; i <= 4; i++) {
// // // //     node[i].sender = i;
// // // //     node[i].percent = 0;
// // // //     node[i].lastUpdate = millis() - 60000;
// // // //     node[i].alertActive = false;
// // // //     node[i].alertTriggered = false;
// // // //     node[i].lastAlertTime = 0;
// // // //   }
  
// // // //   // ข้อมูลตำแหน่ง
// // // //   node[1].latitude = 16.199183;
// // // //   node[1].longitude = 103.273303;
// // // //   strcpy(node[1].location, "โรงยิม 1");
  
// // // //   node[2].latitude = 16.198365;
// // // //   node[2].longitude = 103.273233;
// // // //   strcpy(node[2].location, "สนาม 3");
  
// // // //   node[3].latitude = 16.199800;
// // // //   node[3].longitude = 103.274200;
// // // //   strcpy(node[3].location, "โรงอาหาร");
  
// // // //   node[4].latitude = 16.200100;
// // // //   node[4].longitude = 103.274600;
// // // //   strcpy(node[4].location, "สนามกีฬา");
  
// // // //   // ตั้งค่าเว็บเซิร์ฟเวอร์
// // // //   server.on("/", handleRoot);
// // // //   server.on("/api", handleAPI);
// // // //   server.on("/update", handleUpdate);
// // // //   server.on("/simulate", handleSimulate);
// // // //   server.on("/clearalerts", handleClearAlerts);
// // // //   server.on("/resetnode", handleResetNode);
// // // //   server.begin();
  
// // // //   Serial.println("\n✅ เว็บเซิร์ฟเวอร์เริ่มทำงานแล้ว");
// // // //   Serial.println("🌐 เปิดเบราว์เซอร์ที่: http://" + WiFi.localIP().toString());
// // // //   Serial.println("\n🚨 ระบบแจ้งเตือน: พร้อมใช้งาน");
// // // //   Serial.println("📊 แจ้งเตือนเมื่อขยะเกิน 85%");
// // // //   Serial.println("🔔 มี pop-up แจ้งเตือนแบบเรียลไทม์");
// // // // }

// // // // /* ===== LOOP ===== */
// // // // void loop() {
// // // //   server.handleClient();
  
// // // //   static unsigned long lastSensorUpdate = 0;
// // // //   static unsigned long lastStatus = 0;
  
// // // //   // อ่านเซนเซอร์ Node 1 ทุก 2 วินาที
// // // //   if (millis() - lastSensorUpdate >= 2000) {
// // // //     long distance = readDistance();
// // // //     int percent = map(distance, BIN_HEIGHT, 5, 0, 100);
// // // //     percent = constrain(percent, 0, 100);
    
// // // //     // ตั้งค่า alert ถ้าเกิน 85%
// // // //     if (percent >= 85 && !node[1].alertTriggered) {
// // // //       node[1].alertTriggered = true;
// // // //       node[1].alertActive = true;
// // // //       node[1].lastAlertTime = millis();
// // // //     } else if (percent < 70 && node[1].alertActive) {
// // // //       node[1].alertActive = false;
// // // //       node[1].alertTriggered = false;
// // // //     }
    
// // // //     node[1].percent = percent;
// // // //     node[1].lastUpdate = millis();
    
// // // //     if (millis() - lastSensorUpdate >= 10000) { // แสดงทุก 10 วินาที
// // // //       Serial.print("📊 Node 1: ");
// // // //       Serial.print(distance);
// // // //       Serial.print("cm = ");
// // // //       Serial.print(percent);
// // // //       Serial.println("%");
// // // //     }
    
// // // //     lastSensorUpdate = millis();
// // // //   }
  
// // // //   // Simulate data ถ้าต้องการ
// // // //   simulateSensorData();
  
// // // //   // ตรวจสอบและส่งการแจ้งเตือน
// // // //   checkAndSendAlerts();
  
// // // //   // แสดงสถานะทุก 15 วินาที
// // // //   if (millis() - lastStatus >= 15000) {
// // // //     int alertCount = 0;
// // // //     Serial.println("\n📡 สถานะระบบ:");
// // // //     Serial.println("IP: " + WiFi.localIP().toString());
    
// // // //     for (int i = 1; i <= 4; i++) {
// // // //       if (node[i].percent >= 85) alertCount++;
// // // //       Serial.printf("ถัง %d (%s): %d%% %s\n", 
// // // //         i, node[i].location, node[i].percent,
// // // //         node[i].percent >= 85 ? "🚨" : "");
// // // //     }
    
// // // //     if (alertCount > 0) {
// // // //       Serial.printf("⚠️  แจ้งเตือน: มี %d ถังที่เต็มแล้ว!\n", alertCount);
// // // //     }
    
// // // //     lastStatus = millis();
// // // //   }
  
// // // //   delay(10);
// // // // }
// // // #include <WiFi.h>
// // // #include <WebServer.h>
// // // #include <esp_now.h>
// // // #include <esp_wifi.h>

// // // /* ===== SENSOR ===== */
// // // #define TRIG_PIN 5
// // // #define ECHO_PIN 18
// // // #define BIN_HEIGHT 95

// // // /* ===== WIFI ===== */
// // // const char* ssid = "iPhone13";
// // // const char* password = "09090909";

// // // /* ===== WEB ===== */
// // // WebServer server(80);

// // // /* ===== STRUCT ===== */
// // // typedef struct {
// // //   uint8_t sender;
// // //   uint8_t percent;
// // //   float latitude;
// // //   float longitude;
// // //   char location[32];
// // //   unsigned long lastUpdate;
// // //   bool alertActive;
// // //   unsigned long lastAlertTime;
// // //   bool alertTriggered;
// // // } TrashData;

// // // /* ===== GLOBAL VARIABLES ===== */
// // // TrashData node[5];
// // // bool simulatorEnabled = false;
// // // bool globalAlertActive = false;
// // // unsigned long lastNotificationTime = 0;

// // // /* ===== SENSOR FUNCTION ===== */
// // // long readDistance() {
// // //   digitalWrite(TRIG_PIN, LOW);
// // //   delayMicroseconds(2);
// // //   digitalWrite(TRIG_PIN, HIGH);
// // //   delayMicroseconds(10);
// // //   digitalWrite(TRIG_PIN, LOW);

// // //   long d = pulseIn(ECHO_PIN, HIGH, 30000);
// // //   if (d == 0) return BIN_HEIGHT;
// // //   return d * 0.034 / 2;
// // // }

// // // /* ===== HTTP API ENDPOINTS ===== */
// // // void handleUpdate() {
// // //   if (server.hasArg("id") && server.hasArg("percent")) {
// // //     int id = server.arg("id").toInt();
// // //     int percent = server.arg("percent").toInt();
    
// // //     if (id >= 1 && id <= 4) {
// // //       node[id].percent = constrain(percent, 0, 100);
// // //       node[id].sender = id;
// // //       node[id].lastUpdate = millis();
      
// // //       if (server.hasArg("lat") && server.hasArg("lng")) {
// // //         node[id].latitude = server.arg("lat").toFloat();
// // //         node[id].longitude = server.arg("lng").toFloat();
// // //       }
      
// // //       if (server.hasArg("location")) {
// // //         String loc = server.arg("location");
// // //         loc.toCharArray(node[id].location, 32);
// // //       }
      
// // //       // ตั้งค่า alert ถ้าเกิน 85%
// // //       if (percent >= 85 && !node[id].alertTriggered) {
// // //         node[id].alertTriggered = true;
// // //         node[id].alertActive = true;
// // //         node[id].lastAlertTime = millis();
// // //       } else if (percent < 70 && node[id].alertActive) {
// // //         node[id].alertActive = false;
// // //         node[id].alertTriggered = false;
// // //       }
      
// // //       Serial.print("✅ Updated Node ");
// // //       Serial.print(id);
// // //       Serial.print(" to ");
// // //       Serial.print(percent);
// // //       Serial.println("%");
      
// // //       server.send(200, "application/json", "{\"status\":\"ok\",\"node\":" + String(id) + ",\"percent\":" + String(percent) + "}");
// // //       return;
// // //     }
// // //   }
// // //   server.send(400, "application/json", "{\"status\":\"error\",\"message\":\"Bad request\"}");
// // // }

// // // void handleAPI() {
// // //   String json = "[";
// // //   for (int i = 1; i <= 4; i++) {
// // //     if (i > 1) json += ",";
// // //     json += "{";
// // //     json += "\"id\":" + String(i) + ",";
// // //     json += "\"percent\":" + String(node[i].percent) + ",";
// // //     json += "\"latitude\":" + String(node[i].latitude, 6) + ",";
// // //     json += "\"longitude\":" + String(node[i].longitude, 6) + ",";
// // //     json += "\"location\":\"" + String(node[i].location) + "\",";
// // //     json += "\"online\":" + String((millis() - node[i].lastUpdate) < 10000 ? "true" : "false") + ",";
// // //     json += "\"alertActive\":" + String(node[i].alertActive ? "true" : "false") + ",";
// // //     json += "\"alertTriggered\":" + String(node[i].alertTriggered ? "true" : "false") + ",";
// // //     json += "\"lastUpdate\":" + String(node[i].lastUpdate);
// // //     json += "}";
// // //   }
// // //   json += "]";
  
// // //   server.send(200, "application/json", json);
// // // }

// // // void handleSimulate() {
// // //   simulatorEnabled = !simulatorEnabled;
// // //   String message = simulatorEnabled ? "Simulator ENABLED" : "Simulator DISABLED";
// // //   server.send(200, "text/plain", message);
// // //   Serial.println("🔧 " + message);
// // // }

// // // void handleClearAlerts() {
// // //   for (int i = 1; i <= 4; i++) {
// // //     node[i].alertActive = false;
// // //     node[i].alertTriggered = false;
// // //   }
// // //   globalAlertActive = false;
// // //   server.send(200, "text/plain", "Alerts cleared");
// // //   Serial.println("🔔 All alerts cleared");
// // // }

// // // void handleResetNode() {
// // //   if (server.hasArg("id")) {
// // //     int id = server.arg("id").toInt();
// // //     if (id >= 1 && id <= 4) {
// // //       node[id].percent = 0;
// // //       node[id].alertActive = false;
// // //       node[id].alertTriggered = false;
// // //       node[id].lastUpdate = millis();
      
// // //       server.send(200, "application/json", "{\"status\":\"ok\",\"message\":\"Node " + String(id) + " reset\"}");
// // //       Serial.println("🔄 Node " + String(id) + " reset");
// // //       return;
// // //     }
// // //   }
// // //   server.send(400, "application/json", "{\"status\":\"error\",\"message\":\"Bad request\"}");
// // // }

// // // /* ===== CHECK AND SEND ALERTS ===== */
// // // void checkAndSendAlerts() {
// // //   static unsigned long lastAlertCheck = 0;
  
// // //   if (millis() - lastAlertCheck < 5000) {
// // //     return;
// // //   }
  
// // //   globalAlertActive = false;
  
// // //   for (int i = 1; i <= 4; i++) {
// // //     if (node[i].percent >= 85 && !node[i].alertTriggered) {
// // //       node[i].alertActive = true;
// // //       node[i].alertTriggered = true;
// // //       node[i].lastAlertTime = millis();
// // //       globalAlertActive = true;
      
// // //       Serial.print("🚨 ALERT: Node ");
// // //       Serial.print(i);
// // //       Serial.print(" (");
// // //       Serial.print(node[i].location);
// // //       Serial.print(") is ");
// // //       Serial.print(node[i].percent);
// // //       Serial.println("% FULL!");
      
// // //       Serial.println("==================================");
// // //       Serial.println("         🚨 TRASH ALERT 🚨");
// // //       Serial.println("==================================");
// // //       Serial.print("Location: ");
// // //       Serial.println(node[i].location);
// // //       Serial.print("Node: ");
// // //       Serial.println(i);
// // //       Serial.print("Level: ");
// // //       Serial.print(node[i].percent);
// // //       Serial.println("%");
// // //       Serial.print("Coordinates: ");
// // //       Serial.print(node[i].latitude, 6);
// // //       Serial.print(", ");
// // //       Serial.println(node[i].longitude, 6);
// // //       Serial.println("==================================");
      
// // //       // อัพเดทเวลาการแจ้งเตือนล่าสุด
// // //       lastNotificationTime = millis();
// // //     } else if (node[i].percent < 70 && node[i].alertActive) {
// // //       node[i].alertActive = false;
// // //       node[i].alertTriggered = false;
// // //       Serial.print("✅ Alert cleared for Node ");
// // //       Serial.println(i);
// // //     }
// // //   }
  
// // //   lastAlertCheck = millis();
// // // }

// // // /* ===== HELPER FUNCTIONS ===== */
// // // String repeatString(const char* str, int n) {
// // //   String result = "";
// // //   for (int i = 0; i < n; i++) {
// // //     result += str;
// // //   }
// // //   return result;
// // // }

// // // /* ===== WEB CARD ===== */
// // // String card(int id) {
// // //   bool online = (millis() - node[id].lastUpdate) < 10000;
// // //   unsigned long secondsAgo = (millis() - node[id].lastUpdate) / 1000;
  
// // //   String mapLink = "https://www.google.com/maps?q=" +
// // //                    String(node[id].latitude, 6) + "," +
// // //                    String(node[id].longitude, 6);

// // //   int displayPercent = node[id].percent;

// // //   String colorClass = "normal";
// // //   String alertBadge = "";
// // //   String statusIcon = "🟢";
// // //   String statusText = "ปกติ";
  
// // //   if (node[id].percent >= 85) {
// // //     colorClass = "alert";
// // //     alertBadge = "<div class='alert-badge'><i class='fas fa-exclamation-triangle'></i> เต็มแล้ว!</div>";
// // //     statusIcon = "🔴";
// // //     statusText = "เต็มแล้ว!";
// // //   } else if (displayPercent >= 70) {
// // //     colorClass = "warning";
// // //     statusIcon = "🟡";
// // //     statusText = "เกือบเต็ม";
// // //   } else if (displayPercent >= 50) {
// // //     colorClass = "normal";
// // //     statusIcon = "🟢";
// // //     statusText = "ปานกลาง";
// // //   } else {
// // //     colorClass = "good";
// // //     statusIcon = "🟢";
// // //     statusText = "ว่าง";
// // //   }

// // //   String lastUpdate = "";
// // //   if (secondsAgo < 60) {
// // //     lastUpdate = "อัพเดท " + String(secondsAgo) + " วินาทีที่แล้ว";
// // //   } else if (secondsAgo < 3600) {
// // //     lastUpdate = "อัพเดท " + String(secondsAgo / 60) + " นาทีที่แล้ว";
// // //   } else {
// // //     lastUpdate = "อัพเดท " + String(secondsAgo / 3600) + " ชั่วโมงที่แล้ว";
// // //   }

// // //   String connectionInfo = "";
// // //   if (id == 1) connectionInfo = "<small class='connection-label'><i class='fas fa-microchip'></i> เซ็นเซอร์ในตัว</small>";
// // //   else if (id == 2) connectionInfo = "<small class='connection-label'><i class='fas fa-wifi'></i> WiFi HTTP</small>";

// // //   String actionButtons = "";
// // //   if (node[id].percent >= 85) {
// // //     actionButtons = 
// // //       "<div class='action-buttons'>"
// // //       "<button class='action-btn reset-btn' onclick='resetNode(" + String(id) + ")'><i class='fas fa-redo'></i> รีเซ็ต</button>"
// // //       "<button class='action-btn clear-btn' onclick='clearNodeAlert(" + String(id) + ")'><i class='fas fa-check'></i> จัดการแล้ว</button>"
// // //       "</div>";
// // //   }

// // //   return
// // //     "<div class='card " + String(node[id].alertActive ? "alert-card" : "") + "' id='node-card-" + String(id) + "'>" +
// // //     alertBadge +
// // //     "<div class='card-header'>"
// // //     "<h3><i class='fas fa-trash-alt'></i> " + String(node[id].location) + "</h3>"
// // //     + connectionInfo +
// // //     "</div>"
// // //     "<div class='node-info'>"
// // //     "<div class='node-id'><i class='fas fa-microchip'></i> Node " + String(id) + "</div>"
// // //     "<div class='status-display'>"
// // //     "<span class='status-icon'>" + statusIcon + "</span>"
// // //     "<span class='status-text'>" + statusText + "</span>"
// // //     "</div>"
// // //     "</div>"
    
// // //     "<div class='progress-container'>"
// // //     "<div class='progress-labels'>"
// // //     "<span>ระดับขยะ:</span>"
// // //     "<span class='percent-display'>" + String(node[id].percent) + "%</span>"
// // //     "</div>"
// // //     "<div class='progress-bar'>"
// // //     "<div class='progress-fill " + colorClass + "' style='width:" + String(displayPercent > 100 ? 100 : displayPercent) + "%'></div>"
// // //     "</div>"
// // //     "<div class='progress-markers'>"
// // //     "<span>0%</span><span>50%</span><span>100%</span>"
// // //     "</div>"
// // //     "</div>"
    
// // //     "<div class='card-details'>"
// // //     "<div class='detail-row'>"
// // //     "<i class='fas fa-map-marker-alt'></i>"
// // //     "<span>พิกัด: " + String(node[id].latitude, 6) + ", " + String(node[id].longitude, 6) + "</span>"
// // //     "</div>"
// // //     "<div class='detail-row'>"
// // //     "<i class='fas fa-clock'></i>"
// // //     "<span>" + lastUpdate + "</span>"
// // //     "</div>"
// // //     "<div class='detail-row'>"
// // //     "<i class='fas fa-satellite-dish'></i>"
// // //     "<span class='connection-status " + String(online?"online":"offline") + "'>" + (online?"ออนไลน์":"ออฟไลน์") + "</span>"
// // //     "</div>"
// // //     "</div>"
    
// // //     + actionButtons +
    
// // //     "<div class='card-footer'>"
// // //     "<a href='" + mapLink + "' target='_blank' class='map-link'><i class='fas fa-directions'></i> นำทาง</a>"
// // //     "<button class='info-btn' onclick='showNodeDetails(" + String(id) + ")'><i class='fas fa-info-circle'></i> รายละเอียด</button>"
// // //     "</div>"
// // //     "</div>";
// // // }

// // // /* ===== WEB ROOT ===== */
// // // void handleRoot() {
// // //   // นับจำนวนถังที่เต็ม
// // //   int fullBins = 0;
// // //   int warningBins = 0;
// // //   int totalPercent = 0;
  
// // //   for (int i = 1; i <= 4; i++) {
// // //     totalPercent += node[i].percent;
// // //     if (node[i].percent >= 85) fullBins++;
// // //     else if (node[i].percent >= 70) warningBins++;
// // //   }
  
// // //   int avgPercent = totalPercent / 4;
  
// // //   String systemStatus = "ปกติ";
// // //   String statusColor = "#27ae60";
// // //   String statusIcon = "🟢";
  
// // //   if (fullBins > 0) {
// // //     systemStatus = "มี " + String(fullBins) + " ถังเต็ม";
// // //     statusColor = "#ff3838";
// // //     statusIcon = "🔴";
// // //   } else if (warningBins > 0) {
// // //     systemStatus = "มี " + String(warningBins) + " ถังเกือบเต็ม";
// // //     statusColor = "#f39c12";
// // //     statusIcon = "🟡";
// // //   }

// // //   String html =
// // //   "<!DOCTYPE html><html><head>"
// // //   "<meta charset='UTF-8'>"
// // //   "<meta name='viewport' content='width=device-width, initial-scale=1.0'>"
// // //   "<title>ระบบจัดการถังขยะอัจฉริยะ</title>"
// // //   "<link rel='stylesheet' href='https://cdnjs.cloudflare.com/ajax/libs/font-awesome/6.0.0/css/all.min.css'>"
// // //   "<style>"
// // //   "* { margin: 0; padding: 0; box-sizing: border-box; }"
  
// // //   "body {"
// // //   "  font-family: 'Segoe UI', 'Prompt', sans-serif;"
// // //   "  background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);"
// // //   "  min-height: 100vh;"
// // //   "  padding: 20px;"
// // //   "  color: #333;"
// // //   "}"
  
// // //   ".container {"
// // //   "  max-width: 1400px;"
// // //   "  margin: 0 auto;"
// // //   "}"
  
// // //   "/* Header Styles */"
// // //   ".header {"
// // //   "  background: rgba(255, 255, 255, 0.95);"
// // //   "  border-radius: 20px;"
// // //   "  padding: 25px;"
// // //   "  margin-bottom: 30px;"
// // //   "  box-shadow: 0 10px 30px rgba(0, 0, 0, 0.1);"
// // //   "  backdrop-filter: blur(10px);"
// // //   "}"
  
// // //   ".header-content {"
// // //   "  display: flex;"
// // //   "  justify-content: space-between;"
// // //   "  align-items: center;"
// // //   "  flex-wrap: wrap;"
// // //   "  gap: 20px;"
// // //   "}"
  
// // //   ".title-section h1 {"
// // //   "  color: #2c3e50;"
// // //   "  margin-bottom: 10px;"
// // //   "  font-size: 28px;"
// // //   "}"
  
// // //   ".title-section p {"
// // //   "  color: #7f8c8d;"
// // //   "  font-size: 14px;"
// // //   "}"
  
// // //   ".stats-section {"
// // //   "  display: flex;"
// // //   "  gap: 20px;"
// // //   "  flex-wrap: wrap;"
// // //   "}"
  
// // //   ".stat-item {"
// // //   "  background: #f8f9fa;"
// // //   "  padding: 15px 20px;"
// // //   "  border-radius: 12px;"
// // //   "  text-align: center;"
// // //   "  min-width: 120px;"
// // //   "}"
  
// // //   ".stat-value {"
// // //   "  font-size: 28px;"
// // //   "  font-weight: bold;"
// // //   "  color: #2c3e50;"
// // //   "}"
  
// // //   ".stat-label {"
// // //   "  font-size: 12px;"
// // //   "  color: #7f8c8d;"
// // //   "  margin-top: 5px;"
// // //   "}"
  
// // //   ".system-status {"
// // //   "  background: " + String(statusColor) + ";"
// // //   "  color: white;"
// // //   "  padding: 12px 25px;"
// // //   "  border-radius: 12px;"
// // //   "  font-weight: bold;"
// // //   "  display: flex;"
// // //   "  align-items: center;"
// // //   "  gap: 10px;"
// // //   "}"
  
// // //   "/* Controls */"
// // //   ".controls-section {"
// // //   "  background: rgba(255, 255, 255, 0.95);"
// // //   "  border-radius: 20px;"
// // //   "  padding: 20px;"
// // //   "  margin-bottom: 30px;"
// // //   "  box-shadow: 0 10px 30px rgba(0, 0, 0, 0.1);"
// // //   "}"
  
// // //   ".controls-title {"
// // //   "  margin-bottom: 15px;"
// // //   "  color: #2c3e50;"
// // //   "  font-size: 18px;"
// // //   "}"
  
// // //   ".controls-grid {"
// // //   "  display: grid;"
// // //   "  grid-template-columns: repeat(auto-fit, minmax(200px, 1fr));"
// // //   "  gap: 15px;"
// // //   "}"
  
// // //   ".control-btn {"
// // //   "  background: #3498db;"
// // //   "  color: white;"
// // //   "  border: none;"
// // //   "  padding: 12px 20px;"
// // //   "  border-radius: 10px;"
// // //   "  cursor: pointer;"
// // //   "  font-size: 14px;"
// // //   "  font-weight: 500;"
// // //   "  display: flex;"
// // //   "  align-items: center;"
// // //   "  justify-content: center;"
// // //   "  gap: 8px;"
// // //   "  transition: all 0.3s;"
// // //   "}"
  
// // //   ".control-btn:hover {"
// // //   "  transform: translateY(-2px);"
// // //   "  box-shadow: 0 5px 15px rgba(52, 152, 219, 0.3);"
// // //   "}"
  
// // //   ".control-btn.danger { background: #ff3838; }"
// // //   ".control-btn.danger:hover { box-shadow: 0 5px 15px rgba(255, 56, 56, 0.3); }"
// // //   ".control-btn.warning { background: #f39c12; }"
// // //   ".control-btn.warning:hover { box-shadow: 0 5px 15px rgba(243, 156, 18, 0.3); }"
// // //   ".control-btn.success { background: #27ae60; }"
// // //   ".control-btn.success:hover { box-shadow: 0 5px 15px rgba(39, 174, 96, 0.3); }"
  
// // //   "/* Cards Grid */"
// // //   ".cards-grid {"
// // //   "  display: grid;"
// // //   "  grid-template-columns: repeat(auto-fit, minmax(350px, 1fr));"
// // //   "  gap: 25px;"
// // //   "  margin-bottom: 30px;"
// // //   "}"
  
// // //   "/* Card Styles */"
// // //   ".card {"
// // //   "  background: rgba(255, 255, 255, 0.95);"
// // //   "  border-radius: 20px;"
// // //   "  padding: 25px;"
// // //   "  box-shadow: 0 10px 30px rgba(0, 0, 0, 0.1);"
// // //   "  transition: all 0.3s;"
// // //   "  position: relative;"
// // //   "  overflow: hidden;"
// // //   "}"
  
// // //   ".card:hover {"
// // //   "  transform: translateY(-5px);"
// // //   "  box-shadow: 0 15px 40px rgba(0, 0, 0, 0.15);"
// // //   "}"
  
// // //   ".alert-card {"
// // //   "  border: 3px solid #ff3838;"
// // //   "  animation: pulse 2s infinite;"
// // //   "}"
  
// // //   ".alert-badge {"
// // //   "  position: absolute;"
// // //   "  top: 15px;"
// // //   "  right: 15px;"
// // //   "  background: #ff3838;"
// // //   "  color: white;"
// // //   "  padding: 8px 15px;"
// // //   "  border-radius: 20px;"
// // //   "  font-size: 12px;"
// // //   "  font-weight: bold;"
// // //   "  display: flex;"
// // //   "  align-items: center;"
// // //   "  gap: 5px;"
// // //   "  animation: pulse 1s infinite;"
// // //   "  z-index: 1;"
// // //   "}"
  
// // //   ".card-header {"
// // //   "  margin-bottom: 20px;"
// // //   "}"
  
// // //   ".card-header h3 {"
// // //   "  color: #2c3e50;"
// // //   "  font-size: 20px;"
// // //   "  margin-bottom: 5px;"
// // //   "  display: flex;"
// // //   "  align-items: center;"
// // //   "  gap: 10px;"
// // //   "}"
  
// // //   ".connection-label {"
// // //   "  background: #e8f4fc;"
// // //   "  color: #3498db;"
// // //   "  padding: 4px 10px;"
// // //   "  border-radius: 12px;"
// // //   "  font-size: 12px;"
// // //   "  display: inline-flex;"
// // //   "  align-items: center;"
// // //   "  gap: 5px;"
// // //   "}"
  
// // //   ".node-info {"
// // //   "  display: flex;"
// // //   "  justify-content: space-between;"
// // //   "  align-items: center;"
// // //   "  margin-bottom: 20px;"
// // //   "}"
  
// // //   ".node-id {"
// // //   "  background: #e8f4fc;"
// // //   "  color: #3498db;"
// // //   "  padding: 6px 12px;"
// // //   "  border-radius: 15px;"
// // //   "  font-size: 13px;"
// // //   "  font-weight: 500;"
// // //   "  display: inline-flex;"
// // //   "  align-items: center;"
// // //   "  gap: 6px;"
// // //   "}"
  
// // //   ".status-display {"
// // //   "  display: flex;"
// // //   "  align-items: center;"
// // //   "  gap: 8px;"
// // //   "}"
  
// // //   ".status-icon { font-size: 18px; }"
// // //   ".status-text { font-size: 14px; font-weight: 500; }"
  
// // //   "/* Progress Bar */"
// // //   ".progress-container {"
// // //   "  margin-bottom: 25px;"
// // //   "}"
  
// // //   ".progress-labels {"
// // //   "  display: flex;"
// // //   "  justify-content: space-between;"
// // //   "  align-items: center;"
// // //   "  margin-bottom: 8px;"
// // //   "  font-size: 14px;"
// // //   "}"
  
// // //   ".percent-display {"
// // //   "  font-size: 24px;"
// // //   "  font-weight: bold;"
// // //   "  color: #2c3e50;"
// // //   "}"
  
// // //   ".progress-bar {"
// // //   "  height: 20px;"
// // //   "  background: #ecf0f1;"
// // //   "  border-radius: 10px;"
// // //   "  overflow: hidden;"
// // //   "  margin-bottom: 5px;"
// // //   "}"
  
// // //   ".progress-fill {"
// // //   "  height: 100%;"
// // //   "  border-radius: 10px;"
// // //   "  transition: width 0.5s;"
// // //   "}"
  
// // //   ".progress-fill.good { background: linear-gradient(90deg, #2ecc71, #27ae60); }"
// // //   ".progress-fill.normal { background: linear-gradient(90deg, #3498db, #2980b9); }"
// // //   ".progress-fill.warning { background: linear-gradient(90deg, #f39c12, #e67e22); }"
// // //   ".progress-fill.alert { background: linear-gradient(90deg, #ff3838, #ff0000); animation: pulse 1s infinite; }"
  
// // //   ".progress-markers {"
// // //   "  display: flex;"
// // //   "  justify-content: space-between;"
// // //   "  font-size: 12px;"
// // //   "  color: #7f8c8d;"
// // //   "}"
  
// // //   "/* Card Details */"
// // //   ".card-details {"
// // //   "  margin-bottom: 20px;"
// // //   "}"
  
// // //   ".detail-row {"
// // //   "  display: flex;"
// // //   "  align-items: center;"
// // //   "  gap: 10px;"
// // //   "  margin-bottom: 10px;"
// // //   "  font-size: 14px;"
// // //   "}"
  
// // //   ".detail-row i {"
// // //   "  color: #3498db;"
// // //   "  width: 16px;"
// // //   "}"
  
// // //   ".connection-status {"
// // //   "  padding: 3px 10px;"
// // //   "  border-radius: 12px;"
// // //   "  font-size: 12px;"
// // //   "  font-weight: 500;"
// // //   "}"
  
// // //   ".connection-status.online { background: #d5f4e6; color: #27ae60; }"
// // //   ".connection-status.offline { background: #fdeaea; color: #e74c3c; }"
  
// // //   "/* Action Buttons */"
// // //   ".action-buttons {"
// // //   "  display: flex;"
// // //   "  gap: 10px;"
// // //   "  margin-bottom: 20px;"
// // //   "}"
  
// // //   ".action-btn {"
// // //   "  flex: 1;"
// // //   "  padding: 10px;"
// // //   "  border: none;"
// // //   "  border-radius: 10px;"
// // //   "  cursor: pointer;"
// // //   "  font-size: 14px;"
// // //   "  font-weight: 500;"
// // //   "  display: flex;"
// // //   "  align-items: center;"
// // //   "  justify-content: center;"
// // //   "  gap: 8px;"
// // //   "  transition: all 0.3s;"
// // //   "}"
  
// // //   ".reset-btn {"
// // //   "  background: #f8f9fa;"
// // //   "  color: #3498db;"
// // //   "  border: 1px solid #3498db;"
// // //   "}"
  
// // //   ".reset-btn:hover { background: #e8f4fc; }"
  
// // //   ".clear-btn {"
// // //   "  background: #27ae60;"
// // //   "  color: white;"
// // //   "}"
  
// // //   ".clear-btn:hover { background: #229954; }"
  
// // //   "/* Card Footer */"
// // //   ".card-footer {"
// // //   "  display: flex;"
// // //   "  gap: 10px;"
// // //   "}"
  
// // //   ".map-link, .info-btn {"
// // //   "  flex: 1;"
// // //   "  text-align: center;"
// // //   "  padding: 10px;"
// // //   "  border-radius: 10px;"
// // //   "  text-decoration: none;"
// // //   "  font-size: 14px;"
// // //   "  font-weight: 500;"
// // //   "  transition: all 0.3s;"
// // //   "  display: flex;"
// // //   "  align-items: center;"
// // //   "  justify-content: center;"
// // //   "  gap: 8px;"
// // //   "}"
  
// // //   ".map-link {"
// // //   "  background: #3498db;"
// // //   "  color: white;"
// // //   "}"
  
// // //   ".map-link:hover {"
// // //   "  background: #2980b9;"
// // //   "  transform: translateY(-2px);"
// // //   "}"
  
// // //   ".info-btn {"
// // //   "  background: #f8f9fa;"
// // //   "  color: #7f8c8d;"
// // //   "  border: 1px solid #ddd;"
// // //   "  cursor: pointer;"
// // //   "}"
  
// // //   ".info-btn:hover {"
// // //   "  background: #e8e8e8;"
// // //   "  transform: translateY(-2px);"
// // //   "}"
  
// // //   "/* Footer */"
// // //   ".footer {"
// // //   "  text-align: center;"
// // //   "  color: white;"
// // //   "  margin-top: 40px;"
// // //   "  padding: 20px;"
// // //   "  font-size: 14px;"
// // //   "}"
  
// // //   ".footer-info {"
// // //   "  display: flex;"
// // //   "  justify-content: center;"
// // //   "  gap: 30px;"
// // //   "  margin-bottom: 10px;"
// // //   "  flex-wrap: wrap;"
// // //   "}"
  
// // //   "/* Notification */"
// // //   ".notification {"
// // //   "  position: fixed;"
// // //   "  top: 20px;"
// // //   "  right: 20px;"
// // //   "  background: #ff3838;"
// // //   "  color: white;"
// // //   "  padding: 20px 25px;"
// // //   "  border-radius: 15px;"
// // //   "  box-shadow: 0 10px 30px rgba(255, 56, 56, 0.3);"
// // //   "  z-index: 1000;"
// // //   "  animation: slideIn 0.5s, pulse 2s infinite;"
// // //   "  max-width: 400px;"
// // //   "  display: none;"
// // //   "}"
  
// // //   ".notification-content {"
// // //   "  display: flex;"
// // //   "  align-items: center;"
// // //   "  gap: 15px;"
// // //   "}"
  
// // //   ".notification-icon { font-size: 28px; }"
  
// // //   ".notification-text h4 {"
// // //   "  margin: 0 0 5px 0;"
// // //   "  font-size: 16px;"
// // //   "}"
  
// // //   ".notification-text p {"
// // //   "  margin: 0;"
// // //   "  font-size: 14px;"
// // //   "  opacity: 0.9;"
// // //   "}"
  
// // //   ".close-notification {"
// // //   "  background: none;"
// // //   "  border: none;"
// // //   "  color: white;"
// // //   "  font-size: 20px;"
// // //   "  cursor: pointer;"
// // //   "  padding: 0;"
// // //   "  margin-left: 10px;"
// // //   "}"
  
// // //   "/* Animations */"
// // //   "@keyframes pulse {"
// // //   "  0% { box-shadow: 0 0 0 0 rgba(255, 56, 56, 0.7); }"
// // //   "  70% { box-shadow: 0 0 0 15px rgba(255, 56, 56, 0); }"
// // //   "  100% { box-shadow: 0 0 0 0 rgba(255, 56, 56, 0); }"
// // //   "}"
  
// // //   "@keyframes slideIn {"
// // //   "  from { transform: translateX(100%); opacity: 0; }"
// // //   "  to { transform: translateX(0); opacity: 1; }"
// // //   "}"
  
// // //   "/* Responsive */"
// // //   "@media (max-width: 768px) {"
// // //   "  .cards-grid { grid-template-columns: 1fr; }"
// // //   "  .header-content { flex-direction: column; }"
// // //   "  .stats-section { justify-content: center; }"
// // //   "}"
// // //   "</style>"
// // //   "</head><body>"
  
// // //   "<div class='notification' id='notification'>"
// // //   "  <div class='notification-content'>"
// // //   "    <div class='notification-icon'>🚨</div>"
// // //   "    <div class='notification-text'>"
// // //   "      <h4 id='notificationTitle'></h4>"
// // //   "      <p id='notificationMessage'></p>"
// // //   "    </div>"
// // //   "  </div>"
// // //   "  <button class='close-notification' onclick='closeNotification()'>&times;</button>"
// // //   "</div>"
  
// // //   "<div class='container'>"
  
// // //   "<div class='header'>"
// // //   "<div class='header-content'>"
// // //   "<div class='title-section'>"
// // //   "<h1><i class='fas fa-trash-alt'></i> ระบบจัดการถังขยะอัจฉริยะ</h1>"
// // //   "<p>สถานะการใช้งานเรียลไทม์ • อัพเดทอัตโนมัติ</p>"
// // //   "</div>"
// // //   "<div class='stats-section'>"
// // //   "<div class='stat-item'>"
// // //   "<div class='stat-value'>" + String(avgPercent) + "%</div>"
// // //   "<div class='stat-label'>ระดับขยะเฉลี่ย</div>"
// // //   "</div>"
// // //   "<div class='stat-item'>"
// // //   "<div class='stat-value'>" + String(fullBins) + "</div>"
// // //   "<div class='stat-label'>ถังที่เต็มแล้ว</div>"
// // //   "</div>"
// // //   "<div class='stat-item'>"
// // //   "<div class='stat-value'>4</div>"
// // //   "<div class='stat-label'>จำนวนถังทั้งหมด</div>"
// // //   "</div>"
// // //   "<div class='system-status'>"
// // //   "<span class='status-icon'>" + statusIcon + "</span>"
// // //   "<span>" + systemStatus + "</span>"
// // //   "</div>"
// // //   "</div>"
// // //   "</div>"
// // //   "</div>"
  
// // //   "<div class='controls-section'>"
// // //   "<h3 class='controls-title'><i class='fas fa-cogs'></i> การควบคุมระบบ</h3>"
// // //   "<div class='controls-grid'>"
// // //   "<button class='control-btn' onclick='toggleSimulator()'>"
// // //   "<i class='fas fa-play'></i> เปิด/ปิด Simulator"
// // //   "</button>"
// // //   "<button class='control-btn warning' onclick='testAlert()'>"
// // //   "<i class='fas fa-bell'></i> ทดสอบการแจ้งเตือน"
// // //   "</button>"
// // //   "<button class='control-btn danger' onclick='testFullAlert()'>"
// // //   "<i class='fas fa-exclamation-triangle'></i> ทดสอบถังเต็ม"
// // //   "</button>"
// // //   "<button class='control-btn success' onclick='clearAllAlerts()'>"
// // //   "<i class='fas fa-check-circle'></i> เคลียร์การแจ้งเตือนทั้งหมด"
// // //   "</button>"
// // //   "<button class='control-btn' onclick='refreshData()'>"
// // //   "<i class='fas fa-sync-alt'></i> รีเฟรชข้อมูล"
// // //   "</button>"
// // //   "<button class='control-btn' onclick='showSystemInfo()'>"
// // //   "<i class='fas fa-info-circle'></i> ข้อมูลระบบ"
// // //   "</button>"
// // //   "</div>"
// // //   "</div>"
  
// // //   "<div class='cards-grid'>";

// // //   for (int i = 1; i <= 4; i++) {
// // //     html += card(i);
// // //   }

// // //   html += 
// // //     "</div>"
    
// // //     "<div class='footer'>"
// // //     "<div class='footer-info'>"
// // //     "<span><i class='fas fa-wifi'></i> IP: " + WiFi.localIP().toString() + "</span>"
// // //     "<span><i class='fas fa-clock'></i> อัพเดทล่าสุด: <span id='updateTime'>0</span> วินาทีที่แล้ว</span>"
// // //     "<span><i class='fas fa-server'></i> ระบบพร้อมใช้งาน</span>"
// // //     "</div>"
// // //     "<p>ระบบจัดการถังขยะอัจฉริยะ • © 2024 Smart Trash Management System</p>"
// // //     "</div>"
    
// // //     "</div>"
    
// // //     "<script>"
// // //     "let lastUpdateTime = 0;"
// // //     "let notificationTimeout = null;"
// // //     "let alertHistory = [];"
// // //     ""
// // //     "function showNotification(title, message) {"
// // //     "  const notification = document.getElementById('notification');"
// // //     "  const titleEl = document.getElementById('notificationTitle');"
// // //     "  const messageEl = document.getElementById('notificationMessage');"
// // //     "  "
// // //     "  titleEl.textContent = title;"
// // //     "  messageEl.textContent = message;"
// // //     "  notification.style.display = 'block';"
// // //     "  "
// // //     "  // อัพเดทเสียงเตือน"
// // //     "  playNotificationSound();"
// // //     "  "
// // //     "  // ปิดอัตโนมัติหลังจาก 10 วินาที"
// // //     "  if (notificationTimeout) clearTimeout(notificationTimeout);"
// // //     "  notificationTimeout = setTimeout(() => {"
// // //     "    notification.style.display = 'none';"
// // //     "  }, 10000);"
// // //     "}"
// // //     ""
// // //     "function closeNotification() {"
// // //     "  document.getElementById('notification').style.display = 'none';"
// // //     "  if (notificationTimeout) clearTimeout(notificationTimeout);"
// // //     "}"
// // //     ""
// // //     "function playNotificationSound() {"
// // //     "  try {"
// // //     "    const audio = new Audio('https://assets.mixkit.co/sfx/preview/mixkit-alarm-digital-clock-beep-989.mp3');"
// // //     "    audio.volume = 0.5;"
// // //     "    audio.play();"
// // //     "  } catch(e) {"
// // //     "    console.log('Could not play sound');"
// // //     "  }"
// // //     "}"
// // //     ""
// // //     "function updateData() {"
// // //     "  fetch('/api')"
// // //     "    .then(response => response.json())"
// // //     "    .then(data => {"
// // //     "      let hasNewAlert = false;"
// // //     "      let newAlertNode = null;"
// // //     "      let fullBins = 0;"
// // //     "      "
// // //     "      data.forEach(node => {"
// // //     "        const card = document.getElementById('node-card-' + node.id);"
// // //     "        if (card) {"
// // //     "          // อัพเดทเปอร์เซ็นต์"
// // //     "          const percent = node.percent > 100 ? 100 : node.percent;"
// // //     "          card.querySelector('.progress-fill').style.width = percent + '%';"
// // //     "          card.querySelector('.percent-display').textContent = node.percent + '%';"
// // //     "          "
// // //     "          // อัพเดทสถานะ"
// // //     "          if (node.percent >= 85) {"
// // //     "            fullBins++;"
// // //     "            card.classList.add('alert-card');"
// // //     "            card.querySelector('.progress-fill').className = 'progress-fill alert';"
// // //     "            card.querySelector('.status-icon').textContent = '🔴';"
// // //     "            card.querySelector('.status-text').textContent = 'เต็มแล้ว!';"
// // //     "            "
// // //     "            // ตรวจสอบว่าเป็น alert ใหม่หรือไม่"
// // //     "            if (node.alertTriggered && !alertHistory.includes(node.id + '-' + node.percent)) {"
// // //     "              hasNewAlert = true;"
// // //     "              newAlertNode = node;"
// // //     "              alertHistory.push(node.id + '-' + node.percent);"
// // //     "            }"
// // //     "          } else if (node.percent >= 70) {"
// // //     "            card.classList.remove('alert-card');"
// // //     "            card.querySelector('.progress-fill').className = 'progress-fill warning';"
// // //     "            card.querySelector('.status-icon').textContent = '🟡';"
// // //     "            card.querySelector('.status-text').textContent = 'เกือบเต็ม';"
// // //     "          } else if (node.percent >= 50) {"
// // //     "            card.classList.remove('alert-card');"
// // //     "            card.querySelector('.progress-fill').className = 'progress-fill normal';"
// // //     "            card.querySelector('.status-icon').textContent = '🟢';"
// // //     "            card.querySelector('.status-text').textContent = 'ปานกลาง';"
// // //     "          } else {"
// // //     "            card.classList.remove('alert-card');"
// // //     "            card.querySelector('.progress-fill').className = 'progress-fill good';"
// // //     "            card.querySelector('.status-icon').textContent = '🟢';"
// // //     "            card.querySelector('.status-text').textContent = 'ว่าง';"
// // //     "          }"
// // //     "          "
// // //     "          // อัพเดทสถานะออนไลน์"
// // //     "          const statusEl = card.querySelector('.connection-status');"
// // //     "          statusEl.textContent = node.online ? 'ออนไลน์' : 'ออฟไลน์';"
// // //     "          statusEl.className = 'connection-status ' + (node.online ? 'online' : 'offline');"
// // //     "          "
// // //     "          // อัพเดทเวลา"
// // //     "          const secondsAgo = Math.floor((Date.now() - node.lastUpdate) / 1000);"
// // //     "          const timeEl = card.querySelector('.detail-row:nth-child(2) span');"
// // //     "          if (secondsAgo < 60) {"
// // //     "            timeEl.textContent = 'อัพเดท ' + secondsAgo + ' วินาทีที่แล้ว';"
// // //     "          } else if (secondsAgo < 3600) {"
// // //     "            timeEl.textContent = 'อัพเดท ' + Math.floor(secondsAgo / 60) + ' นาทีที่แล้ว';"
// // //     "          } else {"
// // //     "            timeEl.textContent = 'อัพเดท ' + Math.floor(secondsAgo / 3600) + ' ชั่วโมงที่แล้ว';"
// // //     "          }"
// // //     "        }"
// // //     "      });"
// // //     "      "
// // //     "      // อัพเดทสถิติ"
// // //     "      document.querySelector('.stat-item:nth-child(1) .stat-value').textContent = "
// // //     "        Math.floor(data.reduce((sum, node) => sum + node.percent, 0) / data.length) + '%';"
// // //     "      document.querySelector('.stat-item:nth-child(2) .stat-value').textContent = fullBins;"
// // //     "      "
// // //     "      // อัพเดทสถานะระบบ"
// // //     "      const statusEl = document.querySelector('.system-status');"
// // //     "      if (fullBins > 0) {"
// // //     "        statusEl.style.background = '#ff3838';"
// // //     "        statusEl.innerHTML = '<span class=\"status-icon\">🔴</span><span>มี ' + fullBins + ' ถังเต็ม</span>';"
// // //     "      } else if (data.some(n => n.percent >= 70)) {"
// // //     "        statusEl.style.background = '#f39c12';"
// // //     "        statusEl.innerHTML = '<span class=\"status-icon\">🟡</span><span>มีถังเกือบเต็ม</span>';"
// // //     "      } else {"
// // //     "        statusEl.style.background = '#27ae60';"
// // //     "        statusEl.innerHTML = '<span class=\"status-icon\">🟢</span><span>ระบบปกติ</span>';"
// // //     "      }"
// // //     "      "
// // //     "      // แสดงการแจ้งเตือนถ้ามี alert ใหม่"
// // //     "      if (hasNewAlert && newAlertNode) {"
// // //     "        setTimeout(() => {"
// // //     "          showNotification("
// // //     "            '🚨 ถังขยะเต็มแล้ว!',"
// // //     "            'ถังขยะที่ ' + newAlertNode.location + ' เต็มแล้ว ' + newAlertNode.percent + '% โปรดรีบดำเนินการเก็บขยะ'"
// // //     "          );"
// // //     "        }, 500);"
// // //     "      }"
// // //     "      "
// // //     "      // อัพเดทเวลาล่าสุด"
// // //     "      lastUpdateTime = Date.now();"
// // //     "      document.getElementById('updateTime').textContent = '0';"
// // //     "    })"
// // //     "    .catch(error => console.error('Error:', error));"
// // //     "}"
// // //     ""
// // //     "function toggleSimulator() {"
// // //     "  fetch('/simulate')"
// // //     "    .then(response => response.text())"
// // //     "    .then(text => {"
// // //     "      alert('สถานะ Simulator: ' + text);"
// // //     "      updateData();"
// // //     "    });"
// // //     "}"
// // //     ""
// // //     "function testAlert() {"
// // //     "  const randomNode = Math.floor(Math.random() * 4) + 1;"
// // //     "  const testPercent = 92;"
// // //     "  "
// // //     "  fetch('/update?id=' + randomNode + '&percent=' + testPercent)"
// // //     "    .then(() => {"
// // //     "      showNotification('🔔 ทดสอบการแจ้งเตือน', 'กำลังทดสอบการแจ้งเตือนสำหรับ Node ' + randomNode);"
// // //     "      setTimeout(updateData, 1000);"
// // //     "    });"
// // //     "}"
// // //     ""
// // //     "function testFullAlert() {"
// // //     "  showNotification("
// // //     "    '🚨 ทดสอบ: ถังขยะเต็มแล้ว!',"
// // //     "    'ถังขยะที่ โรงยิม 1 เต็มแล้ว 95% โปรดรีบดำเนินการเก็บขยะ'"
// // //     "  );"
// // //     "}"
// // //     ""
// // //     "function clearAllAlerts() {"
// // //     "  if (confirm('คุณต้องการเคลียร์การแจ้งเตือนทั้งหมดใช่หรือไม่?')) {"
// // //     "    fetch('/clearalerts')"
// // //     "      .then(() => {"
// // //     "        showNotification('✅ เคลียร์การแจ้งเตือน', 'เคลียร์การแจ้งเตือนทั้งหมดแล้ว');"
// // //     "        alertHistory = [];"
// // //     "        updateData();"
// // //     "      });"
// // //     "  }"
// // //     "}"
// // //     ""
// // //     "function resetNode(nodeId) {"
// // //     "  if (confirm('คุณต้องการรีเซ็ตถังขยะหมายเลข ' + nodeId + ' ใช่หรือไม่?')) {"
// // //     "    fetch('/resetnode?id=' + nodeId)"
// // //     "      .then(() => {"
// // //     "        showNotification('🔄 รีเซ็ตถังขยะ', 'รีเซ็ตถังขยะหมายเลข ' + nodeId + ' แล้ว');"
// // //     "        updateData();"
// // //     "      });"
// // //     "  }"
// // //     "}"
// // //     ""
// // //     "function clearNodeAlert(nodeId) {"
// // //     "  if (confirm('ยืนยันว่าจัดการถังขยะหมายเลข ' + nodeId + ' แล้วใช่หรือไม่?')) {"
// // //     "    fetch('/update?id=' + nodeId + '&percent=30')"
// // //     "      .then(() => {"
// // //     "        showNotification('✅ จัดการถังขยะแล้ว', 'บันทึกการจัดการถังขยะหมายเลข ' + nodeId + ' แล้ว');"
// // //     "        updateData();"
// // //     "      });"
// // //     "  }"
// // //     "}"
// // //     ""
// // //     "function showNodeDetails(nodeId) {"
// // //     "  alert('รายละเอียดถังขยะหมายเลข ' + nodeId + '\\n' +"
// // //     "        'สถานที่: ' + document.querySelector('#node-card-' + nodeId + ' h3').textContent + '\\n' +"
// // //     "        'ระดับขยะ: ' + document.querySelector('#node-card-' + nodeId + ' .percent-display').textContent + '\\n' +"
// // //     "        'สถานะ: ' + document.querySelector('#node-card-' + nodeId + ' .status-text').textContent);"
// // //     "}"
// // //     ""
// // //     "function refreshData() {"
// // //     "  updateData();"
// // //     "  showNotification('🔄 รีเฟรชข้อมูล', 'กำลังอัพเดทข้อมูลล่าสุด...');"
// // //     "}"
// // //     ""
// // //     "function showSystemInfo() {"
// // //     "  alert("
// // //     "    'ข้อมูลระบบ\\n\\n' +"
// // //     "    'ESP32 IP: " + WiFi.localIP().toString() + "\\n' +"
// // //     "    'จำนวนถัง: 4 ถัง\\n' +"
// // //     "    'ระบบแจ้งเตือน: 85%+\\n' +"
// // //     "    'อัพเดทอัตโนมัติ: ทุก 2 วินาที'"
// // //     "  );"
// // //     "}"
// // //     ""
// // //     "// อัพเดทข้อมูลทุก 2 วินาที"
// // //     "setInterval(updateData, 2000);"
// // //     ""
// // //     "// อัพเดทเวลาที่แล้วทุก 1 วินาที"
// // //     "setInterval(() => {"
// // //     "  if (lastUpdateTime > 0) {"
// // //     "    const seconds = Math.floor((Date.now() - lastUpdateTime) / 1000);"
// // //     "    document.getElementById('updateTime').textContent = seconds;"
// // //     "  }"
// // //     "}, 1000);"
// // //     ""
// // //     "// โหลดข้อมูลครั้งแรก"
// // //     "window.onload = function() {"
// // //     "  updateData();"
// // //     "  showNotification('🚀 ระบบพร้อมใช้งาน', 'ระบบจัดการถังขยะอัจฉริยะเริ่มทำงานแล้ว');"
// // //     "}"
// // //     ""
// // //     "// ปิด notification เมื่อคลิกที่พื้นหลัง"
// // //     "document.addEventListener('click', function(event) {"
// // //     "  const notification = document.getElementById('notification');"
// // //     "  if (event.target === notification) {"
// // //     "    closeNotification();"
// // //     "  }"
// // //     "});"
// // //     "</script>"
// // //     "</body></html>";
    
// // //   server.send(200, "text/html", html);
// // // }

// // // /* ===== SIMULATOR ===== */
// // // void simulateSensorData() {
// // //   static unsigned long lastSimulation = 0;
  
// // //   if (!simulatorEnabled || (millis() - lastSimulation < 5000)) {
// // //     return;
// // //   }
  
// // //   for (int i = 2; i <= 4; i++) {
// // //     if (millis() - node[i].lastUpdate > 30000) {
// // //       int randomPercent = random(10, 90);
// // //       node[i].percent = randomPercent;
// // //       node[i].lastUpdate = millis() - random(1000, 10000);
      
// // //       if (randomPercent >= 85 && !node[i].alertTriggered) {
// // //         node[i].alertTriggered = true;
// // //         node[i].alertActive = true;
// // //         node[i].lastAlertTime = millis();
// // //       }
      
// // //       Serial.print("🎲 Simulated Node ");
// // //       Serial.print(i);
// // //       Serial.print(": ");
// // //       Serial.print(randomPercent);
// // //       Serial.println("%");
// // //     }
// // //   }
  
// // //   lastSimulation = millis();
// // // }

// // // /* ===== SETUP ===== */
// // // void setup() {
// // //   Serial.begin(115200);
// // //   delay(1000);
  
// // //   Serial.println("\n================================================");
// // //   Serial.println("        ระบบจัดการถังขยะอัจฉริยะ");
// // //   Serial.println("================================================");
// // //   Serial.println("📍 สถานที่: โรงยิม 1");
// // //   Serial.println("📡 โหมด: Node 1 - Web Server");
// // //   Serial.println("================================================\n");
  
// // //   pinMode(TRIG_PIN, OUTPUT);
// // //   pinMode(ECHO_PIN, INPUT);
// // //   digitalWrite(TRIG_PIN, LOW);
  
// // //   // เชื่อมต่อ WiFi
// // //   WiFi.mode(WIFI_STA);
// // //   WiFi.begin(ssid, password);
  
// // //   Serial.print("กำลังเชื่อมต่อ WiFi");
// // //   int attempts = 0;
// // //   while (WiFi.status() != WL_CONNECTED && attempts < 30) {
// // //     delay(500);
// // //     Serial.print(".");
// // //     attempts++;
// // //   }
  
// // //   if (WiFi.status() == WL_CONNECTED) {
// // //     Serial.println("\n✅ เชื่อมต่อ WiFi สำเร็จ!");
// // //     Serial.print("📱 ที่อยู่ IP: ");
// // //     Serial.println(WiFi.localIP());
// // //   } else {
// // //     Serial.println("\n❌ การเชื่อมต่อ WiFi ล้มเหลว");
// // //   }
  
// // //   // ตั้งค่าข้อมูลเริ่มต้น
// // //   randomSeed(analogRead(0));
  
// // //   for (int i = 1; i <= 4; i++) {
// // //     node[i].sender = i;
// // //     node[i].percent = 0;
// // //     node[i].lastUpdate = millis() - 60000;
// // //     node[i].alertActive = false;
// // //     node[i].alertTriggered = false;
// // //     node[i].lastAlertTime = 0;
// // //   }
  
// // //   // ข้อมูลตำแหน่ง
// // //   node[1].latitude = 16.199183;
// // //   node[1].longitude = 103.273303;
// // //   strcpy(node[1].location, "โรงยิม 1");
  
// // //   node[2].latitude = 16.198365;
// // //   node[2].longitude = 103.273233;
// // //   strcpy(node[2].location, "สนาม 3");
  
// // //   node[3].latitude = 16.199800;
// // //   node[3].longitude = 103.274200;
// // //   strcpy(node[3].location, "โรงอาหาร");
  
// // //   node[4].latitude = 16.200100;
// // //   node[4].longitude = 103.274600;
// // //   strcpy(node[4].location, "สนามกีฬา");
  
// // //   // ตั้งค่าเว็บเซิร์ฟเวอร์
// // //   server.on("/", handleRoot);
// // //   server.on("/api", handleAPI);
// // //   server.on("/update", handleUpdate);
// // //   server.on("/simulate", handleSimulate);
// // //   server.on("/clearalerts", handleClearAlerts);
// // //   server.on("/resetnode", handleResetNode);
// // //   server.begin();
  
// // //   Serial.println("\n✅ เว็บเซิร์ฟเวอร์เริ่มทำงานแล้ว");
// // //   Serial.println("🌐 เปิดเบราว์เซอร์ที่: http://" + WiFi.localIP().toString());
// // //   Serial.println("\n🚨 ระบบแจ้งเตือน: พร้อมใช้งาน");
// // //   Serial.println("📊 แจ้งเตือนเมื่อขยะเกิน 85%");
// // //   Serial.println("🔔 มี pop-up แจ้งเตือนแบบเรียลไทม์");
// // // }

// // // /* ===== LOOP ===== */
// // // void loop() {
// // //   server.handleClient();
  
// // //   static unsigned long lastSensorUpdate = 0;
// // //   static unsigned long lastStatus = 0;
  
// // //   // อ่านเซนเซอร์ Node 1 ทุก 2 วินาที
// // //   if (millis() - lastSensorUpdate >= 2000) {
// // //     long distance = readDistance();
// // //     int percent = map(distance, BIN_HEIGHT, 5, 0, 100);
// // //     percent = constrain(percent, 0, 100);
    
// // //     // ตั้งค่า alert ถ้าเกิน 85%
// // //     if (percent >= 85 && !node[1].alertTriggered) {
// // //       node[1].alertTriggered = true;
// // //       node[1].alertActive = true;
// // //       node[1].lastAlertTime = millis();
// // //     } else if (percent < 70 && node[1].alertActive) {
// // //       node[1].alertActive = false;
// // //       node[1].alertTriggered = false;
// // //     }
    
// // //     node[1].percent = percent;
// // //     node[1].lastUpdate = millis();
    
// // //     if (millis() - lastSensorUpdate >= 10000) { // แสดงทุก 10 วินาที
// // //       Serial.print("📊 Node 1: ");
// // //       Serial.print(distance);
// // //       Serial.print("cm = ");
// // //       Serial.print(percent);
// // //       Serial.println("%");
// // //     }
    
// // //     lastSensorUpdate = millis();
// // //   }
  
// // //   // Simulate data ถ้าต้องการ
// // //   simulateSensorData();
  
// // //   // ตรวจสอบและส่งการแจ้งเตือน
// // //   checkAndSendAlerts();
  
// // //   // แสดงสถานะทุก 15 วินาที
// // //   if (millis() - lastStatus >= 15000) {
// // //     int alertCount = 0;
// // //     Serial.println("\n📡 สถานะระบบ:");
// // //     Serial.println("IP: " + WiFi.localIP().toString());
    
// // //     for (int i = 1; i <= 4; i++) {
// // //       if (node[i].percent >= 85) alertCount++;
// // //       Serial.printf("ถัง %d (%s): %d%% %s\n", 
// // //         i, node[i].location, node[i].percent,
// // //         node[i].percent >= 85 ? "🚨" : "");
// // //     }
    
// // //     if (alertCount > 0) {
// // //       Serial.printf("⚠️  แจ้งเตือน: มี %d ถังที่เต็มแล้ว!\n", alertCount);
// // //     }
    
// // //     lastStatus = millis();
// // //   }
  
// // //   delay(10);
// // // }
// // #include <WiFi.h>
// // #include <WebServer.h>
// // #include <esp_now.h>
// // #include <esp_wifi.h>
// // #include <HTTPClient.h>
// // #include <ArduinoJson.h>

// // /* ===== SENSOR ===== */
// // #define TRIG_PIN 5
// // #define ECHO_PIN 18
// // #define BIN_HEIGHT 95

// // /* ===== WIFI ===== */
// // const char* ssid = "iPhone13";
// // const char* password = "09090909";

// // /* ===== TELEGRAM ===== */
// // const char* TELEGRAM_BOT_TOKEN = "YOUR_BOT_TOKEN_HERE";  // เปลี่ยนเป็น Token ของคุณ
// // const char* TELEGRAM_CHAT_ID = "YOUR_CHAT_ID_HERE";      // เปลี่ยนเป็น Chat ID ของคุณ

// // /* ===== WEB ===== */
// // WebServer server(80);

// // /* ===== STRUCT ===== */
// // typedef struct {
// //   uint8_t sender;
// //   uint8_t percent;
// //   float latitude;
// //   float longitude;
// //   char location[32];
// //   unsigned long lastUpdate;
// //   bool alertActive;
// //   unsigned long lastAlertTime;
// //   bool alertTriggered;
// //   bool telegramNotified;  // เพิ่มฟิลด์สำหรับติดตามว่าแจ้ง Telegram แล้วหรือยัง
// // } TrashData;

// // /* ===== GLOBAL VARIABLES ===== */
// // TrashData node[5];
// // bool simulatorEnabled = false;
// // bool globalAlertActive = false;
// // unsigned long lastNotificationTime = 0;
// // bool telegramEnabled = true;  // เปิด/ปิดการแจ้งเตือน Telegram

// // /* ===== SENSOR FUNCTION ===== */
// // long readDistance() {
// //   digitalWrite(TRIG_PIN, LOW);
// //   delayMicroseconds(2);
// //   digitalWrite(TRIG_PIN, HIGH);
// //   delayMicroseconds(10);
// //   digitalWrite(TRIG_PIN, LOW);

// //   long d = pulseIn(ECHO_PIN, HIGH, 30000);
// //   if (d == 0) return BIN_HEIGHT;
// //   return d * 0.034 / 2;
// // }

// // /* ===== TELEGRAM FUNCTIONS ===== */
// // void sendTelegramMessage(String message) {
// //   if (!telegramEnabled || WiFi.status() != WL_CONNECTED) {
// //     return;
// //   }

// //   HTTPClient http;
// //   String url = "https://api.telegram.org/bot" + String(TELEGRAM_BOT_TOKEN) + "/sendMessage";
  
// //   http.begin(url);
// //   http.addHeader("Content-Type", "application/json");
  
// //   // Escape special characters for JSON
// //   message.replace("\"", "\\\"");
// //   message.replace("\n", "\\n");
  
// //   String json = "{\"chat_id\":\"" + String(TELEGRAM_CHAT_ID) + "\",\"text\":\"" + message + "\",\"parse_mode\":\"HTML\"}";
  
// //   int httpCode = http.POST(json);
  
// //   if (httpCode == 200) {
// //     Serial.println("✅ Telegram: Message sent successfully");
// //   } else {
// //     Serial.print("❌ Telegram: Failed to send message, code: ");
// //     Serial.println(httpCode);
// //   }
  
// //   http.end();
// // }

// // void sendTrashAlert(int nodeId) {
// //   if (!node[nodeId].telegramNotified) {
// //     String message = "";
// //     message += "🚨 <b>ถังขยะเต็มแล้ว!</b>\n\n";
// //     message += "📍 <b>สถานที่:</b> " + String(node[nodeId].location) + "\n";
// //     message += "📊 <b>ระดับขยะ:</b> " + String(node[nodeId].percent) + "%\n";
// //     message += "🆔 <b>หมายเลขถัง:</b> " + String(nodeId) + "\n";
// //     message += "🗺️ <b>พิกัด GPS:</b>\n";
// //     message += "   " + String(node[nodeId].latitude, 6) + ", " + String(node[nodeId].longitude, 6) + "\n";
// //     message += "🔗 <b>Google Maps:</b>\n";
// //     message += "   https://maps.google.com/?q=" + String(node[nodeId].latitude, 6) + "," + String(node[nodeId].longitude, 6) + "\n\n";
// //     message += "⏰ <b>เวลา:</b> " + getCurrentTime() + "\n\n";
// //     message += "⚠️ <i>โปรดรีบดำเนินการเก็บขยะจากจุดนี้</i>";
    
// //     sendTelegramMessage(message);
// //     node[nodeId].telegramNotified = true;
// //     Serial.println("📱 Telegram alert sent for Node " + String(nodeId));
// //   }
// // }

// // void sendTrashCleared(int nodeId) {
// //   String message = "";
// //   message += "✅ <b>จัดการถังขยะแล้ว</b>\n\n";
// //   message += "📍 <b>สถานที่:</b> " + String(node[nodeId].location) + "\n";
// //   message += "📊 <b>ระดับขยะใหม่:</b> " + String(node[nodeId].percent) + "%\n";
// //   message += "🆔 <b>หมายเลขถัง:</b> " + String(nodeId) + "\n";
// //   message += "⏰ <b>เวลา:</b> " + getCurrentTime();
  
// //   sendTelegramMessage(message);
// //   Serial.println("📱 Telegram cleared notification sent for Node " + String(nodeId));
// // }

// // void sendDailyReport() {
// //   int fullBins = 0;
// //   int warningBins = 0;
// //   int normalBins = 0;
// //   int totalPercent = 0;
  
// //   for (int i = 1; i <= 4; i++) {
// //     totalPercent += node[i].percent;
// //     if (node[i].percent >= 85) fullBins++;
// //     else if (node[i].percent >= 70) warningBins++;
// //     else normalBins++;
// //   }
  
// //   String message = "";
// //   message += "📊 <b>รายงานประจำวัน - ถังขยะอัจฉริยะ</b>\n\n";
// //   message += "📈 <b>สถิติถังขยะ:</b>\n";
// //   message += "   🔴 เต็มแล้ว: " + String(fullBins) + " ถัง\n";
// //   message += "   🟡 เกือบเต็ม: " + String(warningBins) + " ถัง\n";
// //   message += "   🟢 ปกติ: " + String(normalBins) + " ถัง\n\n";
  
// //   message += "📋 <b>รายละเอียดถังขยะ:</b>\n";
// //   for (int i = 1; i <= 4; i++) {
// //     String status = "🟢";
// //     if (node[i].percent >= 85) status = "🔴";
// //     else if (node[i].percent >= 70) status = "🟡";
    
// //     message += "   " + status + " ถัง " + String(i) + " (" + String(node[i].location) + "): " + String(node[i].percent) + "%\n";
// //   }
  
// //   message += "\n⏰ <b>เวลา:</b> " + getCurrentTime() + "\n";
// //   message += "🌐 <b>Dashboard:</b> http://" + WiFi.localIP().toString();
  
// //   sendTelegramMessage(message);
// //   Serial.println("📱 Daily report sent to Telegram");
// // }

// // String getCurrentTime() {
// //   unsigned long seconds = millis() / 1000;
// //   unsigned long minutes = seconds / 60;
// //   unsigned long hours = minutes / 60;
// //   unsigned long days = hours / 24;
  
// //   hours = hours % 24;
// //   minutes = minutes % 60;
// //   seconds = seconds % 60;
  
// //   char timeStr[20];
// //   sprintf(timeStr, "%02lu:%02lu:%02lu", hours, minutes, seconds);
// //   return String(timeStr);
// // }

// // /* ===== HTTP API ENDPOINTS ===== */
// // void handleUpdate() {
// //   if (server.hasArg("id") && server.hasArg("percent")) {
// //     int id = server.arg("id").toInt();
// //     int percent = server.arg("percent").toInt();
    
// //     if (id >= 1 && id <= 4) {
// //       bool wasFull = node[id].percent >= 85;
// //       node[id].percent = constrain(percent, 0, 100);
// //       node[id].sender = id;
// //       node[id].lastUpdate = millis();
      
// //       if (server.hasArg("lat") && server.hasArg("lng")) {
// //         node[id].latitude = server.arg("lat").toFloat();
// //         node[id].longitude = server.arg("lng").toFloat();
// //       }
      
// //       if (server.hasArg("location")) {
// //         String loc = server.arg("location");
// //         loc.toCharArray(node[id].location, 32);
// //       }
      
// //       // ตั้งค่า alert ถ้าเกิน 85%
// //       if (percent >= 85 && !node[id].alertTriggered) {
// //         node[id].alertTriggered = true;
// //         node[id].alertActive = true;
// //         node[id].lastAlertTime = millis();
// //         node[id].telegramNotified = false;  // รีเซ็ตสถานะการแจ้งเตือน Telegram
        
// //         // ส่งแจ้งเตือน Telegram
// //         if (telegramEnabled) {
// //           sendTrashAlert(id);
// //         }
// //       } else if (percent < 70 && node[id].alertActive) {
// //         // เคลียร์การแจ้งเตือน
// //         bool wasAlerted = node[id].alertActive;
// //         node[id].alertActive = false;
// //         node[id].alertTriggered = false;
// //         node[id].telegramNotified = false;
        
// //         // ส่งแจ้งเตือนการเคลียร์ถ้าถังเคยเต็มมาก่อน
// //         if (wasAlerted && telegramEnabled && wasFull) {
// //           sendTrashCleared(id);
// //         }
// //       }
      
// //       Serial.print("✅ Updated Node ");
// //       Serial.print(id);
// //       Serial.print(" to ");
// //       Serial.print(percent);
// //       Serial.println("%");
      
// //       server.send(200, "application/json", "{\"status\":\"ok\",\"node\":" + String(id) + ",\"percent\":" + String(percent) + "}");
// //       return;
// //     }
// //   }
// //   server.send(400, "application/json", "{\"status\":\"error\",\"message\":\"Bad request\"}");
// // }

// // void handleAPI() {
// //   String json = "[";
// //   for (int i = 1; i <= 4; i++) {
// //     if (i > 1) json += ",";
// //     json += "{";
// //     json += "\"id\":" + String(i) + ",";
// //     json += "\"percent\":" + String(node[i].percent) + ",";
// //     json += "\"latitude\":" + String(node[i].latitude, 6) + ",";
// //     json += "\"longitude\":" + String(node[i].longitude, 6) + ",";
// //     json += "\"location\":\"" + String(node[i].location) + "\",";
// //     json += "\"online\":" + String((millis() - node[i].lastUpdate) < 10000 ? "true" : "false") + ",";
// //     json += "\"alertActive\":" + String(node[i].alertActive ? "true" : "false") + ",";
// //     json += "\"alertTriggered\":" + String(node[i].alertTriggered ? "true" : "false") + ",";
// //     json += "\"telegramNotified\":" + String(node[i].telegramNotified ? "true" : "false") + ",";
// //     json += "\"lastUpdate\":" + String(node[i].lastUpdate);
// //     json += "}";
// //   }
// //   json += "]";
  
// //   server.send(200, "application/json", json);
// // }

// // void handleSimulate() {
// //   simulatorEnabled = !simulatorEnabled;
// //   String message = simulatorEnabled ? "Simulator ENABLED" : "Simulator DISABLED";
// //   server.send(200, "text/plain", message);
// //   Serial.println("🔧 " + message);
// // }

// // void handleClearAlerts() {
// //   for (int i = 1; i <= 4; i++) {
// //     node[i].alertActive = false;
// //     node[i].alertTriggered = false;
// //     node[i].telegramNotified = false;
// //   }
// //   globalAlertActive = false;
// //   server.send(200, "text/plain", "Alerts cleared");
// //   Serial.println("🔔 All alerts cleared");
// // }

// // void handleResetNode() {
// //   if (server.hasArg("id")) {
// //     int id = server.arg("id").toInt();
// //     if (id >= 1 && id <= 4) {
// //       bool wasFull = node[id].percent >= 85;
// //       node[id].percent = 0;
// //       node[id].alertActive = false;
// //       node[id].alertTriggered = false;
// //       node[id].telegramNotified = false;
// //       node[id].lastUpdate = millis();
      
// //       // ส่งแจ้งเตือนการเคลียร์ถ้าถังเคยเต็ม
// //       if (wasFull && telegramEnabled) {
// //         sendTrashCleared(id);
// //       }
      
// //       server.send(200, "application/json", "{\"status\":\"ok\",\"message\":\"Node " + String(id) + " reset\"}");
// //       Serial.println("🔄 Node " + String(id) + " reset");
// //       return;
// //     }
// //   }
// //   server.send(400, "application/json", "{\"status\":\"error\",\"message\":\"Bad request\"}");
// // }

// // void handleTelegramToggle() {
// //   telegramEnabled = !telegramEnabled;
// //   String message = telegramEnabled ? "Telegram notifications ENABLED" : "Telegram notifications DISABLED";
// //   server.send(200, "text/plain", message);
// //   Serial.println("📱 " + message);
// // }

// // void handleTelegramTest() {
// //   String message = "🔔 <b>ทดสอบการแจ้งเตือน Telegram</b>\n\n";
// //   message += "ระบบแจ้งเตือนถังขยะอัจฉริยะทำงานปกติ!\n";
// //   message += "🌐 IP: " + WiFi.localIP().toString() + "\n";
// //   message += "⏰ เวลา: " + getCurrentTime() + "\n\n";
// //   message += "✅ <i>ระบบพร้อมรับการแจ้งเตือนเมื่อถังขยะเต็ม</i>";
  
// //   sendTelegramMessage(message);
// //   server.send(200, "text/plain", "Telegram test message sent");
// //   Serial.println("📱 Telegram test message sent");
// // }

// // void handleTelegramReport() {
// //   sendDailyReport();
// //   server.send(200, "text/plain", "Daily report sent to Telegram");
// // }

// // /* ===== CHECK AND SEND ALERTS ===== */
// // void checkAndSendAlerts() {
// //   static unsigned long lastAlertCheck = 0;
// //   static unsigned long lastDailyReport = 0;
  
// //   if (millis() - lastAlertCheck < 5000) {
// //     return;
// //   }
  
// //   globalAlertActive = false;
  
// //   for (int i = 1; i <= 4; i++) {
// //     if (node[i].percent >= 85 && !node[i].alertTriggered) {
// //       node[i].alertActive = true;
// //       node[i].alertTriggered = true;
// //       node[i].lastAlertTime = millis();
// //       node[i].telegramNotified = false;  // ตั้งค่าให้ส่ง Telegram
// //       globalAlertActive = true;
      
// //       Serial.print("🚨 ALERT: Node ");
// //       Serial.print(i);
// //       Serial.print(" (");
// //       Serial.print(node[i].location);
// //       Serial.print(") is ");
// //       Serial.print(node[i].percent);
// //       Serial.println("% FULL!");
      
// //       // ส่งแจ้งเตือน Telegram
// //       if (telegramEnabled) {
// //         sendTrashAlert(i);
// //       }
      
// //       lastNotificationTime = millis();
// //     } else if (node[i].percent < 70 && node[i].alertActive) {
// //       node[i].alertActive = false;
// //       node[i].alertTriggered = false;
// //       node[i].telegramNotified = false;
// //       Serial.print("✅ Alert cleared for Node ");
// //       Serial.println(i);
// //     }
// //   }
  
// //   // ส่งรายงานประจำวันทุก 24 ชั่วโมง
// //   if (millis() - lastDailyReport >= 86400000) { // 24 ชั่วโมง
// //     if (telegramEnabled) {
// //       sendDailyReport();
// //     }
// //     lastDailyReport = millis();
// //   }
  
// //   lastAlertCheck = millis();
// // }

// // /* ===== HELPER FUNCTIONS ===== */
// // String repeatString(const char* str, int n) {
// //   String result = "";
// //   for (int i = 0; i < n; i++) {
// //     result += str;
// //   }
// //   return result;
// // }

// // /* ===== WEB CARD ===== */
// // String card(int id) {
// //   bool online = (millis() - node[id].lastUpdate) < 10000;
// //   unsigned long secondsAgo = (millis() - node[id].lastUpdate) / 1000;
  
// //   String mapLink = "https://www.google.com/maps?q=" +
// //                    String(node[id].latitude, 6) + "," +
// //                    String(node[id].longitude, 6);

// //   int displayPercent = node[id].percent;

// //   String colorClass = "normal";
// //   String alertBadge = "";
// //   String statusIcon = "🟢";
// //   String statusText = "ปกติ";
// //   String telegramBadge = "";
  
// //   if (node[id].percent >= 85) {
// //     colorClass = "alert";
// //     alertBadge = "<div class='alert-badge'><i class='fas fa-exclamation-triangle'></i> เต็มแล้ว!</div>";
// //     statusIcon = "🔴";
// //     statusText = "เต็มแล้ว!";
// //     if (node[id].telegramNotified) {
// //       telegramBadge = "<div class='telegram-badge'><i class='fab fa-telegram'></i> แจ้งแล้ว</div>";
// //     } else {
// //       telegramBadge = "<div class='telegram-badge pending'><i class='fab fa-telegram'></i> รอแจ้ง</div>";
// //     }
// //   } else if (displayPercent >= 70) {
// //     colorClass = "warning";
// //     statusIcon = "🟡";
// //     statusText = "เกือบเต็ม";
// //   } else if (displayPercent >= 50) {
// //     colorClass = "normal";
// //     statusIcon = "🟢";
// //     statusText = "ปานกลาง";
// //   } else {
// //     colorClass = "good";
// //     statusIcon = "🟢";
// //     statusText = "ว่าง";
// //   }

// //   String lastUpdate = "";
// //   if (secondsAgo < 60) {
// //     lastUpdate = "อัพเดท " + String(secondsAgo) + " วินาทีที่แล้ว";
// //   } else if (secondsAgo < 3600) {
// //     lastUpdate = "อัพเดท " + String(secondsAgo / 60) + " นาทีที่แล้ว";
// //   } else {
// //     lastUpdate = "อัพเดท " + String(secondsAgo / 3600) + " ชั่วโมงที่แล้ว";
// //   }

// //   String connectionInfo = "";
// //   if (id == 1) connectionInfo = "<small class='connection-label'><i class='fas fa-microchip'></i> เซ็นเซอร์ในตัว</small>";
// //   else if (id == 2) connectionInfo = "<small class='connection-label'><i class='fas fa-wifi'></i> WiFi HTTP</small>";

// //   String actionButtons = "";
// //   if (node[id].percent >= 85) {
// //     actionButtons = 
// //       "<div class='action-buttons'>"
// //       "<button class='action-btn reset-btn' onclick='resetNode(" + String(id) + ")'><i class='fas fa-redo'></i> รีเซ็ต</button>"
// //       "<button class='action-btn clear-btn' onclick='clearNodeAlert(" + String(id) + ")'><i class='fas fa-check'></i> จัดการแล้ว</button>"
// //       "<button class='action-btn telegram-btn' onclick='sendTelegramAlert(" + String(id) + ")'><i class='fab fa-telegram'></i> ส่งแจ้งเตือน</button>"
// //       "</div>";
// //   }

// //   return
// //     "<div class='card " + String(node[id].alertActive ? "alert-card" : "") + "' id='node-card-" + String(id) + "'>" +
// //     alertBadge +
// //     telegramBadge +
// //     "<div class='card-header'>"
// //     "<h3><i class='fas fa-trash-alt'></i> " + String(node[id].location) + "</h3>"
// //     + connectionInfo +
// //     "</div>"
// //     "<div class='node-info'>"
// //     "<div class='node-id'><i class='fas fa-microchip'></i> Node " + String(id) + "</div>"
// //     "<div class='status-display'>"
// //     "<span class='status-icon'>" + statusIcon + "</span>"
// //     "<span class='status-text'>" + statusText + "</span>"
// //     "</div>"
// //     "</div>"
    
// //     "<div class='progress-container'>"
// //     "<div class='progress-labels'>"
// //     "<span>ระดับขยะ:</span>"
// //     "<span class='percent-display'>" + String(node[id].percent) + "%</span>"
// //     "</div>"
// //     "<div class='progress-bar'>"
// //     "<div class='progress-fill " + colorClass + "' style='width:" + String(displayPercent > 100 ? 100 : displayPercent) + "%'></div>"
// //     "</div>"
// //     "<div class='progress-markers'>"
// //     "<span>0%</span><span>50%</span><span>100%</span>"
// //     "</div>"
// //     "</div>"
    
// //     "<div class='card-details'>"
// //     "<div class='detail-row'>"
// //     "<i class='fas fa-map-marker-alt'></i>"
// //     "<span>พิกัด: " + String(node[id].latitude, 6) + ", " + String(node[id].longitude, 6) + "</span>"
// //     "</div>"
// //     "<div class='detail-row'>"
// //     "<i class='fas fa-clock'></i>"
// //     "<span>" + lastUpdate + "</span>"
// //     "</div>"
// //     "<div class='detail-row'>"
// //     "<i class='fas fa-satellite-dish'></i>"
// //     "<span class='connection-status " + String(online?"online":"offline") + "'>" + (online?"ออนไลน์":"ออฟไลน์") + "</span>"
// //     "</div>"
// //     "</div>"
    
// //     + actionButtons +
    
// //     "<div class='card-footer'>"
// //     "<a href='" + mapLink + "' target='_blank' class='map-link'><i class='fas fa-directions'></i> นำทาง</a>"
// //     "<button class='info-btn' onclick='showNodeDetails(" + String(id) + ")'><i class='fas fa-info-circle'></i> รายละเอียด</button>"
// //     "</div>"
// //     "</div>";
// // }

// // /* ===== WEB ROOT ===== */
// // void handleRoot() {
// //   // นับจำนวนถังที่เต็ม
// //   int fullBins = 0;
// //   int warningBins = 0;
// //   int totalPercent = 0;
  
// //   for (int i = 1; i <= 4; i++) {
// //     totalPercent += node[i].percent;
// //     if (node[i].percent >= 85) fullBins++;
// //     else if (node[i].percent >= 70) warningBins++;
// //   }
  
// //   int avgPercent = totalPercent / 4;
  
// //   String systemStatus = "ปกติ";
// //   String statusColor = "#27ae60";
// //   String statusIcon = "🟢";
  
// //   if (fullBins > 0) {
// //     systemStatus = "มี " + String(fullBins) + " ถังเต็ม";
// //     statusColor = "#ff3838";
// //     statusIcon = "🔴";
// //   } else if (warningBins > 0) {
// //     systemStatus = "มี " + String(warningBins) + " ถังเกือบเต็ม";
// //     statusColor = "#f39c12";
// //     statusIcon = "🟡";
// //   }

// //   String telegramStatus = telegramEnabled ? 
// //     "<span style='color:#27ae60'><i class='fab fa-telegram'></i> เปิดใช้งาน</span>" : 
// //     "<span style='color:#e74c3c'><i class='fab fa-telegram'></i> ปิดใช้งาน</span>";

// //   String html =
// //   "<!DOCTYPE html><html><head>"
// //   "<meta charset='UTF-8'>"
// //   "<meta name='viewport' content='width=device-width, initial-scale=1.0'>"
// //   "<title>ระบบจัดการถังขยะอัจฉริยะ</title>"
// //   "<link rel='stylesheet' href='https://cdnjs.cloudflare.com/ajax/libs/font-awesome/6.0.0/css/all.min.css'>"
// //   "<style>"
// //   "* { margin: 0; padding: 0; box-sizing: border-box; }"
  
// //   "body {"
// //   "  font-family: 'Segoe UI', 'Prompt', sans-serif;"
// //   "  background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);"
// //   "  min-height: 100vh;"
// //   "  padding: 20px;"
// //   "  color: #333;"
// //   "}"
  
// //   ".container {"
// //   "  max-width: 1400px;"
// //   "  margin: 0 auto;"
// //   "}"
  
// //   "/* Header Styles */"
// //   ".header {"
// //   "  background: rgba(255, 255, 255, 0.95);"
// //   "  border-radius: 20px;"
// //   "  padding: 25px;"
// //   "  margin-bottom: 30px;"
// //   "  box-shadow: 0 10px 30px rgba(0, 0, 0, 0.1);"
// //   "  backdrop-filter: blur(10px);"
// //   "}"
  
// //   ".header-content {"
// //   "  display: flex;"
// //   "  justify-content: space-between;"
// //   "  align-items: center;"
// //   "  flex-wrap: wrap;"
// //   "  gap: 20px;"
// //   "}"
  
// //   ".title-section h1 {"
// //   "  color: #2c3e50;"
// //   "  margin-bottom: 10px;"
// //   "  font-size: 28px;"
// //   "}"
  
// //   ".title-section p {"
// //   "  color: #7f8c8d;"
// //   "  font-size: 14px;"
// //   "}"
  
// //   ".stats-section {"
// //   "  display: flex;"
// //   "  gap: 20px;"
// //   "  flex-wrap: wrap;"
// //   "}"
  
// //   ".stat-item {"
// //   "  background: #f8f9fa;"
// //   "  padding: 15px 20px;"
// //   "  border-radius: 12px;"
// //   "  text-align: center;"
// //   "  min-width: 120px;"
// //   "}"
  
// //   ".stat-value {"
// //   "  font-size: 28px;"
// //   "  font-weight: bold;"
// //   "  color: #2c3e50;"
// //   "}"
  
// //   ".stat-label {"
// //   "  font-size: 12px;"
// //   "  color: #7f8c8d;"
// //   "  margin-top: 5px;"
// //   "}"
  
// //   ".system-status {"
// //   "  background: " + String(statusColor) + ";"
// //   "  color: white;"
// //   "  padding: 12px 25px;"
// //   "  border-radius: 12px;"
// //   "  font-weight: bold;"
// //   "  display: flex;"
// //   "  align-items: center;"
// //   "  gap: 10px;"
// //   "}"
  
// //   "/* Controls */"
// //   ".controls-section {"
// //   "  background: rgba(255, 255, 255, 0.95);"
// //   "  border-radius: 20px;"
// //   "  padding: 20px;"
// //   "  margin-bottom: 30px;"
// //   "  box-shadow: 0 10px 30px rgba(0, 0, 0, 0.1);"
// //   "}"
  
// //   ".controls-title {"
// //   "  margin-bottom: 15px;"
// //   "  color: #2c3e50;"
// //   "  font-size: 18px;"
// //   "}"
  
// //   ".controls-grid {"
// //   "  display: grid;"
// //   "  grid-template-columns: repeat(auto-fit, minmax(200px, 1fr));"
// //   "  gap: 15px;"
// //   "}"
  
// //   ".control-btn {"
// //   "  background: #3498db;"
// //   "  color: white;"
// //   "  border: none;"
// //   "  padding: 12px 20px;"
// //   "  border-radius: 10px;"
// //   "  cursor: pointer;"
// //   "  font-size: 14px;"
// //   "  font-weight: 500;"
// //   "  display: flex;"
// //   "  align-items: center;"
// //   "  justify-content: center;"
// //   "  gap: 8px;"
// //   "  transition: all 0.3s;"
// //   "}"
  
// //   ".control-btn:hover {"
// //   "  transform: translateY(-2px);"
// //   "  box-shadow: 0 5px 15px rgba(52, 152, 219, 0.3);"
// //   "}"
  
// //   ".control-btn.danger { background: #ff3838; }"
// //   ".control-btn.danger:hover { box-shadow: 0 5px 15px rgba(255, 56, 56, 0.3); }"
// //   ".control-btn.warning { background: #f39c12; }"
// //   ".control-btn.warning:hover { box-shadow: 0 5px 15px rgba(243, 156, 18, 0.3); }"
// //   ".control-btn.success { background: #27ae60; }"
// //   ".control-btn.success:hover { box-shadow: 0 5px 15px rgba(39, 174, 96, 0.3); }"
// //   ".control-btn.telegram { background: #0088cc; }"
// //   ".control-btn.telegram:hover { box-shadow: 0 5px 15px rgba(0, 136, 204, 0.3); }"
  
// //   "/* Cards Grid */"
// //   ".cards-grid {"
// //   "  display: grid;"
// //   "  grid-template-columns: repeat(auto-fit, minmax(350px, 1fr));"
// //   "  gap: 25px;"
// //   "  margin-bottom: 30px;"
// //   "}"
  
// //   "/* Card Styles */"
// //   ".card {"
// //   "  background: rgba(255, 255, 255, 0.95);"
// //   "  border-radius: 20px;"
// //   "  padding: 25px;"
// //   "  box-shadow: 0 10px 30px rgba(0, 0, 0, 0.1);"
// //   "  transition: all 0.3s;"
// //   "  position: relative;"
// //   "  overflow: hidden;"
// //   "}"
  
// //   ".card:hover {"
// //   "  transform: translateY(-5px);"
// //   "  box-shadow: 0 15px 40px rgba(0, 0, 0, 0.15);"
// //   "}"
  
// //   ".alert-card {"
// //   "  border: 3px solid #ff3838;"
// //   "  animation: pulse 2s infinite;"
// //   "}"
  
// //   ".alert-badge {"
// //   "  position: absolute;"
// //   "  top: 15px;"
// //   "  right: 15px;"
// //   "  background: #ff3838;"
// //   "  color: white;"
// //   "  padding: 8px 15px;"
// //   "  border-radius: 20px;"
// //   "  font-size: 12px;"
// //   "  font-weight: bold;"
// //   "  display: flex;"
// //   "  align-items: center;"
// //   "  gap: 5px;"
// //   "  animation: pulse 1s infinite;"
// //   "  z-index: 1;"
// //   "}"
  
// //   ".telegram-badge {"
// //   "  position: absolute;"
// //   "  top: 15px;"
// //   "  right: 120px;"
// //   "  background: #0088cc;"
// //   "  color: white;"
// //   "  padding: 8px 12px;"
// //   "  border-radius: 20px;"
// //   "  font-size: 11px;"
// //   "  font-weight: bold;"
// //   "  display: flex;"
// //   "  align-items: center;"
// //   "  gap: 5px;"
// //   "  z-index: 1;"
// //   "}"
  
// //   ".telegram-badge.pending {"
// //   "  background: #f39c12;"
// //   "}"
  
// //   ".card-header {"
// //   "  margin-bottom: 20px;"
// //   "}"
  
// //   ".card-header h3 {"
// //   "  color: #2c3e50;"
// //   "  font-size: 20px;"
// //   "  margin-bottom: 5px;"
// //   "  display: flex;"
// //   "  align-items: center;"
// //   "  gap: 10px;"
// //   "}"
  
// //   ".connection-label {"
// //   "  background: #e8f4fc;"
// //   "  color: #3498db;"
// //   "  padding: 4px 10px;"
// //   "  border-radius: 12px;"
// //   "  font-size: 12px;"
// //   "  display: inline-flex;"
// //   "  align-items: center;"
// //   "  gap: 5px;"
// //   "}"
  
// //   ".node-info {"
// //   "  display: flex;"
// //   "  justify-content: space-between;"
// //   "  align-items: center;"
// //   "  margin-bottom: 20px;"
// //   "}"
  
// //   ".node-id {"
// //   "  background: #e8f4fc;"
// //   "  color: #3498db;"
// //   "  padding: 6px 12px;"
// //   "  border-radius: 15px;"
// //   "  font-size: 13px;"
// //   "  font-weight: 500;"
// //   "  display: inline-flex;"
// //   "  align-items: center;"
// //   "  gap: 6px;"
// //   "}"
  
// //   ".status-display {"
// //   "  display: flex;"
// //   "  align-items: center;"
// //   "  gap: 8px;"
// //   "}"
  
// //   ".status-icon { font-size: 18px; }"
// //   ".status-text { font-size: 14px; font-weight: 500; }"
  
// //   "/* Progress Bar */"
// //   ".progress-container {"
// //   "  margin-bottom: 25px;"
// //   "}"
  
// //   ".progress-labels {"
// //   "  display: flex;"
// //   "  justify-content: space-between;"
// //   "  align-items: center;"
// //   "  margin-bottom: 8px;"
// //   "  font-size: 14px;"
// //   "}"
  
// //   ".percent-display {"
// //   "  font-size: 24px;"
// //   "  font-weight: bold;"
// //   "  color: #2c3e50;"
// //   "}"
  
// //   ".progress-bar {"
// //   "  height: 20px;"
// //   "  background: #ecf0f1;"
// //   "  border-radius: 10px;"
// //   "  overflow: hidden;"
// //   "  margin-bottom: 5px;"
// //   "}"
  
// //   ".progress-fill {"
// //   "  height: 100%;"
// //   "  border-radius: 10px;"
// //   "  transition: width 0.5s;"
// //   "}"
  
// //   ".progress-fill.good { background: linear-gradient(90deg, #2ecc71, #27ae60); }"
// //   ".progress-fill.normal { background: linear-gradient(90deg, #3498db, #2980b9); }"
// //   ".progress-fill.warning { background: linear-gradient(90deg, #f39c12, #e67e22); }"
// //   ".progress-fill.alert { background: linear-gradient(90deg, #ff3838, #ff0000); animation: pulse 1s infinite; }"
  
// //   ".progress-markers {"
// //   "  display: flex;"
// //   "  justify-content: space-between;"
// //   "  font-size: 12px;"
// //   "  color: #7f8c8d;"
// //   "}"
  
// //   "/* Card Details */"
// //   ".card-details {"
// //   "  margin-bottom: 20px;"
// //   "}"
  
// //   ".detail-row {"
// //   "  display: flex;"
// //   "  align-items: center;"
// //   "  gap: 10px;"
// //   "  margin-bottom: 10px;"
// //   "  font-size: 14px;"
// //   "}"
  
// //   ".detail-row i {"
// //   "  color: #3498db;"
// //   "  width: 16px;"
// //   "}"
  
// //   ".connection-status {"
// //   "  padding: 3px 10px;"
// //   "  border-radius: 12px;"
// //   "  font-size: 12px;"
// //   "  font-weight: 500;"
// //   "}"
  
// //   ".connection-status.online { background: #d5f4e6; color: #27ae60; }"
// //   ".connection-status.offline { background: #fdeaea; color: #e74c3c; }"
  
// //   "/* Action Buttons */"
// //   ".action-buttons {"
// //   "  display: flex;"
// //   "  gap: 10px;"
// //   "  margin-bottom: 20px;"
// //   "}"
  
// //   ".action-btn {"
// //   "  flex: 1;"
// //   "  padding: 10px;"
// //   "  border: none;"
// //   "  border-radius: 10px;"
// //   "  cursor: pointer;"
// //   "  font-size: 14px;"
// //   "  font-weight: 500;"
// //   "  display: flex;"
// //   "  align-items: center;"
// //   "  justify-content: center;"
// //   "  gap: 8px;"
// //   "  transition: all 0.3s;"
// //   "}"
  
// //   ".reset-btn {"
// //   "  background: #f8f9fa;"
// //   "  color: #3498db;"
// //   "  border: 1px solid #3498db;"
// //   "}"
  
// //   ".reset-btn:hover { background: #e8f4fc; }"
  
// //   ".clear-btn {"
// //   "  background: #27ae60;"
// //   "  color: white;"
// //   "}"
  
// //   ".clear-btn:hover { background: #229954; }"
  
// //   ".telegram-btn {"
// //   "  background: #0088cc;"
// //   "  color: white;"
// //   "}"
  
// //   ".telegram-btn:hover { background: #0077b3; }"
  
// //   "/* Card Footer */"
// //   ".card-footer {"
// //   "  display: flex;"
// //   "  gap: 10px;"
// //   "}"
  
// //   ".map-link, .info-btn {"
// //   "  flex: 1;"
// //   "  text-align: center;"
// //   "  padding: 10px;"
// //   "  border-radius: 10px;"
// //   "  text-decoration: none;"
// //   "  font-size: 14px;"
// //   "  font-weight: 500;"
// //   "  transition: all 0.3s;"
// //   "  display: flex;"
// //   "  align-items: center;"
// //   "  justify-content: center;"
// //   "  gap: 8px;"
// //   "}"
  
// //   ".map-link {"
// //   "  background: #3498db;"
// //   "  color: white;"
// //   "}"
  
// //   ".map-link:hover {"
// //   "  background: #2980b9;"
// //   "  transform: translateY(-2px);"
// //   "}"
  
// //   ".info-btn {"
// //   "  background: #f8f9fa;"
// //   "  color: #7f8c8d;"
// //   "  border: 1px solid #ddd;"
// //   "  cursor: pointer;"
// //   "}"
  
// //   ".info-btn:hover {"
// //   "  background: #e8e8e8;"
// //   "  transform: translateY(-2px);"
// //   "}"
  
// //   "/* Footer */"
// //   ".footer {"
// //   "  text-align: center;"
// //   "  color: white;"
// //   "  margin-top: 40px;"
// //   "  padding: 20px;"
// //   "  font-size: 14px;"
// //   "}"
  
// //   ".footer-info {"
// //   "  display: flex;"
// //   "  justify-content: center;"
// //   "  gap: 30px;"
// //   "  margin-bottom: 10px;"
// //   "  flex-wrap: wrap;"
// //   "}"
  
// //   "/* Notification */"
// //   ".notification {"
// //   "  position: fixed;"
// //   "  top: 20px;"
// //   "  right: 20px;"
// //   "  background: #ff3838;"
// //   "  color: white;"
// //   "  padding: 20px 25px;"
// //   "  border-radius: 15px;"
// //   "  box-shadow: 0 10px 30px rgba(255, 56, 56, 0.3);"
// //   "  z-index: 1000;"
// //   "  animation: slideIn 0.5s, pulse 2s infinite;"
// //   "  max-width: 400px;"
// //   "  display: none;"
// //   "}"
  
// //   ".notification-content {"
// //   "  display: flex;"
// //   "  align-items: center;"
// //   "  gap: 15px;"
// //   "}"
  
// //   ".notification-icon { font-size: 28px; }"
  
// //   ".notification-text h4 {"
// //   "  margin: 0 0 5px 0;"
// //   "  font-size: 16px;"
// //   "}"
  
// //   ".notification-text p {"
// //   "  margin: 0;"
// //   "  font-size: 14px;"
// //   "  opacity: 0.9;"
// //   "}"
  
// //   ".close-notification {"
// //   "  background: none;"
// //   "  border: none;"
// //   "  color: white;"
// //   "  font-size: 20px;"
// //   "  cursor: pointer;"
// //   "  padding: 0;"
// //   "  margin-left: 10px;"
// //   "}"
  
// //   "/* Animations */"
// //   "@keyframes pulse {"
// //   "  0% { box-shadow: 0 0 0 0 rgba(255, 56, 56, 0.7); }"
// //   "  70% { box-shadow: 0 0 0 15px rgba(255, 56, 56, 0); }"
// //   "  100% { box-shadow: 0 0 0 0 rgba(255, 56, 56, 0); }"
// //   "}"
  
// //   "@keyframes slideIn {"
// //   "  from { transform: translateX(100%); opacity: 0; }"
// //   "  to { transform: translateX(0); opacity: 1; }"
// //   "}"
  
// //   "/* Responsive */"
// //   "@media (max-width: 768px) {"
// //   "  .cards-grid { grid-template-columns: 1fr; }"
// //   "  .header-content { flex-direction: column; }"
// //   "  .stats-section { justify-content: center; }"
// //   "  .telegram-badge { display: none; }"
// //   "}"
// //   "</style>"
// //   "</head><body>"
  
// //   "<div class='notification' id='notification'>"
// //   "  <div class='notification-content'>"
// //   "    <div class='notification-icon'>🚨</div>"
// //   "    <div class='notification-text'>"
// //   "      <h4 id='notificationTitle'></h4>"
// //   "      <p id='notificationMessage'></p>"
// //   "    </div>"
// //   "  </div>"
// //   "  <button class='close-notification' onclick='closeNotification()'>&times;</button>"
// //   "</div>"
  
// //   "<div class='container'>"
  
// //   "<div class='header'>"
// //   "<div class='header-content'>"
// //   "<div class='title-section'>"
// //   "<h1><i class='fas fa-trash-alt'></i> ระบบจัดการถังขยะอัจฉริยะ</h1>"
// //   "<p>สถานะการใช้งานเรียลไทม์ • อัพเดทอัตโนมัติ • " + telegramStatus + "</p>"
// //   "</div>"
// //   "<div class='stats-section'>"
// //   "<div class='stat-item'>"
// //   "<div class='stat-value'>" + String(avgPercent) + "%</div>"
// //   "<div class='stat-label'>ระดับขยะเฉลี่ย</div>"
// //   "</div>"
// //   "<div class='stat-item'>"
// //   "<div class='stat-value'>" + String(fullBins) + "</div>"
// //   "<div class='stat-label'>ถังที่เต็มแล้ว</div>"
// //   "</div>"
// //   "<div class='stat-item'>"
// //   "<div class='stat-value'>4</div>"
// //   "<div class='stat-label'>จำนวนถังทั้งหมด</div>"
// //   "</div>"
// //   "<div class='system-status'>"
// //   "<span class='status-icon'>" + statusIcon + "</span>"
// //   "<span>" + systemStatus + "</span>"
// //   "</div>"
// //   "</div>"
// //   "</div>"
// //   "</div>"
  
// //   "<div class='controls-section'>"
// //   "<h3 class='controls-title'><i class='fas fa-cogs'></i> การควบคุมระบบ</h3>"
// //   "<div class='controls-grid'>"
// //   "<button class='control-btn' onclick='toggleSimulator()'>"
// //   "<i class='fas fa-play'></i> เปิด/ปิด Simulator"
// //   "</button>"
// //   "<button class='control-btn warning' onclick='testAlert()'>"
// //   "<i class='fas fa-bell'></i> ทดสอบการแจ้งเตือน"
// //   "</button>"
// //   "<button class='control-btn danger' onclick='testFullAlert()'>"
// //   "<i class='fas fa-exclamation-triangle'></i> ทดสอบถังเต็ม"
// //   "</button>"
// //   "<button class='control-btn telegram' onclick='toggleTelegram()'>"
// //   "<i class='fab fa-telegram'></i> เปิด/ปิด Telegram"
// //   "</button>"
// //   "<button class='control-btn telegram' onclick='testTelegram()'>"
// //   "<i class='fab fa-telegram'></i> ทดสอบ Telegram"
// //   "</button>"
// //   "<button class='control-btn telegram' onclick='sendDailyReport()'>"
// //   "<i class='fas fa-chart-bar'></i> ส่งรายงาน"
// //   "</button>"
// //   "<button class='control-btn success' onclick='clearAllAlerts()'>"
// //   "<i class='fas fa-check-circle'></i> เคลียร์การแจ้งเตือน"
// //   "</button>"
// //   "<button class='control-btn' onclick='refreshData()'>"
// //   "<i class='fas fa-sync-alt'></i> รีเฟรช"
// //   "</button>"
// //   "</div>"
// //   "</div>"
  
// //   "<div class='cards-grid'>";

// //   for (int i = 1; i <= 4; i++) {
// //     html += card(i);
// //   }

// //   html += 
// //     "</div>"
    
// //     "<div class='footer'>"
// //     "<div class='footer-info'>"
// //     "<span><i class='fas fa-wifi'></i> IP: " + WiFi.localIP().toString() + "</span>"
// //     "<span><i class='fas fa-clock'></i> อัพเดทล่าสุด: <span id='updateTime'>0</span> วินาทีที่แล้ว</span>"
// //     "<span><i class='fab fa-telegram'></i> Telegram: " + (telegramEnabled ? "เปิด" : "ปิด") + "</span>"
// //     "</div>"
// //     "<p>ระบบจัดการถังขยะอัจฉริยะ • © 2024 Smart Trash Management System</p>"
// //     "</div>"
    
// //     "</div>"
    
// //     "<script>"
// //     "let lastUpdateTime = 0;"
// //     "let notificationTimeout = null;"
// //     "let alertHistory = [];"
// //     ""
// //     "function showNotification(title, message) {"
// //     "  const notification = document.getElementById('notification');"
// //     "  const titleEl = document.getElementById('notificationTitle');"
// //     "  const messageEl = document.getElementById('notificationMessage');"
// //     "  "
// //     "  titleEl.textContent = title;"
// //     "  messageEl.textContent = message;"
// //     "  notification.style.display = 'block';"
// //     "  "
// //     "  // อัพเดทเสียงเตือน"
// //     "  playNotificationSound();"
// //     "  "
// //     "  // ปิดอัตโนมัติหลังจาก 10 วินาที"
// //     "  if (notificationTimeout) clearTimeout(notificationTimeout);"
// //     "  notificationTimeout = setTimeout(() => {"
// //     "    notification.style.display = 'none';"
// //     "  }, 10000);"
// //     "}"
// //     ""
// //     "function closeNotification() {"
// //     "  document.getElementById('notification').style.display = 'none';"
// //     "  if (notificationTimeout) clearTimeout(notificationTimeout);"
// //     "}"
// //     ""
// //     "function playNotificationSound() {"
// //     "  try {"
// //     "    const audio = new Audio('https://assets.mixkit.co/sfx/preview/mixkit-alarm-digital-clock-beep-989.mp3');"
// //     "    audio.volume = 0.5;"
// //     "    audio.play();"
// //     "  } catch(e) {"
// //     "    console.log('Could not play sound');"
// //     "  }"
// //     "}"
// //     ""
// //     "function updateData() {"
// //     "  fetch('/api')"
// //     "    .then(response => response.json())"
// //     "    .then(data => {"
// //     "      let hasNewAlert = false;"
// //     "      let newAlertNode = null;"
// //     "      let fullBins = 0;"
// //     "      "
// //     "      data.forEach(node => {"
// //     "        const card = document.getElementById('node-card-' + node.id);"
// //     "        if (card) {"
// //     "          // อัพเดทเปอร์เซ็นต์"
// //     "          const percent = node.percent > 100 ? 100 : node.percent;"
// //     "          card.querySelector('.progress-fill').style.width = percent + '%';"
// //     "          card.querySelector('.percent-display').textContent = node.percent + '%';"
// //     "          "
// //     "          // อัพเดทสถานะ"
// //     "          if (node.percent >= 85) {"
// //     "            fullBins++;"
// //     "            card.classList.add('alert-card');"
// //     "            card.querySelector('.progress-fill').className = 'progress-fill alert';"
// //     "            card.querySelector('.status-icon').textContent = '🔴';"
// //     "            card.querySelector('.status-text').textContent = 'เต็มแล้ว!';"
// //     "            "
// //     "            // อัพเดท Telegram badge"
// //     "            let telegramBadge = card.querySelector('.telegram-badge');"
// //     "            if (!telegramBadge) {"
// //     "              telegramBadge = document.createElement('div');"
// //     "              telegramBadge.className = 'telegram-badge' + (node.telegramNotified ? '' : ' pending');"
// //     "              telegramBadge.innerHTML = '<i class=\"fab fa-telegram\"></i> ' + (node.telegramNotified ? 'แจ้งแล้ว' : 'รอแจ้ง');"
// //     "              card.prepend(telegramBadge);"
// //     "            } else {"
// //     "              telegramBadge.className = 'telegram-badge' + (node.telegramNotified ? '' : ' pending');"
// //     "              telegramBadge.innerHTML = '<i class=\"fab fa-telegram\"></i> ' + (node.telegramNotified ? 'แจ้งแล้ว' : 'รอแจ้ง');"
// //     "            }"
// //     "            "
// //     "            // ตรวจสอบว่าเป็น alert ใหม่หรือไม่"
// //     "            if (node.alertTriggered && !alertHistory.includes(node.id + '-' + node.percent)) {"
// //     "              hasNewAlert = true;"
// //     "              newAlertNode = node;"
// //     "              alertHistory.push(node.id + '-' + node.percent);"
// //     "            }"
// //     "          } else {"
// //     "            card.classList.remove('alert-card');"
// //     "            card.querySelector('.status-icon').textContent = node.percent >= 70 ? '🟡' : '🟢';"
// //     "            card.querySelector('.status-text').textContent = node.percent >= 70 ? 'เกือบเต็ม' : (node.percent >= 50 ? 'ปานกลาง' : 'ว่าง');"
// //     "            card.querySelector('.progress-fill').className = 'progress-fill ' + "
// //     "              (node.percent >= 85 ? 'alert' : "
// //     "               node.percent >= 70 ? 'warning' : "
// //     "               node.percent >= 50 ? 'normal' : 'good');"
// //     "            "
// //     "            // ลบ Telegram badge"
// //     "            const telegramBadge = card.querySelector('.telegram-badge');"
// //     "            if (telegramBadge) telegramBadge.remove();"
// //     "          }"
// //     "          "
// //     "          // อัพเดทสถานะออนไลน์"
// //     "          const statusEl = card.querySelector('.connection-status');"
// //     "          statusEl.textContent = node.online ? 'ออนไลน์' : 'ออฟไลน์';"
// //     "          statusEl.className = 'connection-status ' + (node.online ? 'online' : 'offline');"
// //     "          "
// //     "          // อัพเดทเวลา"
// //     "          const secondsAgo = Math.floor((Date.now() - node.lastUpdate) / 1000);"
// //     "          const timeEl = card.querySelector('.detail-row:nth-child(2) span');"
// //     "          if (secondsAgo < 60) {"
// //     "            timeEl.textContent = 'อัพเดท ' + secondsAgo + ' วินาทีที่แล้ว';"
// //     "          } else if (secondsAgo < 3600) {"
// //     "            timeEl.textContent = 'อัพเดท ' + Math.floor(secondsAgo / 60) + ' นาทีที่แล้ว';"
// //     "          } else {"
// //     "            timeEl.textContent = 'อัพเดท ' + Math.floor(secondsAgo / 3600) + ' ชั่วโมงที่แล้ว';"
// //     "          }"
// //     "        }"
// //     "      });"
// //     "      "
// //     "      // อัพเดทสถิติ"
// //     "      document.querySelector('.stat-item:nth-child(1) .stat-value').textContent = "
// //     "        Math.floor(data.reduce((sum, node) => sum + node.percent, 0) / data.length) + '%';"
// //     "      document.querySelector('.stat-item:nth-child(2) .stat-value').textContent = fullBins;"
// //     "      "
// //     "      // อัพเดทสถานะระบบ"
// //     "      const statusEl = document.querySelector('.system-status');"
// //     "      if (fullBins > 0) {"
// //     "        statusEl.style.background = '#ff3838';"
// //     "        statusEl.innerHTML = '<span class=\"status-icon\">🔴</span><span>มี ' + fullBins + ' ถังเต็ม</span>';"
// //     "      } else if (data.some(n => n.percent >= 70)) {"
// //     "        statusEl.style.background = '#f39c12';"
// //     "        statusEl.innerHTML = '<span class=\"status-icon\">🟡</span><span>มีถังเกือบเต็ม</span>';"
// //     "      } else {"
// //     "        statusEl.style.background = '#27ae60';"
// //     "        statusEl.innerHTML = '<span class=\"status-icon\">🟢</span><span>ระบบปกติ</span>';"
// //     "      }"
// //     "      "
// //     "      // แสดงการแจ้งเตือนถ้ามี alert ใหม่"
// //     "      if (hasNewAlert && newAlertNode) {"
// //     "        setTimeout(() => {"
// //     "          showNotification("
// //     "            '🚨 ถังขยะเต็มแล้ว!',"
// //     "            'ถังขยะที่ ' + newAlertNode.location + ' เต็มแล้ว ' + newAlertNode.percent + '% โปรดรีบดำเนินการเก็บขยะ'"
// //     "          );"
// //     "        }, 500);"
// //     "      }"
// //     "      "
// //     "      // อัพเดทเวลาล่าสุด"
// //     "      lastUpdateTime = Date.now();"
// //     "      document.getElementById('updateTime').textContent = '0';"
// //     "    })"
// //     "    .catch(error => console.error('Error:', error));"
// //     "}"
// //     ""
// //     "function toggleSimulator() {"
// //     "  fetch('/simulate')"
// //     "    .then(response => response.text())"
// //     "    .then(text => {"
// //     "      alert('สถานะ Simulator: ' + text);"
// //     "      updateData();"
// //     "    });"
// //     "}"
// //     ""
// //     "function testAlert() {"
// //     "  const randomNode = Math.floor(Math.random() * 4) + 1;"
// //     "  const testPercent = 92;"
// //     "  "
// //     "  fetch('/update?id=' + randomNode + '&percent=' + testPercent)"
// //     "    .then(() => {"
// //     "      showNotification('🔔 ทดสอบการแจ้งเตือน', 'กำลังทดสอบการแจ้งเตือนสำหรับ Node ' + randomNode);"
// //     "      setTimeout(updateData, 1000);"
// //     "    });"
// //     "}"
// //     ""
// //     "function testFullAlert() {"
// //     "  showNotification("
// //     "    '🚨 ทดสอบ: ถังขยะเต็มแล้ว!',"
// //     "    'ถังขยะที่ โรงยิม 1 เต็มแล้ว 95% โปรดรีบดำเนินการเก็บขยะ'"
// //     "  );"
// //     "}"
// //     ""
// //     "function toggleTelegram() {"
// //     "  fetch('/telegramtoggle')"
// //     "    .then(response => response.text())"
// //     "    .then(text => {"
// //     "      alert('สถานะ Telegram: ' + text);"
// //     "      updateData();"
// //     "    });"
// //     "}"
// //     ""
// //     "function testTelegram() {"
// //     "  fetch('/telegramtest')"
// //     "    .then(response => response.text())"
// //     "    .then(text => {"
// //     "      alert('Telegram: ' + text);"
// //     "    });"
// //     "}"
// //     ""
// //     "function sendDailyReport() {"
// //     "  fetch('/telegramreport')"
// //     "    .then(response => response.text())"
// //     "    .then(text => {"
// //     "      alert('Telegram Report: ' + text);"
// //     "    });"
// //     "}"
// //     ""
// //     "function sendTelegramAlert(nodeId) {"
// //     "  if (confirm('ส่งแจ้งเตือนผ่าน Telegram สำหรับถังขยะหมายเลข ' + nodeId + ' ใช่หรือไม่?')) {"
// //     "    fetch('/update?id=' + nodeId + '&percent=' + document.querySelector('#node-card-' + nodeId + ' .percent-display').textContent.replace('%', ''))"
// //     "      .then(() => {"
// //     "        showNotification('📱 ส่งแจ้งเตือน Telegram', 'ส่งแจ้งเตือนสำหรับถังขยะหมายเลข ' + nodeId + ' แล้ว');"
// //     "        setTimeout(updateData, 1000);"
// //     "      });"
// //     "  }"
// //     "}"
// //     ""
// //     "function clearAllAlerts() {"
// //     "  if (confirm('คุณต้องการเคลียร์การแจ้งเตือนทั้งหมดใช่หรือไม่?')) {"
// //     "    fetch('/clearalerts')"
// //     "      .then(() => {"
// //     "        showNotification('✅ เคลียร์การแจ้งเตือน', 'เคลียร์การแจ้งเตือนทั้งหมดแล้ว');"
// //     "        alertHistory = [];"
// //     "        updateData();"
// //     "      });"
// //     "  }"
// //     "}"
// //     ""
// //     "function resetNode(nodeId) {"
// //     "  if (confirm('คุณต้องการรีเซ็ตถังขยะหมายเลข ' + nodeId + ' ใช่หรือไม่?')) {"
// //     "    fetch('/resetnode?id=' + nodeId)"
// //     "      .then(() => {"
// //     "        showNotification('🔄 รีเซ็ตถังขยะ', 'รีเซ็ตถังขยะหมายเลข ' + nodeId + ' แล้ว');"
// //     "        updateData();"
// //     "      });"
// //     "  }"
// //     "}"
// //     ""
// //     "function clearNodeAlert(nodeId) {"
// //     "  if (confirm('ยืนยันว่าจัดการถังขยะหมายเลข ' + nodeId + ' แล้วใช่หรือไม่?')) {"
// //     "    fetch('/update?id=' + nodeId + '&percent=30')"
// //     "      .then(() => {"
// //     "        showNotification('✅ จัดการถังขยะแล้ว', 'บันทึกการจัดการถังขยะหมายเลข ' + nodeId + ' แล้ว');"
// //     "        updateData();"
// //     "      });"
// //     "  }"
// //     "}"
// //     ""
// //     "function showNodeDetails(nodeId) {"
// //     "  alert('รายละเอียดถังขยะหมายเลข ' + nodeId + '\\n' +"
// //     "        'สถานที่: ' + document.querySelector('#node-card-' + nodeId + ' h3').textContent + '\\n' +"
// //     "        'ระดับขยะ: ' + document.querySelector('#node-card-' + nodeId + ' .percent-display').textContent + '\\n' +"
// //     "        'สถานะ: ' + document.querySelector('#node-card-' + nodeId + ' .status-text').textContent);"
// //     "}"
// //     ""
// //     "function refreshData() {"
// //     "  updateData();"
// //     "  showNotification('🔄 รีเฟรชข้อมูล', 'กำลังอัพเดทข้อมูลล่าสุด...');"
// //     "}"
// //     ""
// //     "// อัพเดทข้อมูลทุก 2 วินาที"
// //     "setInterval(updateData, 2000);"
// //     ""
// //     "// อัพเดทเวลาที่แล้วทุก 1 วินาที"
// //     "setInterval(() => {"
// //     "  if (lastUpdateTime > 0) {"
// //     "    const seconds = Math.floor((Date.now() - lastUpdateTime) / 1000);"
// //     "    document.getElementById('updateTime').textContent = seconds;"
// //     "  }"
// //     "}, 1000);"
// //     ""
// //     "// โหลดข้อมูลครั้งแรก"
// //     "window.onload = function() {"
// //     "  updateData();"
// //     "  showNotification('🚀 ระบบพร้อมใช้งาน', 'ระบบจัดการถังขยะอัจฉริยะเริ่มทำงานแล้ว');"
// //     "}"
// //     ""
// //     "// ปิด notification เมื่อคลิกที่พื้นหลัง"
// //     "document.addEventListener('click', function(event) {"
// //     "  const notification = document.getElementById('notification');"
// //     "  if (event.target === notification) {"
// //     "    closeNotification();"
// //     "  }"
// //     "});"
// //     "</script>"
// //     "</body></html>";
    
// //   server.send(200, "text/html", html);
// // }

// // /* ===== SIMULATOR ===== */
// // void simulateSensorData() {
// //   static unsigned long lastSimulation = 0;
  
// //   if (!simulatorEnabled || (millis() - lastSimulation < 5000)) {
// //     return;
// //   }
  
// //   for (int i = 2; i <= 4; i++) {
// //     if (millis() - node[i].lastUpdate > 30000) {
// //       int randomPercent = random(10, 90);
// //       node[i].percent = randomPercent;
// //       node[i].lastUpdate = millis() - random(1000, 10000);
      
// //       if (randomPercent >= 85 && !node[i].alertTriggered) {
// //         node[i].alertTriggered = true;
// //         node[i].alertActive = true;
// //         node[i].lastAlertTime = millis();
// //         node[i].telegramNotified = false;
// //       }
      
// //       Serial.print("🎲 Simulated Node ");
// //       Serial.print(i);
// //       Serial.print(": ");
// //       Serial.print(randomPercent);
// //       Serial.println("%");
// //     }
// //   }
  
// //   lastSimulation = millis();
// // }

// // /* ===== SETUP ===== */
// // void setup() {
// //   Serial.begin(115200);
// //   delay(1000);
  
// //   Serial.println("\n================================================");
// //   Serial.println("        ระบบจัดการถังขยะอัจฉริยะ");
// //   Serial.println("================================================");
// //   Serial.println("📍 สถานที่: โรงยิม 1");
// //   Serial.println("📡 โหมด: Node 1 - Web Server");
// //   Serial.println("📱 Telegram Bot: Enabled");
// //   Serial.println("================================================\n");
  
// //   pinMode(TRIG_PIN, OUTPUT);
// //   pinMode(ECHO_PIN, INPUT);
// //   digitalWrite(TRIG_PIN, LOW);
  
// //   // เชื่อมต่อ WiFi
// //   WiFi.mode(WIFI_STA);
// //   WiFi.begin(ssid, password);
  
// //   Serial.print("กำลังเชื่อมต่อ WiFi");
// //   int attempts = 0;
// //   while (WiFi.status() != WL_CONNECTED && attempts < 30) {
// //     delay(500);
// //     Serial.print(".");
// //     attempts++;
// //   }
  
// //   if (WiFi.status() == WL_CONNECTED) {
// //     Serial.println("\n✅ เชื่อมต่อ WiFi สำเร็จ!");
// //     Serial.print("📱 ที่อยู่ IP: ");
// //     Serial.println(WiFi.localIP());
// //   } else {
// //     Serial.println("\n❌ การเชื่อมต่อ WiFi ล้มเหลว");
// //   }
  
// //   // ตั้งค่าข้อมูลเริ่มต้น
// //   randomSeed(analogRead(0));
  
// //   for (int i = 1; i <= 4; i++) {
// //     node[i].sender = i;
// //     node[i].percent = 0;
// //     node[i].lastUpdate = millis() - 60000;
// //     node[i].alertActive = false;
// //     node[i].alertTriggered = false;
// //     node[i].telegramNotified = false;
// //     node[i].lastAlertTime = 0;
// //   }
  
// //   // ข้อมูลตำแหน่ง
// //   node[1].latitude = 16.199183;
// //   node[1].longitude = 103.273303;
// //   strcpy(node[1].location, "โรงยิม 1");
  
// //   node[2].latitude = 16.198365;
// //   node[2].longitude = 103.273233;
// //   strcpy(node[2].location, "สนาม 3");
  
// //   node[3].latitude = 16.199800;
// //   node[3].longitude = 103.274200;
// //   strcpy(node[3].location, "โรงอาหาร");
  
// //   node[4].latitude = 16.200100;
// //   node[4].longitude = 103.274600;
// //   strcpy(node[4].location, "สนามกีฬา");
  
// //   // ตั้งค่าเว็บเซิร์ฟเวอร์
// //   server.on("/", handleRoot);
// //   server.on("/api", handleAPI);
// //   server.on("/update", handleUpdate);
// //   server.on("/simulate", handleSimulate);
// //   server.on("/clearalerts", handleClearAlerts);
// //   server.on("/resetnode", handleResetNode);
// //   server.on("/telegramtoggle", handleTelegramToggle);
// //   server.on("/telegramtest", handleTelegramTest);
// //   server.on("/telegramreport", handleTelegramReport);
// //   server.begin();
  
// //   Serial.println("\n✅ เว็บเซิร์ฟเวอร์เริ่มทำงานแล้ว");
// //   Serial.println("🌐 เปิดเบราว์เซอร์ที่: http://" + WiFi.localIP().toString());
// //   Serial.println("\n🚨 ระบบแจ้งเตือน: พร้อมใช้งาน");
// //   Serial.println("📊 แจ้งเตือนเมื่อขยะเกิน 85%");
// //   Serial.println("📱 Telegram Bot: " + String(telegramEnabled ? "เปิดใช้งาน" : "ปิดใช้งาน"));
  
// //   // ส่งข้อความทดสอบไปยัง Telegram ถ้าเปิดใช้งาน
// //   if (telegramEnabled && strlen(TELEGRAM_BOT_TOKEN) > 10 && strlen(TELEGRAM_CHAT_ID) > 5) {
// //     delay(2000);
// //     String startupMessage = "🚀 <b>ระบบจัดการถังขยะอัจฉริยะเริ่มทำงานแล้ว!</b>\n\n";
// //     startupMessage += "🌐 <b>IP Address:</b> " + WiFi.localIP().toString() + "\n";
// //     startupMessage += "📍 <b>สถานที่:</b> โรงยิม 1\n";
// //     startupMessage += "⏰ <b>เวลาเริ่มระบบ:</b> " + getCurrentTime() + "\n\n";
// //     startupMessage += "✅ <i>ระบบพร้อมรับการแจ้งเตือนเมื่อถังขยะเต็ม</i>";
// //     sendTelegramMessage(startupMessage);
// //   }
// // }

// // /* ===== LOOP ===== */
// // void loop() {
// //   server.handleClient();
  
// //   static unsigned long lastSensorUpdate = 0;
// //   static unsigned long lastStatus = 0;
  
// //   // อ่านเซนเซอร์ Node 1 ทุก 2 วินาที
// //   if (millis() - lastSensorUpdate >= 2000) {
// //     long distance = readDistance();
// //     int percent = map(distance, BIN_HEIGHT, 5, 0, 100);
// //     percent = constrain(percent, 0, 100);
    
// //     // ตั้งค่า alert ถ้าเกิน 85%
// //     if (percent >= 85 && !node[1].alertTriggered) {
// //       node[1].alertTriggered = true;
// //       node[1].alertActive = true;
// //       node[1].lastAlertTime = millis();
// //       node[1].telegramNotified = false;  // ตั้งค่าให้ส่ง Telegram
      
// //       // ส่งแจ้งเตือน Telegram
// //       if (telegramEnabled) {
// //         sendTrashAlert(1);
// //       }
// //     } else if (percent < 70 && node[1].alertActive) {
// //       bool wasAlerted = node[1].alertActive;
// //       node[1].alertActive = false;
// //       node[1].alertTriggered = false;
// //       node[1].telegramNotified = false;
      
// //       // ส่งแจ้งเตือนการเคลียร์ถ้าถังเคยเต็มมาก่อน
// //       if (wasAlerted && telegramEnabled && node[1].percent >= 85) {
// //         sendTrashCleared(1);
// //       }
// //     }
    
// //     node[1].percent = percent;
// //     node[1].lastUpdate = millis();
    
// //     if (millis() - lastSensorUpdate >= 10000) { // แสดงทุก 10 วินาที
// //       Serial.print("📊 Node 1: ");
// //       Serial.print(distance);
// //       Serial.print("cm = ");
// //       Serial.print(percent);
// //       Serial.println("%");
// //     }
    
// //     lastSensorUpdate = millis();
// //   }
  
// //   // Simulate data ถ้าต้องการ
// //   simulateSensorData();
  
// //   // ตรวจสอบและส่งการแจ้งเตือน
// //   checkAndSendAlerts();
  
// //   // แสดงสถานะทุก 15 วินาที
// //   if (millis() - lastStatus >= 15000) {
// //     int alertCount = 0;
// //     Serial.println("\n📡 สถานะระบบ:");
// //     Serial.println("IP: " + WiFi.localIP().toString());
// //     Serial.println("Telegram: " + String(telegramEnabled ? "Enabled" : "Disabled"));
    
// //     for (int i = 1; i <= 4; i++) {
// //       if (node[i].percent >= 85) alertCount++;
// //       Serial.printf("ถัง %d (%s): %d%% %s %s\n", 
// //         i, node[i].location, node[i].percent,
// //         node[i].percent >= 85 ? "🚨" : "",
// //         node[i].telegramNotified ? "📱" : "");
// //     }
    
// //     if (alertCount > 0) {
// //       Serial.printf("⚠️  แจ้งเตือน: มี %d ถังที่เต็มแล้ว!\n", alertCount);
// //     }
    
// //     lastStatus = millis();
// //   }
  
// //   delay(10);
// // }
// #include <WiFi.h>
// #include <WebServer.h>
// #include <esp_now.h>
// #include <esp_wifi.h>
// #include <HTTPClient.h>
// #include <ArduinoJson.h>

// /* ===== SENSOR ===== */
// #define TRIG_PIN 5
// #define ECHO_PIN 18
// #define BIN_HEIGHT 95

// /* ===== WIFI ===== */
// const char* ssid = "iPhone13";
// const char* password = "09090909";

// /* ===== TELEGRAM ===== */
// const char* TELEGRAM_BOT_TOKEN = "YOUR_BOT_TOKEN_HERE";  // เปลี่ยนเป็น Token ของคุณ
// const char* TELEGRAM_CHAT_ID = "YOUR_CHAT_ID_HERE";      // เปลี่ยนเป็น Chat ID ของคุณ

// /* ===== WEB ===== */
// WebServer server(80);

// /* ===== STRUCT ===== */
// typedef struct {
//   uint8_t sender;
//   uint8_t percent;
//   float latitude;
//   float longitude;
//   char location[32];
//   unsigned long lastUpdate;
//   bool alertActive;
//   unsigned long lastAlertTime;
//   bool alertTriggered;
//   bool telegramNotified;  // เพิ่มฟิลด์สำหรับติดตามว่าแจ้ง Telegram แล้วหรือยัง
// } TrashData;

// /* ===== GLOBAL VARIABLES ===== */
// TrashData node[5];
// bool simulatorEnabled = false;
// bool globalAlertActive = false;
// unsigned long lastNotificationTime = 0;
// bool telegramEnabled = true;  // เปิด/ปิดการแจ้งเตือน Telegram

// /* ===== SENSOR FUNCTION ===== */
// long readDistance() {
//   digitalWrite(TRIG_PIN, LOW);
//   delayMicroseconds(2);
//   digitalWrite(TRIG_PIN, HIGH);
//   delayMicroseconds(10);
//   digitalWrite(TRIG_PIN, LOW);

//   long d = pulseIn(ECHO_PIN, HIGH, 30000);
//   if (d == 0) return BIN_HEIGHT;
//   return d * 0.034 / 2;
// }

// /* ===== TELEGRAM FUNCTIONS ===== */
// void sendTelegramMessage(String message) {
//   if (!telegramEnabled || WiFi.status() != WL_CONNECTED) {
//     return;
//   }

//   HTTPClient http;
//   String url = "https://api.telegram.org/bot" + String(TELEGRAM_BOT_TOKEN) + "/sendMessage";
  
//   http.begin(url);
//   http.addHeader("Content-Type", "application/json");
  
//   // Escape special characters for JSON
//   message.replace("\"", "\\\"");
//   message.replace("\n", "\\n");
  
//   String json = "{\"chat_id\":\"" + String(TELEGRAM_CHAT_ID) + "\",\"text\":\"" + message + "\",\"parse_mode\":\"HTML\"}";
  
//   int httpCode = http.POST(json);
  
//   if (httpCode == 200) {
//     Serial.println("✅ Telegram: Message sent successfully");
//   } else {
//     Serial.print("❌ Telegram: Failed to send message, code: ");
//     Serial.println(httpCode);
//   }
  
//   http.end();
// }

// void sendTrashAlert(int nodeId) {
//   if (!node[nodeId].telegramNotified) {
//     String message = "";
//     message += "🚨 <b>ถังขยะเต็มแล้ว!</b>\n\n";
//     message += "📍 <b>สถานที่:</b> " + String(node[nodeId].location) + "\n";
//     message += "📊 <b>ระดับขยะ:</b> " + String(node[nodeId].percent) + "%\n";
//     message += "🆔 <b>หมายเลขถัง:</b> " + String(nodeId) + "\n";
//     message += "🗺️ <b>พิกัด GPS:</b>\n";
//     message += "   " + String(node[nodeId].latitude, 6) + ", " + String(node[nodeId].longitude, 6) + "\n";
//     message += "🔗 <b>Google Maps:</b>\n";
//     message += "   https://maps.google.com/?q=" + String(node[nodeId].latitude, 6) + "," + String(node[nodeId].longitude, 6) + "\n\n";
//     message += "⏰ <b>เวลา:</b> " + getCurrentTime() + "\n\n";
//     message += "⚠️ <i>โปรดรีบดำเนินการเก็บขยะจากจุดนี้</i>";
    
//     sendTelegramMessage(message);
//     node[nodeId].telegramNotified = true;
//     Serial.println("📱 Telegram alert sent for Node " + String(nodeId));
//   }
// }

// void sendTrashCleared(int nodeId) {
//   String message = "";
//   message += "✅ <b>จัดการถังขยะแล้ว</b>\n\n";
//   message += "📍 <b>สถานที่:</b> " + String(node[nodeId].location) + "\n";
//   message += "📊 <b>ระดับขยะใหม่:</b> " + String(node[nodeId].percent) + "%\n";
//   message += "🆔 <b>หมายเลขถัง:</b> " + String(nodeId) + "\n";
//   message += "⏰ <b>เวลา:</b> " + getCurrentTime();
  
//   sendTelegramMessage(message);
//   Serial.println("📱 Telegram cleared notification sent for Node " + String(nodeId));
// }

// void sendDailyReport() {
//   int fullBins = 0;
//   int warningBins = 0;
//   int normalBins = 0;
//   int totalPercent = 0;
  
//   for (int i = 1; i <= 4; i++) {
//     totalPercent += node[i].percent;
//     if (node[i].percent >= 85) fullBins++;
//     else if (node[i].percent >= 70) warningBins++;
//     else normalBins++;
//   }
  
//   String message = "";
//   message += "📊 <b>รายงานประจำวัน - ถังขยะอัจฉริยะ</b>\n\n";
//   message += "📈 <b>สถิติถังขยะ:</b>\n";
//   message += "   🔴 เต็มแล้ว: " + String(fullBins) + " ถัง\n";
//   message += "   🟡 เกือบเต็ม: " + String(warningBins) + " ถัง\n";
//   message += "   🟢 ปกติ: " + String(normalBins) + " ถัง\n\n";
  
//   message += "📋 <b>รายละเอียดถังขยะ:</b>\n";
//   for (int i = 1; i <= 4; i++) {
//     String status = "🟢";
//     if (node[i].percent >= 85) status = "🔴";
//     else if (node[i].percent >= 70) status = "🟡";
    
//     message += "   " + status + " ถัง " + String(i) + " (" + String(node[i].location) + "): " + String(node[i].percent) + "%\n";
//   }
  
//   message += "\n⏰ <b>เวลา:</b> " + getCurrentTime() + "\n";
//   message += "🌐 <b>Dashboard:</b> http://" + WiFi.localIP().toString();
  
//   sendTelegramMessage(message);
//   Serial.println("📱 Daily report sent to Telegram");
// }

// String getCurrentTime() {
//   unsigned long seconds = millis() / 1000;
//   unsigned long minutes = seconds / 60;
//   unsigned long hours = minutes / 60;
//   unsigned long days = hours / 24;
  
//   hours = hours % 24;
//   minutes = minutes % 60;
//   seconds = seconds % 60;
  
//   char timeStr[20];
//   sprintf(timeStr, "%02lu:%02lu:%02lu", hours, minutes, seconds);
//   return String(timeStr);
// }

// /* ===== HTTP API ENDPOINTS ===== */
// void handleUpdate() {
//   if (server.hasArg("id") && server.hasArg("percent")) {
//     int id = server.arg("id").toInt();
//     int percent = server.arg("percent").toInt();
    
//     if (id >= 1 && id <= 4) {
//       bool wasFull = node[id].percent >= 85;
//       node[id].percent = constrain(percent, 0, 100);
//       node[id].sender = id;
//       node[id].lastUpdate = millis();
      
//       if (server.hasArg("lat") && server.hasArg("lng")) {
//         node[id].latitude = server.arg("lat").toFloat();
//         node[id].longitude = server.arg("lng").toFloat();
//       }
      
//       if (server.hasArg("location")) {
//         String loc = server.arg("location");
//         loc.toCharArray(node[id].location, 32);
//       }
      
//       // ตั้งค่า alert ถ้าเกิน 85%
//       if (percent >= 85 && !node[id].alertTriggered) {
//         node[id].alertTriggered = true;
//         node[id].alertActive = true;
//         node[id].lastAlertTime = millis();
//         node[id].telegramNotified = false;  // รีเซ็ตสถานะการแจ้งเตือน Telegram
        
//         // ส่งแจ้งเตือน Telegram
//         if (telegramEnabled) {
//           sendTrashAlert(id);
//         }
//       } else if (percent < 70 && node[id].alertActive) {
//         // เคลียร์การแจ้งเตือน
//         bool wasAlerted = node[id].alertActive;
//         node[id].alertActive = false;
//         node[id].alertTriggered = false;
//         node[id].telegramNotified = false;
        
//         // ส่งแจ้งเตือนการเคลียร์ถ้าถังเคยเต็มมาก่อน
//         if (wasAlerted && telegramEnabled && wasFull) {
//           sendTrashCleared(id);
//         }
//       }
      
//       Serial.print("✅ Updated Node ");
//       Serial.print(id);
//       Serial.print(" to ");
//       Serial.print(percent);
//       Serial.println("%");
      
//       server.send(200, "application/json", "{\"status\":\"ok\",\"node\":" + String(id) + ",\"percent\":" + String(percent) + "}");
//       return;
//     }
//   }
//   server.send(400, "application/json", "{\"status\":\"error\",\"message\":\"Bad request\"}");
// }

// void handleAPI() {
//   String json = "[";
//   for (int i = 1; i <= 4; i++) {
//     if (i > 1) json += ",";
//     json += "{";
//     json += "\"id\":" + String(i) + ",";
//     json += "\"percent\":" + String(node[i].percent) + ",";
//     json += "\"latitude\":" + String(node[i].latitude, 6) + ",";
//     json += "\"longitude\":" + String(node[i].longitude, 6) + ",";
//     json += "\"location\":\"" + String(node[i].location) + "\",";
//     json += "\"online\":" + String((millis() - node[i].lastUpdate) < 10000 ? "true" : "false") + ",";
//     json += "\"alertActive\":" + String(node[i].alertActive ? "true" : "false") + ",";
//     json += "\"alertTriggered\":" + String(node[i].alertTriggered ? "true" : "false") + ",";
//     json += "\"telegramNotified\":" + String(node[i].telegramNotified ? "true" : "false") + ",";
//     json += "\"lastUpdate\":" + String(node[i].lastUpdate);
//     json += "}";
//   }
//   json += "]";
  
//   server.send(200, "application/json", json);
// }

// void handleSimulate() {
//   simulatorEnabled = !simulatorEnabled;
//   String message = simulatorEnabled ? "Simulator ENABLED" : "Simulator DISABLED";
//   server.send(200, "text/plain", message);
//   Serial.println("🔧 " + message);
// }

// void handleClearAlerts() {
//   for (int i = 1; i <= 4; i++) {
//     node[i].alertActive = false;
//     node[i].alertTriggered = false;
//     node[i].telegramNotified = false;
//   }
//   globalAlertActive = false;
//   server.send(200, "text/plain", "Alerts cleared");
//   Serial.println("🔔 All alerts cleared");
// }

// void handleResetNode() {
//   if (server.hasArg("id")) {
//     int id = server.arg("id").toInt();
//     if (id >= 1 && id <= 4) {
//       bool wasFull = node[id].percent >= 85;
//       node[id].percent = 0;
//       node[id].alertActive = false;
//       node[id].alertTriggered = false;
//       node[id].telegramNotified = false;
//       node[id].lastUpdate = millis();
      
//       // ส่งแจ้งเตือนการเคลียร์ถ้าถังเคยเต็ม
//       if (wasFull && telegramEnabled) {
//         sendTrashCleared(id);
//       }
      
//       server.send(200, "application/json", "{\"status\":\"ok\",\"message\":\"Node " + String(id) + " reset\"}");
//       Serial.println("🔄 Node " + String(id) + " reset");
//       return;
//     }
//   }
//   server.send(400, "application/json", "{\"status\":\"error\",\"message\":\"Bad request\"}");
// }

// void handleTelegramToggle() {
//   telegramEnabled = !telegramEnabled;
//   String message = telegramEnabled ? "Telegram notifications ENABLED" : "Telegram notifications DISABLED";
//   server.send(200, "text/plain", message);
//   Serial.println("📱 " + message);
// }

// void handleTelegramTest() {
//   String message = "🔔 <b>ทดสอบการแจ้งเตือน Telegram</b>\n\n";
//   message += "ระบบแจ้งเตือนถังขยะอัจฉริยะทำงานปกติ!\n";
//   message += "🌐 IP: " + WiFi.localIP().toString() + "\n";
//   message += "⏰ เวลา: " + getCurrentTime() + "\n\n";
//   message += "✅ <i>ระบบพร้อมรับการแจ้งเตือนเมื่อถังขยะเต็ม</i>";
  
//   sendTelegramMessage(message);
//   server.send(200, "text/plain", "Telegram test message sent");
//   Serial.println("📱 Telegram test message sent");
// }

// void handleTelegramReport() {
//   sendDailyReport();
//   server.send(200, "text/plain", "Daily report sent to Telegram");
// }

// /* ===== CHECK AND SEND ALERTS ===== */
// void checkAndSendAlerts() {
//   static unsigned long lastAlertCheck = 0;
//   static unsigned long lastDailyReport = 0;
  
//   if (millis() - lastAlertCheck < 5000) {
//     return;
//   }
  
//   globalAlertActive = false;
  
//   for (int i = 1; i <= 4; i++) {
//     if (node[i].percent >= 85 && !node[i].alertTriggered) {
//       node[i].alertActive = true;
//       node[i].alertTriggered = true;
//       node[i].lastAlertTime = millis();
//       node[i].telegramNotified = false;  // ตั้งค่าให้ส่ง Telegram
//       globalAlertActive = true;
      
//       Serial.print("🚨 ALERT: Node ");
//       Serial.print(i);
//       Serial.print(" (");
//       Serial.print(node[i].location);
//       Serial.print(") is ");
//       Serial.print(node[i].percent);
//       Serial.println("% FULL!");
      
//       // ส่งแจ้งเตือน Telegram
//       if (telegramEnabled) {
//         sendTrashAlert(i);
//       }
      
//       lastNotificationTime = millis();
//     } else if (node[i].percent < 70 && node[i].alertActive) {
//       node[i].alertActive = false;
//       node[i].alertTriggered = false;
//       node[i].telegramNotified = false;
//       Serial.print("✅ Alert cleared for Node ");
//       Serial.println(i);
//     }
//   }
  
//   // ส่งรายงานประจำวันทุก 24 ชั่วโมง
//   if (millis() - lastDailyReport >= 86400000) { // 24 ชั่วโมง
//     if (telegramEnabled) {
//       sendDailyReport();
//     }
//     lastDailyReport = millis();
//   }
  
//   lastAlertCheck = millis();
// }

// /* ===== HELPER FUNCTIONS ===== */
// String repeatString(const char* str, int n) {
//   String result = "";
//   for (int i = 0; i < n; i++) {
//     result += str;
//   }
//   return result;
// }

// /* ===== WEB CARD ===== */
// String card(int id) {
//   bool online = (millis() - node[id].lastUpdate) < 10000;
//   unsigned long secondsAgo = (millis() - node[id].lastUpdate) / 1000;
  
//   String mapLink = "https://www.google.com/maps?q=" +
//                    String(node[id].latitude, 6) + "," +
//                    String(node[id].longitude, 6);

//   int displayPercent = node[id].percent;

//   String colorClass = "normal";
//   String alertBadge = "";
//   String statusIcon = "🟢";
//   String statusText = "ปกติ";
//   String telegramBadge = "";
  
//   if (node[id].percent >= 85) {
//     colorClass = "alert";
//     alertBadge = "<div class='alert-badge'><i class='fas fa-exclamation-triangle'></i> เต็มแล้ว!</div>";
//     statusIcon = "🔴";
//     statusText = "เต็มแล้ว!";
//     if (node[id].telegramNotified) {
//       telegramBadge = "<div class='telegram-badge'><i class='fab fa-telegram'></i> แจ้งแล้ว</div>";
//     } else {
//       telegramBadge = "<div class='telegram-badge pending'><i class='fab fa-telegram'></i> รอแจ้ง</div>";
//     }
//   } else if (displayPercent >= 70) {
//     colorClass = "warning";
//     statusIcon = "🟡";
//     statusText = "เกือบเต็ม";
//   } else if (displayPercent >= 50) {
//     colorClass = "normal";
//     statusIcon = "🟢";
//     statusText = "ปานกลาง";
//   } else {
//     colorClass = "good";
//     statusIcon = "🟢";
//     statusText = "ว่าง";
//   }

//   String lastUpdate = "";
//   if (secondsAgo < 60) {
//     lastUpdate = "อัพเดท " + String(secondsAgo) + " วินาทีที่แล้ว";
//   } else if (secondsAgo < 3600) {
//     lastUpdate = "อัพเดท " + String(secondsAgo / 60) + " นาทีที่แล้ว";
//   } else {
//     lastUpdate = "อัพเดท " + String(secondsAgo / 3600) + " ชั่วโมงที่แล้ว";
//   }

//   String connectionInfo = "";
//   if (id == 1) connectionInfo = "<small class='connection-label'><i class='fas fa-microchip'></i> เซ็นเซอร์ในตัว</small>";
//   else if (id == 2) connectionInfo = "<small class='connection-label'><i class='fas fa-wifi'></i> WiFi HTTP</small>";

//   String actionButtons = "";
//   if (node[id].percent >= 85) {
//     actionButtons = 
//       "<div class='action-buttons'>"
//       "<button class='action-btn reset-btn' onclick='resetNode(" + String(id) + ")'><i class='fas fa-redo'></i> รีเซ็ต</button>"
//       "<button class='action-btn clear-btn' onclick='clearNodeAlert(" + String(id) + ")'><i class='fas fa-check'></i> จัดการแล้ว</button>"
//       "<button class='action-btn telegram-btn' onclick='sendTelegramAlert(" + String(id) + ")'><i class='fab fa-telegram'></i> ส่งแจ้งเตือน</button>"
//       "</div>";
//   }

//   return
//     "<div class='card " + String(node[id].alertActive ? "alert-card" : "") + "' id='node-card-" + String(id) + "'>" +
//     alertBadge +
//     telegramBadge +
//     "<div class='card-header'>"
//     "<h3><i class='fas fa-trash-alt'></i> " + String(node[id].location) + "</h3>"
//     + connectionInfo +
//     "</div>"
//     "<div class='node-info'>"
//     "<div class='node-id'><i class='fas fa-microchip'></i> Node " + String(id) + "</div>"
//     "<div class='status-display'>"
//     "<span class='status-icon'>" + statusIcon + "</span>"
//     "<span class='status-text'>" + statusText + "</span>"
//     "</div>"
//     "</div>"
    
//     "<div class='progress-container'>"
//     "<div class='progress-labels'>"
//     "<span>ระดับขยะ:</span>"
//     "<span class='percent-display'>" + String(node[id].percent) + "%</span>"
//     "</div>"
//     "<div class='progress-bar'>"
//     "<div class='progress-fill " + colorClass + "' style='width:" + String(displayPercent > 100 ? 100 : displayPercent) + "%'></div>"
//     "</div>"
//     "<div class='progress-markers'>"
//     "<span>0%</span><span>50%</span><span>100%</span>"
//     "</div>"
//     "</div>"
    
//     "<div class='card-details'>"
//     "<div class='detail-row'>"
//     "<i class='fas fa-map-marker-alt'></i>"
//     "<span>พิกัด: " + String(node[id].latitude, 6) + ", " + String(node[id].longitude, 6) + "</span>"
//     "</div>"
//     "<div class='detail-row'>"
//     "<i class='fas fa-clock'></i>"
//     "<span>" + lastUpdate + "</span>"
//     "</div>"
//     "<div class='detail-row'>"
//     "<i class='fas fa-satellite-dish'></i>"
//     "<span class='connection-status " + String(online?"online":"offline") + "'>" + (online?"ออนไลน์":"ออฟไลน์") + "</span>"
//     "</div>"
//     "</div>"
    
//     + actionButtons +
    
//     "<div class='card-footer'>"
//     "<a href='" + mapLink + "' target='_blank' class='map-link'><i class='fas fa-directions'></i> นำทาง</a>"
//     "<button class='info-btn' onclick='showNodeDetails(" + String(id) + ")'><i class='fas fa-info-circle'></i> รายละเอียด</button>"
//     "</div>"
//     "</div>";
// }

// /* ===== WEB ROOT ===== */
// void handleRoot() {
//   // นับจำนวนถังที่เต็ม
//   int fullBins = 0;
//   int warningBins = 0;
//   int totalPercent = 0;
  
//   for (int i = 1; i <= 4; i++) {
//     totalPercent += node[i].percent;
//     if (node[i].percent >= 85) fullBins++;
//     else if (node[i].percent >= 70) warningBins++;
//   }
  
//   int avgPercent = totalPercent / 4;
  
//   String systemStatus = "ปกติ";
//   String statusColor = "#27ae60";
//   String statusIcon = "🟢";
  
//   if (fullBins > 0) {
//     systemStatus = "มี " + String(fullBins) + " ถังเต็ม";
//     statusColor = "#ff3838";
//     statusIcon = "🔴";
//   } else if (warningBins > 0) {
//     systemStatus = "มี " + String(warningBins) + " ถังเกือบเต็ม";
//     statusColor = "#f39c12";
//     statusIcon = "🟡";
//   }

//   String telegramStatus = telegramEnabled ? 
//     "<span style='color:#27ae60'><i class='fab fa-telegram'></i> เปิดใช้งาน</span>" : 
//     "<span style='color:#e74c3c'><i class='fab fa-telegram'></i> ปิดใช้งาน</span>";

//   String html =
//   "<!DOCTYPE html><html><head>"
//   "<meta charset='UTF-8'>"
//   "<meta name='viewport' content='width=device-width, initial-scale=1.0'>"
//   "<title>ระบบจัดการถังขยะอัจฉริยะ</title>"
//   "<link rel='stylesheet' href='https://cdnjs.cloudflare.com/ajax/libs/font-awesome/6.0.0/css/all.min.css'>"
//   "<style>"
//   "* { margin: 0; padding: 0; box-sizing: border-box; }"
  
//   "body {"
//   "  font-family: 'Segoe UI', 'Prompt', sans-serif;"
//   "  background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);"
//   "  min-height: 100vh;"
//   "  padding: 20px;"
//   "  color: #333;"
//   "}"
  
//   ".container {"
//   "  max-width: 1400px;"
//   "  margin: 0 auto;"
//   "}"
  
//   "/* Header Styles */"
//   ".header {"
//   "  background: rgba(255, 255, 255, 0.95);"
//   "  border-radius: 20px;"
//   "  padding: 25px;"
//   "  margin-bottom: 30px;"
//   "  box-shadow: 0 10px 30px rgba(0, 0, 0, 0.1);"
//   "  backdrop-filter: blur(10px);"
//   "}"
  
//   ".header-content {"
//   "  display: flex;"
//   "  justify-content: space-between;"
//   "  align-items: center;"
//   "  flex-wrap: wrap;"
//   "  gap: 20px;"
//   "}"
  
//   ".title-section h1 {"
//   "  color: #2c3e50;"
//   "  margin-bottom: 10px;"
//   "  font-size: 28px;"
//   "}"
  
//   ".title-section p {"
//   "  color: #7f8c8d;"
//   "  font-size: 14px;"
//   "}"
  
//   ".stats-section {"
//   "  display: flex;"
//   "  gap: 20px;"
//   "  flex-wrap: wrap;"
//   "}"
  
//   ".stat-item {"
//   "  background: #f8f9fa;"
//   "  padding: 15px 20px;"
//   "  border-radius: 12px;"
//   "  text-align: center;"
//   "  min-width: 120px;"
//   "}"
  
//   ".stat-value {"
//   "  font-size: 28px;"
//   "  font-weight: bold;"
//   "  color: #2c3e50;"
//   "}"
  
//   ".stat-label {"
//   "  font-size: 12px;"
//   "  color: #7f8c8d;"
//   "  margin-top: 5px;"
//   "}"
  
//   ".system-status {"
//   "  background: " + String(statusColor) + ";"
//   "  color: white;"
//   "  padding: 12px 25px;"
//   "  border-radius: 12px;"
//   "  font-weight: bold;"
//   "  display: flex;"
//   "  align-items: center;"
//   "  gap: 10px;"
//   "}"
  
//   "/* Controls */"
//   ".controls-section {"
//   "  background: rgba(255, 255, 255, 0.95);"
//   "  border-radius: 20px;"
//   "  padding: 20px;"
//   "  margin-bottom: 30px;"
//   "  box-shadow: 0 10px 30px rgba(0, 0, 0, 0.1);"
//   "}"
  
//   ".controls-title {"
//   "  margin-bottom: 15px;"
//   "  color: #2c3e50;"
//   "  font-size: 18px;"
//   "}"
  
//   ".controls-grid {"
//   "  display: grid;"
//   "  grid-template-columns: repeat(auto-fit, minmax(200px, 1fr));"
//   "  gap: 15px;"
//   "}"
  
//   ".control-btn {"
//   "  background: #3498db;"
//   "  color: white;"
//   "  border: none;"
//   "  padding: 12px 20px;"
//   "  border-radius: 10px;"
//   "  cursor: pointer;"
//   "  font-size: 14px;"
//   "  font-weight: 500;"
//   "  display: flex;"
//   "  align-items: center;"
//   "  justify-content: center;"
//   "  gap: 8px;"
//   "  transition: all 0.3s;"
//   "}"
  
//   ".control-btn:hover {"
//   "  transform: translateY(-2px);"
//   "  box-shadow: 0 5px 15px rgba(52, 152, 219, 0.3);"
//   "}"
  
//   ".control-btn.danger { background: #ff3838; }"
//   ".control-btn.danger:hover { box-shadow: 0 5px 15px rgba(255, 56, 56, 0.3); }"
//   ".control-btn.warning { background: #f39c12; }"
//   ".control-btn.warning:hover { box-shadow: 0 5px 15px rgba(243, 156, 18, 0.3); }"
//   ".control-btn.success { background: #27ae60; }"
//   ".control-btn.success:hover { box-shadow: 0 5px 15px rgba(39, 174, 96, 0.3); }"
//   ".control-btn.telegram { background: #0088cc; }"
//   ".control-btn.telegram:hover { box-shadow: 0 5px 15px rgba(0, 136, 204, 0.3); }"
  
//   "/* Cards Grid */"
//   ".cards-grid {"
//   "  display: grid;"
//   "  grid-template-columns: repeat(auto-fit, minmax(350px, 1fr));"
//   "  gap: 25px;"
//   "  margin-bottom: 30px;"
//   "}"
  
//   "/* Card Styles */"
//   ".card {"
//   "  background: rgba(255, 255, 255, 0.95);"
//   "  border-radius: 20px;"
//   "  padding: 25px;"
//   "  box-shadow: 0 10px 30px rgba(0, 0, 0, 0.1);"
//   "  transition: all 0.3s;"
//   "  position: relative;"
//   "  overflow: hidden;"
//   "}"
  
//   ".card:hover {"
//   "  transform: translateY(-5px);"
//   "  box-shadow: 0 15px 40px rgba(0, 0, 0, 0.15);"
//   "}"
  
//   ".alert-card {"
//   "  border: 3px solid #ff3838;"
//   "  animation: pulse 2s infinite;"
//   "}"
  
//   ".alert-badge {"
//   "  position: absolute;"
//   "  top: 15px;"
//   "  right: 15px;"
//   "  background: #ff3838;"
//   "  color: white;"
//   "  padding: 8px 15px;"
//   "  border-radius: 20px;"
//   "  font-size: 12px;"
//   "  font-weight: bold;"
//   "  display: flex;"
//   "  align-items: center;"
//   "  gap: 5px;"
//   "  animation: pulse 1s infinite;"
//   "  z-index: 1;"
//   "}"
  
//   ".telegram-badge {"
//   "  position: absolute;"
//   "  top: 15px;"
//   "  right: 120px;"
//   "  background: #0088cc;"
//   "  color: white;"
//   "  padding: 8px 12px;"
//   "  border-radius: 20px;"
//   "  font-size: 11px;"
//   "  font-weight: bold;"
//   "  display: flex;"
//   "  align-items: center;"
//   "  gap: 5px;"
//   "  z-index: 1;"
//   "}"
  
//   ".telegram-badge.pending {"
//   "  background: #f39c12;"
//   "}"
  
//   ".card-header {"
//   "  margin-bottom: 20px;"
//   "}"
  
//   ".card-header h3 {"
//   "  color: #2c3e50;"
//   "  font-size: 20px;"
//   "  margin-bottom: 5px;"
//   "  display: flex;"
//   "  align-items: center;"
//   "  gap: 10px;"
//   "}"
  
//   ".connection-label {"
//   "  background: #e8f4fc;"
//   "  color: #3498db;"
//   "  padding: 4px 10px;"
//   "  border-radius: 12px;"
//   "  font-size: 12px;"
//   "  display: inline-flex;"
//   "  align-items: center;"
//   "  gap: 5px;"
//   "}"
  
//   ".node-info {"
//   "  display: flex;"
//   "  justify-content: space-between;"
//   "  align-items: center;"
//   "  margin-bottom: 20px;"
//   "}"
  
//   ".node-id {"
//   "  background: #e8f4fc;"
//   "  color: #3498db;"
//   "  padding: 6px 12px;"
//   "  border-radius: 15px;"
//   "  font-size: 13px;"
//   "  font-weight: 500;"
//   "  display: inline-flex;"
//   "  align-items: center;"
//   "  gap: 6px;"
//   "}"
  
//   ".status-display {"
//   "  display: flex;"
//   "  align-items: center;"
//   "  gap: 8px;"
//   "}"
  
//   ".status-icon { font-size: 18px; }"
//   ".status-text { font-size: 14px; font-weight: 500; }"
  
//   "/* Progress Bar */"
//   ".progress-container {"
//   "  margin-bottom: 25px;"
//   "}"
  
//   ".progress-labels {"
//   "  display: flex;"
//   "  justify-content: space-between;"
//   "  align-items: center;"
//   "  margin-bottom: 8px;"
//   "  font-size: 14px;"
//   "}"
  
//   ".percent-display {"
//   "  font-size: 24px;"
//   "  font-weight: bold;"
//   "  color: #2c3e50;"
//   "}"
  
//   ".progress-bar {"
//   "  height: 20px;"
//   "  background: #ecf0f1;"
//   "  border-radius: 10px;"
//   "  overflow: hidden;"
//   "  margin-bottom: 5px;"
//   "}"
  
//   ".progress-fill {"
//   "  height: 100%;"
//   "  border-radius: 10px;"
//   "  transition: width 0.5s;"
//   "}"
  
//   ".progress-fill.good { background: linear-gradient(90deg, #2ecc71, #27ae60); }"
//   ".progress-fill.normal { background: linear-gradient(90deg, #3498db, #2980b9); }"
//   ".progress-fill.warning { background: linear-gradient(90deg, #f39c12, #e67e22); }"
//   ".progress-fill.alert { background: linear-gradient(90deg, #ff3838, #ff0000); animation: pulse 1s infinite; }"
  
//   ".progress-markers {"
//   "  display: flex;"
//   "  justify-content: space-between;"
//   "  font-size: 12px;"
//   "  color: #7f8c8d;"
//   "}"
  
//   "/* Card Details */"
//   ".card-details {"
//   "  margin-bottom: 20px;"
//   "}"
  
//   ".detail-row {"
//   "  display: flex;"
//   "  align-items: center;"
//   "  gap: 10px;"
//   "  margin-bottom: 10px;"
//   "  font-size: 14px;"
//   "}"
  
//   ".detail-row i {"
//   "  color: #3498db;"
//   "  width: 16px;"
//   "}"
  
//   ".connection-status {"
//   "  padding: 3px 10px;"
//   "  border-radius: 12px;"
//   "  font-size: 12px;"
//   "  font-weight: 500;"
//   "}"
  
//   ".connection-status.online { background: #d5f4e6; color: #27ae60; }"
//   ".connection-status.offline { background: #fdeaea; color: #e74c3c; }"
  
//   "/* Action Buttons */"
//   ".action-buttons {"
//   "  display: flex;"
//   "  gap: 10px;"
//   "  margin-bottom: 20px;"
//   "}"
  
//   ".action-btn {"
//   "  flex: 1;"
//   "  padding: 10px;"
//   "  border: none;"
//   "  border-radius: 10px;"
//   "  cursor: pointer;"
//   "  font-size: 14px;"
//   "  font-weight: 500;"
//   "  display: flex;"
//   "  align-items: center;"
//   "  justify-content: center;"
//   "  gap: 8px;"
//   "  transition: all 0.3s;"
//   "}"
  
//   ".reset-btn {"
//   "  background: #f8f9fa;"
//   "  color: #3498db;"
//   "  border: 1px solid #3498db;"
//   "}"
  
//   ".reset-btn:hover { background: #e8f4fc; }"
  
//   ".clear-btn {"
//   "  background: #27ae60;"
//   "  color: white;"
//   "}"
  
//   ".clear-btn:hover { background: #229954; }"
  
//   ".telegram-btn {"
//   "  background: #0088cc;"
//   "  color: white;"
//   "}"
  
//   ".telegram-btn:hover { background: #0077b3; }"
  
//   "/* Card Footer */"
//   ".card-footer {"
//   "  display: flex;"
//   "  gap: 10px;"
//   "}"
  
//   ".map-link, .info-btn {"
//   "  flex: 1;"
//   "  text-align: center;"
//   "  padding: 10px;"
//   "  border-radius: 10px;"
//   "  text-decoration: none;"
//   "  font-size: 14px;"
//   "  font-weight: 500;"
//   "  transition: all 0.3s;"
//   "  display: flex;"
//   "  align-items: center;"
//   "  justify-content: center;"
//   "  gap: 8px;"
//   "}"
  
//   ".map-link {"
//   "  background: #3498db;"
//   "  color: white;"
//   "}"
  
//   ".map-link:hover {"
//   "  background: #2980b9;"
//   "  transform: translateY(-2px);"
//   "}"
  
//   ".info-btn {"
//   "  background: #f8f9fa;"
//   "  color: #7f8c8d;"
//   "  border: 1px solid #ddd;"
//   "  cursor: pointer;"
//   "}"
  
//   ".info-btn:hover {"
//   "  background: #e8e8e8;"
//   "  transform: translateY(-2px);"
//   "}"
  
//   "/* Footer */"
//   ".footer {"
//   "  text-align: center;"
//   "  color: white;"
//   "  margin-top: 40px;"
//   "  padding: 20px;"
//   "  font-size: 14px;"
//   "}"
  
//   ".footer-info {"
//   "  display: flex;"
//   "  justify-content: center;"
//   "  gap: 30px;"
//   "  margin-bottom: 10px;"
//   "  flex-wrap: wrap;"
//   "}"
  
//   "/* Notification */"
//   ".notification {"
//   "  position: fixed;"
//   "  top: 20px;"
//   "  right: 20px;"
//   "  background: #ff3838;"
//   "  color: white;"
//   "  padding: 20px 25px;"
//   "  border-radius: 15px;"
//   "  box-shadow: 0 10px 30px rgba(255, 56, 56, 0.3);"
//   "  z-index: 1000;"
//   "  animation: slideIn 0.5s, pulse 2s infinite;"
//   "  max-width: 400px;"
//   "  display: none;"
//   "}"
  
//   ".notification-content {"
//   "  display: flex;"
//   "  align-items: center;"
//   "  gap: 15px;"
//   "}"
  
//   ".notification-icon { font-size: 28px; }"
  
//   ".notification-text h4 {"
//   "  margin: 0 0 5px 0;"
//   "  font-size: 16px;"
//   "}"
  
//   ".notification-text p {"
//   "  margin: 0;"
//   "  font-size: 14px;"
//   "  opacity: 0.9;"
//   "}"
  
//   ".close-notification {"
//   "  background: none;"
//   "  border: none;"
//   "  color: white;"
//   "  font-size: 20px;"
//   "  cursor: pointer;"
//   "  padding: 0;"
//   "  margin-left: 10px;"
//   "}"
  
//   "/* Animations */"
//   "@keyframes pulse {"
//   "  0% { box-shadow: 0 0 0 0 rgba(255, 56, 56, 0.7); }"
//   "  70% { box-shadow: 0 0 0 15px rgba(255, 56, 56, 0); }"
//   "  100% { box-shadow: 0 0 0 0 rgba(255, 56, 56, 0); }"
//   "}"
  
//   "@keyframes slideIn {"
//   "  from { transform: translateX(100%); opacity: 0; }"
//   "  to { transform: translateX(0); opacity: 1; }"
//   "}"
  
//   "/* Responsive */"
//   "@media (max-width: 768px) {"
//   "  .cards-grid { grid-template-columns: 1fr; }"
//   "  .header-content { flex-direction: column; }"
//   "  .stats-section { justify-content: center; }"
//   "  .telegram-badge { display: none; }"
//   "}"
//   "</style>"
//   "</head><body>"
  
//   "<div class='notification' id='notification'>"
//   "  <div class='notification-content'>"
//   "    <div class='notification-icon'>🚨</div>"
//   "    <div class='notification-text'>"
//   "      <h4 id='notificationTitle'></h4>"
//   "      <p id='notificationMessage'></p>"
//   "    </div>"
//   "  </div>"
//   "  <button class='close-notification' onclick='closeNotification()'>&times;</button>"
//   "</div>"
  
//   "<div class='container'>"
  
//   "<div class='header'>"
//   "<div class='header-content'>"
//   "<div class='title-section'>"
//   "<h1><i class='fas fa-trash-alt'></i> ระบบจัดการถังขยะอัจฉริยะ</h1>"
//   "<p>สถานะการใช้งานเรียลไทม์ • อัพเดทอัตโนมัติ • " + telegramStatus + "</p>"
//   "</div>"
//   "<div class='stats-section'>"
//   "<div class='stat-item'>"
//   "<div class='stat-value'>" + String(avgPercent) + "%</div>"
//   "<div class='stat-label'>ระดับขยะเฉลี่ย</div>"
//   "</div>"
//   "<div class='stat-item'>"
//   "<div class='stat-value'>" + String(fullBins) + "</div>"
//   "<div class='stat-label'>ถังที่เต็มแล้ว</div>"
//   "</div>"
//   "<div class='stat-item'>"
//   "<div class='stat-value'>4</div>"
//   "<div class='stat-label'>จำนวนถังทั้งหมด</div>"
//   "</div>"
//   "<div class='system-status'>"
//   "<span class='status-icon'>" + statusIcon + "</span>"
//   "<span>" + systemStatus + "</span>"
//   "</div>"
//   "</div>"
//   "</div>"
//   "</div>"
  
//   "<div class='controls-section'>"
//   "<h3 class='controls-title'><i class='fas fa-cogs'></i> การควบคุมระบบ</h3>"
//   "<div class='controls-grid'>"
//   "<button class='control-btn' onclick='toggleSimulator()'>"
//   "<i class='fas fa-play'></i> เปิด/ปิด Simulator"
//   "</button>"
//   "<button class='control-btn warning' onclick='testAlert()'>"
//   "<i class='fas fa-bell'></i> ทดสอบการแจ้งเตือน"
//   "</button>"
//   "<button class='control-btn danger' onclick='testFullAlert()'>"
//   "<i class='fas fa-exclamation-triangle'></i> ทดสอบถังเต็ม"
//   "</button>"
//   "<button class='control-btn telegram' onclick='toggleTelegram()'>"
//   "<i class='fab fa-telegram'></i> เปิด/ปิด Telegram"
//   "</button>"
//   "<button class='control-btn telegram' onclick='testTelegram()'>"
//   "<i class='fab fa-telegram'></i> ทดสอบ Telegram"
//   "</button>"
//   "<button class='control-btn telegram' onclick='sendDailyReport()'>"
//   "<i class='fas fa-chart-bar'></i> ส่งรายงาน"
//   "</button>"
//   "<button class='control-btn success' onclick='clearAllAlerts()'>"
//   "<i class='fas fa-check-circle'></i> เคลียร์การแจ้งเตือน"
//   "</button>"
//   "<button class='control-btn' onclick='refreshData()'>"
//   "<i class='fas fa-sync-alt'></i> รีเฟรช"
//   "</button>"
//   "</div>"
//   "</div>"
  
//   "<div class='cards-grid'>";

//   for (int i = 1; i <= 4; i++) {
//     html += card(i);
//   }

//   html += 
//     "</div>"
    
//     "<div class='footer'>"
//     "<div class='footer-info'>"
//     "<span><i class='fas fa-wifi'></i> IP: " + WiFi.localIP().toString() + "</span>"
//     "<span><i class='fas fa-clock'></i> อัพเดทล่าสุด: <span id='updateTime'>0</span> วินาทีที่แล้ว</span>"
//     "<span><i class='fab fa-telegram'></i> Telegram: " + (telegramEnabled ? "เปิด" : "ปิด") + "</span>"
//     "</div>"
//     "<p>ระบบจัดการถังขยะอัจฉริยะ • © 2024 Smart Trash Management System</p>"
//     "</div>"
    
//     "</div>"
    
//     "<script>"
//     "let lastUpdateTime = 0;"
//     "let notificationTimeout = null;"
//     "let alertHistory = [];"
//     ""
//     "function showNotification(title, message) {"
//     "  const notification = document.getElementById('notification');"
//     "  const titleEl = document.getElementById('notificationTitle');"
//     "  const messageEl = document.getElementById('notificationMessage');"
//     "  "
//     "  titleEl.textContent = title;"
//     "  messageEl.textContent = message;"
//     "  notification.style.display = 'block';"
//     "  "
//     "  // อัพเดทเสียงเตือน"
//     "  playNotificationSound();"
//     "  "
//     "  // ปิดอัตโนมัติหลังจาก 10 วินาที"
//     "  if (notificationTimeout) clearTimeout(notificationTimeout);"
//     "  notificationTimeout = setTimeout(() => {"
//     "    notification.style.display = 'none';"
//     "  }, 10000);"
//     "}"
//     ""
//     "function closeNotification() {"
//     "  document.getElementById('notification').style.display = 'none';"
//     "  if (notificationTimeout) clearTimeout(notificationTimeout);"
//     "}"
//     ""
//     "function playNotificationSound() {"
//     "  try {"
//     "    const audio = new Audio('https://assets.mixkit.co/sfx/preview/mixkit-alarm-digital-clock-beep-989.mp3');"
//     "    audio.volume = 0.5;"
//     "    audio.play();"
//     "  } catch(e) {"
//     "    console.log('Could not play sound');"
//     "  }"
//     "}"
//     ""
//     "function updateData() {"
//     "  fetch('/api')"
//     "    .then(response => response.json())"
//     "    .then(data => {"
//     "      let hasNewAlert = false;"
//     "      let newAlertNode = null;"
//     "      let fullBins = 0;"
//     "      "
//     "      data.forEach(node => {"
//     "        const card = document.getElementById('node-card-' + node.id);"
//     "        if (card) {"
//     "          // อัพเดทเปอร์เซ็นต์"
//     "          const percent = node.percent > 100 ? 100 : node.percent;"
//     "          card.querySelector('.progress-fill').style.width = percent + '%';"
//     "          card.querySelector('.percent-display').textContent = node.percent + '%';"
//     "          "
//     "          // อัพเดทสถานะ"
//     "          if (node.percent >= 85) {"
//     "            fullBins++;"
//     "            card.classList.add('alert-card');"
//     "            card.querySelector('.progress-fill').className = 'progress-fill alert';"
//     "            card.querySelector('.status-icon').textContent = '🔴';"
//     "            card.querySelector('.status-text').textContent = 'เต็มแล้ว!';"
//     "            "
//     "            // อัพเดท Telegram badge"
//     "            let telegramBadge = card.querySelector('.telegram-badge');"
//     "            if (!telegramBadge) {"
//     "              telegramBadge = document.createElement('div');"
//     "              telegramBadge.className = 'telegram-badge' + (node.telegramNotified ? '' : ' pending');"
//     "              telegramBadge.innerHTML = '<i class=\"fab fa-telegram\"></i> ' + (node.telegramNotified ? 'แจ้งแล้ว' : 'รอแจ้ง');"
//     "              card.prepend(telegramBadge);"
//     "            } else {"
//     "              telegramBadge.className = 'telegram-badge' + (node.telegramNotified ? '' : ' pending');"
//     "              telegramBadge.innerHTML = '<i class=\"fab fa-telegram\"></i> ' + (node.telegramNotified ? 'แจ้งแล้ว' : 'รอแจ้ง');"
//     "            }"
//     "            "
//     "            // ตรวจสอบว่าเป็น alert ใหม่หรือไม่"
//     "            if (node.alertTriggered && !alertHistory.includes(node.id + '-' + node.percent)) {"
//     "              hasNewAlert = true;"
//     "              newAlertNode = node;"
//     "              alertHistory.push(node.id + '-' + node.percent);"
//     "            }"
//     "          } else {"
//     "            card.classList.remove('alert-card');"
//     "            card.querySelector('.status-icon').textContent = node.percent >= 70 ? '🟡' : '🟢';"
//     "            card.querySelector('.status-text').textContent = node.percent >= 70 ? 'เกือบเต็ม' : (node.percent >= 50 ? 'ปานกลาง' : 'ว่าง');"
//     "            card.querySelector('.progress-fill').className = 'progress-fill ' + "
//     "              (node.percent >= 85 ? 'alert' : "
//     "               node.percent >= 70 ? 'warning' : "
//     "               node.percent >= 50 ? 'normal' : 'good');"
//     "            "
//     "            // ลบ Telegram badge"
//     "            const telegramBadge = card.querySelector('.telegram-badge');"
//     "            if (telegramBadge) telegramBadge.remove();"
//     "          }"
//     "          "
//     "          // อัพเดทสถานะออนไลน์"
//     "          const statusEl = card.querySelector('.connection-status');"
//     "          statusEl.textContent = node.online ? 'ออนไลน์' : 'ออฟไลน์';"
//     "          statusEl.className = 'connection-status ' + (node.online ? 'online' : 'offline');"
//     "          "
//     "          // อัพเดทเวลา"
//     "          const secondsAgo = Math.floor((Date.now() - node.lastUpdate) / 1000);"
//     "          const timeEl = card.querySelector('.detail-row:nth-child(2) span');"
//     "          if (secondsAgo < 60) {"
//     "            timeEl.textContent = 'อัพเดท ' + secondsAgo + ' วินาทีที่แล้ว';"
//     "          } else if (secondsAgo < 3600) {"
//     "            timeEl.textContent = 'อัพเดท ' + Math.floor(secondsAgo / 60) + ' นาทีที่แล้ว';"
//     "          } else {"
//     "            timeEl.textContent = 'อัพเดท ' + Math.floor(secondsAgo / 3600) + ' ชั่วโมงที่แล้ว';"
//     "          }"
//     "        }"
//     "      });"
//     "      "
//     "      // อัพเดทสถิติ"
//     "      document.querySelector('.stat-item:nth-child(1) .stat-value').textContent = "
//     "        Math.floor(data.reduce((sum, node) => sum + node.percent, 0) / data.length) + '%';"
//     "      document.querySelector('.stat-item:nth-child(2) .stat-value').textContent = fullBins;"
//     "      "
//     "      // อัพเดทสถานะระบบ"
//     "      const statusEl = document.querySelector('.system-status');"
//     "      if (fullBins > 0) {"
//     "        statusEl.style.background = '#ff3838';"
//     "        statusEl.innerHTML = '<span class=\"status-icon\">🔴</span><span>มี ' + fullBins + ' ถังเต็ม</span>';"
//     "      } else if (data.some(n => n.percent >= 70)) {"
//     "        statusEl.style.background = '#f39c12';"
//     "        statusEl.innerHTML = '<span class=\"status-icon\">🟡</span><span>มีถังเกือบเต็ม</span>';"
//     "      } else {"
//     "        statusEl.style.background = '#27ae60';"
//     "        statusEl.innerHTML = '<span class=\"status-icon\">🟢</span><span>ระบบปกติ</span>';"
//     "      }"
//     "      "
//     "      // แสดงการแจ้งเตือนถ้ามี alert ใหม่"
//     "      if (hasNewAlert && newAlertNode) {"
//     "        setTimeout(() => {"
//     "          showNotification("
//     "            '🚨 ถังขยะเต็มแล้ว!',"
//     "            'ถังขยะที่ ' + newAlertNode.location + ' เต็มแล้ว ' + newAlertNode.percent + '% โปรดรีบดำเนินการเก็บขยะ'"
//     "          );"
//     "        }, 500);"
//     "      }"
//     "      "
//     "      // อัพเดทเวลาล่าสุด"
//     "      lastUpdateTime = Date.now();"
//     "      document.getElementById('updateTime').textContent = '0';"
//     "    })"
//     "    .catch(error => console.error('Error:', error));"
//     "}"
//     ""
//     "function toggleSimulator() {"
//     "  fetch('/simulate')"
//     "    .then(response => response.text())"
//     "    .then(text => {"
//     "      alert('สถานะ Simulator: ' + text);"
//     "      updateData();"
//     "    });"
//     "}"
//     ""
//     "function testAlert() {"
//     "  const randomNode = Math.floor(Math.random() * 4) + 1;"
//     "  const testPercent = 92;"
//     "  "
//     "  fetch('/update?id=' + randomNode + '&percent=' + testPercent)"
//     "    .then(() => {"
//     "      showNotification('🔔 ทดสอบการแจ้งเตือน', 'กำลังทดสอบการแจ้งเตือนสำหรับ Node ' + randomNode);"
//     "      setTimeout(updateData, 1000);"
//     "    });"
//     "}"
//     ""
//     "function testFullAlert() {"
//     "  showNotification("
//     "    '🚨 ทดสอบ: ถังขยะเต็มแล้ว!',"
//     "    'ถังขยะที่ โรงยิม 1 เต็มแล้ว 95% โปรดรีบดำเนินการเก็บขยะ'"
//     "  );"
//     "}"
//     ""
//     "function toggleTelegram() {"
//     "  fetch('/telegramtoggle')"
//     "    .then(response => response.text())"
//     "    .then(text => {"
//     "      alert('สถานะ Telegram: ' + text);"
//     "      updateData();"
//     "    });"
//     "}"
//     ""
//     "function testTelegram() {"
//     "  fetch('/telegramtest')"
//     "    .then(response => response.text())"
//     "    .then(text => {"
//     "      alert('Telegram: ' + text);"
//     "    });"
//     "}"
//     ""
//     "function sendDailyReport() {"
//     "  fetch('/telegramreport')"
//     "    .then(response => response.text())"
//     "    .then(text => {"
//     "      alert('Telegram Report: ' + text);"
//     "    });"
//     "}"
//     ""
//     "function sendTelegramAlert(nodeId) {"
//     "  if (confirm('ส่งแจ้งเตือนผ่าน Telegram สำหรับถังขยะหมายเลข ' + nodeId + ' ใช่หรือไม่?')) {"
//     "    fetch('/update?id=' + nodeId + '&percent=' + document.querySelector('#node-card-' + nodeId + ' .percent-display').textContent.replace('%', ''))"
//     "      .then(() => {"
//     "        showNotification('📱 ส่งแจ้งเตือน Telegram', 'ส่งแจ้งเตือนสำหรับถังขยะหมายเลข ' + nodeId + ' แล้ว');"
//     "        setTimeout(updateData, 1000);"
//     "      });"
//     "  }"
//     "}"
//     ""
//     "function clearAllAlerts() {"
//     "  if (confirm('คุณต้องการเคลียร์การแจ้งเตือนทั้งหมดใช่หรือไม่?')) {"
//     "    fetch('/clearalerts')"
//     "      .then(() => {"
//     "        showNotification('✅ เคลียร์การแจ้งเตือน', 'เคลียร์การแจ้งเตือนทั้งหมดแล้ว');"
//     "        alertHistory = [];"
//     "        updateData();"
//     "      });"
//     "  }"
//     "}"
//     ""
//     "function resetNode(nodeId) {"
//     "  if (confirm('คุณต้องการรีเซ็ตถังขยะหมายเลข ' + nodeId + ' ใช่หรือไม่?')) {"
//     "    fetch('/resetnode?id=' + nodeId)"
//     "      .then(() => {"
//     "        showNotification('🔄 รีเซ็ตถังขยะ', 'รีเซ็ตถังขยะหมายเลข ' + nodeId + ' แล้ว');"
//     "        updateData();"
//     "      });"
//     "  }"
//     "}"
//     ""
//     "function clearNodeAlert(nodeId) {"
//     "  if (confirm('ยืนยันว่าจัดการถังขยะหมายเลข ' + nodeId + ' แล้วใช่หรือไม่?')) {"
//     "    fetch('/update?id=' + nodeId + '&percent=30')"
//     "      .then(() => {"
//     "        showNotification('✅ จัดการถังขยะแล้ว', 'บันทึกการจัดการถังขยะหมายเลข ' + nodeId + ' แล้ว');"
//     "        updateData();"
//     "      });"
//     "  }"
//     "}"
//     ""
//     "function showNodeDetails(nodeId) {"
//     "  alert('รายละเอียดถังขยะหมายเลข ' + nodeId + '\\n' +"
//     "        'สถานที่: ' + document.querySelector('#node-card-' + nodeId + ' h3').textContent + '\\n' +"
//     "        'ระดับขยะ: ' + document.querySelector('#node-card-' + nodeId + ' .percent-display').textContent + '\\n' +"
//     "        'สถานะ: ' + document.querySelector('#node-card-' + nodeId + ' .status-text').textContent);"
//     "}"
//     ""
//     "function refreshData() {"
//     "  updateData();"
//     "  showNotification('🔄 รีเฟรชข้อมูล', 'กำลังอัพเดทข้อมูลล่าสุด...');"
//     "}"
//     ""
//     "// อัพเดทข้อมูลทุก 2 วินาที"
//     "setInterval(updateData, 2000);"
//     ""
//     "// อัพเดทเวลาที่แล้วทุก 1 วินาที"
//     "setInterval(() => {"
//     "  if (lastUpdateTime > 0) {"
//     "    const seconds = Math.floor((Date.now() - lastUpdateTime) / 1000);"
//     "    document.getElementById('updateTime').textContent = seconds;"
//     "  }"
//     "}, 1000);"
//     ""
//     "// โหลดข้อมูลครั้งแรก"
//     "window.onload = function() {"
//     "  updateData();"
//     "  showNotification('🚀 ระบบพร้อมใช้งาน', 'ระบบจัดการถังขยะอัจฉริยะเริ่มทำงานแล้ว');"
//     "}"
//     ""
//     "// ปิด notification เมื่อคลิกที่พื้นหลัง"
//     "document.addEventListener('click', function(event) {"
//     "  const notification = document.getElementById('notification');"
//     "  if (event.target === notification) {"
//     "    closeNotification();"
//     "  }"
//     "});"
//     "</script>"
//     "</body></html>";
    
//   server.send(200, "text/html", html);
// }

// /* ===== SIMULATOR ===== */
// void simulateSensorData() {
//   static unsigned long lastSimulation = 0;
  
//   if (!simulatorEnabled || (millis() - lastSimulation < 5000)) {
//     return;
//   }
  
//   for (int i = 2; i <= 4; i++) {
//     if (millis() - node[i].lastUpdate > 30000) {
//       int randomPercent = random(10, 90);
//       node[i].percent = randomPercent;
//       node[i].lastUpdate = millis() - random(1000, 10000);
      
//       if (randomPercent >= 85 && !node[i].alertTriggered) {
//         node[i].alertTriggered = true;
//         node[i].alertActive = true;
//         node[i].lastAlertTime = millis();
//         node[i].telegramNotified = false;
//       }
      
//       Serial.print("🎲 Simulated Node ");
//       Serial.print(i);
//       Serial.print(": ");
//       Serial.print(randomPercent);
//       Serial.println("%");
//     }
//   }
  
//   lastSimulation = millis();
// }

// /* ===== SETUP ===== */
// void setup() {
//   Serial.begin(115200);
//   delay(1000);
  
//   Serial.println("\n================================================");
//   Serial.println("        ระบบจัดการถังขยะอัจฉริยะ");
//   Serial.println("================================================");
//   Serial.println("📍 สถานที่: โรงยิม 1");
//   Serial.println("📡 โหมด: Node 1 - Web Server");
//   Serial.println("📱 Telegram Bot: Enabled");
//   Serial.println("================================================\n");
  
//   pinMode(TRIG_PIN, OUTPUT);
//   pinMode(ECHO_PIN, INPUT);
//   digitalWrite(TRIG_PIN, LOW);
  
//   // เชื่อมต่อ WiFi
//   WiFi.mode(WIFI_STA);
//   WiFi.begin(ssid, password);
  
//   Serial.print("กำลังเชื่อมต่อ WiFi");
//   int attempts = 0;
//   while (WiFi.status() != WL_CONNECTED && attempts < 30) {
//     delay(500);
//     Serial.print(".");
//     attempts++;
//   }
  
//   if (WiFi.status() == WL_CONNECTED) {
//     Serial.println("\n✅ เชื่อมต่อ WiFi สำเร็จ!");
//     Serial.print("📱 ที่อยู่ IP: ");
//     Serial.println(WiFi.localIP());
//   } else {
//     Serial.println("\n❌ การเชื่อมต่อ WiFi ล้มเหลว");
//   }
  
//   // ตั้งค่าข้อมูลเริ่มต้น
//   randomSeed(analogRead(0));
  
//   for (int i = 1; i <= 4; i++) {
//     node[i].sender = i;
//     node[i].percent = 0;
//     node[i].lastUpdate = millis() - 60000;
//     node[i].alertActive = false;
//     node[i].alertTriggered = false;
//     node[i].telegramNotified = false;
//     node[i].lastAlertTime = 0;
//   }
  
//   // ข้อมูลตำแหน่ง
//   node[1].latitude = 16.199183;
//   node[1].longitude = 103.273303;
//   strcpy(node[1].location, "โรงยิม 1");
  
//   node[2].latitude = 16.198365;
//   node[2].longitude = 103.273233;
//   strcpy(node[2].location, "สนาม 3");
  
//   node[3].latitude = 16.199800;
//   node[3].longitude = 103.274200;
//   strcpy(node[3].location, "โรงอาหาร");
  
//   node[4].latitude = 16.200100;
//   node[4].longitude = 103.274600;
//   strcpy(node[4].location, "สนามกีฬา");
  
//   // ตั้งค่าเว็บเซิร์ฟเวอร์
//   server.on("/", handleRoot);
//   server.on("/api", handleAPI);
//   server.on("/update", handleUpdate);
//   server.on("/simulate", handleSimulate);
//   server.on("/clearalerts", handleClearAlerts);
//   server.on("/resetnode", handleResetNode);
//   server.on("/telegramtoggle", handleTelegramToggle);
//   server.on("/telegramtest", handleTelegramTest);
//   server.on("/telegramreport", handleTelegramReport);
//   server.begin();
  
//   Serial.println("\n✅ เว็บเซิร์ฟเวอร์เริ่มทำงานแล้ว");
//   Serial.println("🌐 เปิดเบราว์เซอร์ที่: http://" + WiFi.localIP().toString());
//   Serial.println("\n🚨 ระบบแจ้งเตือน: พร้อมใช้งาน");
//   Serial.println("📊 แจ้งเตือนเมื่อขยะเกิน 85%");
//   Serial.println("📱 Telegram Bot: " + String(telegramEnabled ? "เปิดใช้งาน" : "ปิดใช้งาน"));
  
//   // ส่งข้อความทดสอบไปยัง Telegram ถ้าเปิดใช้งาน
//   if (telegramEnabled && strlen(TELEGRAM_BOT_TOKEN) > 10 && strlen(TELEGRAM_CHAT_ID) > 5) {
//     delay(2000);
//     String startupMessage = "🚀 <b>ระบบจัดการถังขยะอัจฉริยะเริ่มทำงานแล้ว!</b>\n\n";
//     startupMessage += "🌐 <b>IP Address:</b> " + WiFi.localIP().toString() + "\n";
//     startupMessage += "📍 <b>สถานที่:</b> โรงยิม 1\n";
//     startupMessage += "⏰ <b>เวลาเริ่มระบบ:</b> " + getCurrentTime() + "\n\n";
//     startupMessage += "✅ <i>ระบบพร้อมรับการแจ้งเตือนเมื่อถังขยะเต็ม</i>";
//     sendTelegramMessage(startupMessage);
//   }
// }

// /* ===== LOOP ===== */
// void loop() {
//   server.handleClient();
  
//   static unsigned long lastSensorUpdate = 0;
//   static unsigned long lastStatus = 0;
  
//   // อ่านเซนเซอร์ Node 1 ทุก 2 วินาที
//   if (millis() - lastSensorUpdate >= 2000) {
//     long distance = readDistance();
//     int percent = map(distance, BIN_HEIGHT, 5, 0, 100);
//     percent = constrain(percent, 0, 100);
    
//     // ตั้งค่า alert ถ้าเกิน 85%
//     if (percent >= 85 && !node[1].alertTriggered) {
//       node[1].alertTriggered = true;
//       node[1].alertActive = true;
//       node[1].lastAlertTime = millis();
//       node[1].telegramNotified = false;  // ตั้งค่าให้ส่ง Telegram
      
//       // ส่งแจ้งเตือน Telegram
//       if (telegramEnabled) {
//         sendTrashAlert(1);
//       }
//     } else if (percent < 70 && node[1].alertActive) {
//       bool wasAlerted = node[1].alertActive;
//       node[1].alertActive = false;
//       node[1].alertTriggered = false;
//       node[1].telegramNotified = false;
      
//       // ส่งแจ้งเตือนการเคลียร์ถ้าถังเคยเต็มมาก่อน
//       if (wasAlerted && telegramEnabled && node[1].percent >= 85) {
//         sendTrashCleared(1);
//       }
//     }
    
//     node[1].percent = percent;
//     node[1].lastUpdate = millis();
    
//     if (millis() - lastSensorUpdate >= 10000) { // แสดงทุก 10 วินาที
//       Serial.print("📊 Node 1: ");
//       Serial.print(distance);
//       Serial.print("cm = ");
//       Serial.print(percent);
//       Serial.println("%");
//     }
    
//     lastSensorUpdate = millis();
//   }
  
//   // Simulate data ถ้าต้องการ
//   simulateSensorData();
  
//   // ตรวจสอบและส่งการแจ้งเตือน
//   checkAndSendAlerts();
  
//   // แสดงสถานะทุก 15 วินาที
//   if (millis() - lastStatus >= 15000) {
//     int alertCount = 0;
//     Serial.println("\n📡 สถานะระบบ:");
//     Serial.println("IP: " + WiFi.localIP().toString());
//     Serial.println("Telegram: " + String(telegramEnabled ? "Enabled" : "Disabled"));
    
//     for (int i = 1; i <= 4; i++) {
//       if (node[i].percent >= 85) alertCount++;
//       Serial.printf("ถัง %d (%s): %d%% %s %s\n", 
//         i, node[i].location, node[i].percent,
//         node[i].percent >= 85 ? "🚨" : "",
//         node[i].telegramNotified ? "📱" : "");
//     }
    
//     if (alertCount > 0) {
//       Serial.printf("⚠️  แจ้งเตือน: มี %d ถังที่เต็มแล้ว!\n", alertCount);
//     }
    
//     lastStatus = millis();
//   }
  
//   delay(10);
// }
#include <WiFi.h>
#include <WebServer.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

/* ===== SENSOR ===== */
#define TRIG_PIN 5
#define ECHO_PIN 18
#define BIN_HEIGHT 95  // ความสูงถังขยะ (ซม.)

/* ===== WIFI ===== */
const char* ssid = "iPhone13";
const char* password = "09090909";

/* ===== TELEGRAM ===== */
const char* TELEGRAM_BOT_TOKEN = "YOUR_BOT_TOKEN_HERE";  // เปลี่ยนเป็น Token ของคุณ
const char* TELEGRAM_CHAT_ID = "YOUR_CHAT_ID_HERE";      // เปลี่ยนเป็น Chat ID ของคุณ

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
  bool alertActive;
  unsigned long lastAlertTime;
  bool alertTriggered;
  bool telegramNotified;
} TrashData;

/* ===== GLOBAL VARIABLES ===== */
TrashData node[5];
bool simulatorEnabled = false;
bool globalAlertActive = false;
unsigned long lastNotificationTime = 0;
bool telegramEnabled = true;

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

/* ===== TELEGRAM FUNCTIONS ===== */
void sendTelegramMessage(String message) {
  if (!telegramEnabled || WiFi.status() != WL_CONNECTED) {
    return;
  }

  HTTPClient http;
  String url = "https://api.telegram.org/bot" + String(TELEGRAM_BOT_TOKEN) + "/sendMessage";
  
  http.begin(url);
  http.addHeader("Content-Type", "application/json");
  
  message.replace("\"", "\\\"");
  message.replace("\n", "\\n");
  
  String json = "{\"chat_id\":\"" + String(TELEGRAM_CHAT_ID) + "\",\"text\":\"" + message + "\",\"parse_mode\":\"HTML\"}";
  
  int httpCode = http.POST(json);
  
  if (httpCode == 200) {
    Serial.println("✅ Telegram: Message sent successfully");
  } else {
    Serial.print("❌ Telegram: Failed to send message, code: ");
    Serial.println(httpCode);
  }
  
  http.end();
}

void sendTrashAlert(int nodeId) {
  if (!node[nodeId].telegramNotified) {
    String message = "";
    message += "🚨 <b>ถังขยะเต็มแล้ว!</b>\n\n";
    message += "📍 <b>สถานที่:</b> " + String(node[nodeId].location) + "\n";
    message += "📊 <b>ระดับขยะ:</b> " + String(node[nodeId].percent) + "%\n";
    message += "🆔 <b>หมายเลขถัง:</b> " + String(nodeId) + "\n";
    message += "🗺️ <b>พิกัด GPS:</b>\n";
    message += "   " + String(node[nodeId].latitude, 6) + ", " + String(node[nodeId].longitude, 6) + "\n";
    message += "🔗 <b>Google Maps:</b>\n";
    message += "   https://maps.google.com/?q=" + String(node[nodeId].latitude, 6) + "," + String(node[nodeId].longitude, 6) + "\n\n";
    message += "⏰ <b>เวลา:</b> " + getCurrentTime() + "\n\n";
    message += "⚠️ <i>โปรดรีบดำเนินการเก็บขยะจากจุดนี้</i>";
    
    sendTelegramMessage(message);
    node[nodeId].telegramNotified = true;
    Serial.println("📱 Telegram alert sent for Node " + String(nodeId));
  }
}

void sendTrashCleared(int nodeId) {
  String message = "";
  message += "✅ <b>จัดการถังขยะแล้ว</b>\n\n";
  message += "📍 <b>สถานที่:</b> " + String(node[nodeId].location) + "\n";
  message += "📊 <b>ระดับขยะใหม่:</b> " + String(node[nodeId].percent) + "%\n";
  message += "🆔 <b>หมายเลขถัง:</b> " + String(nodeId) + "\n";
  message += "⏰ <b>เวลา:</b> " + getCurrentTime();
  
  sendTelegramMessage(message);
  Serial.println("📱 Telegram cleared notification sent for Node " + String(nodeId));
}

void sendDailyReport() {
  int fullBins = 0;
  int warningBins = 0;
  int normalBins = 0;
  int totalPercent = 0;
  
  for (int i = 1; i <= 4; i++) {
    totalPercent += node[i].percent;
    if (node[i].percent >= 80) fullBins++;      // แดง 80% ขึ้นไป
    else if (node[i].percent >= 50) warningBins++; // เหลือง 50-79%
    else normalBins++;                          // เขียว 0-49%
  }
  
  String message = "";
  message += "📊 <b>รายงานประจำวัน - ถังขยะอัจฉริยะ</b>\n\n";
  message += "📈 <b>สถิติถังขยะ:</b>\n";
  message += "   🔴 เต็มแล้ว: " + String(fullBins) + " ถัง\n";
  message += "   🟡 เกือบเต็ม: " + String(warningBins) + " ถัง\n";
  message += "   🟢 ปกติ: " + String(normalBins) + " ถัง\n\n";
  
  message += "📋 <b>รายละเอียดถังขยะ:</b>\n";
  for (int i = 1; i <= 4; i++) {
    String status = "🟢";
    if (node[i].percent >= 80) status = "🔴";
    else if (node[i].percent >= 50) status = "🟡";
    
    message += "   " + status + " ถัง " + String(i) + " (" + String(node[i].location) + "): " + String(node[i].percent) + "%\n";
  }
  
  message += "\n⏰ <b>เวลา:</b> " + getCurrentTime() + "\n";
  message += "🌐 <b>Dashboard:</b> http://" + WiFi.localIP().toString();
  
  sendTelegramMessage(message);
  Serial.println("📱 Daily report sent to Telegram");
}

String getCurrentTime() {
  unsigned long seconds = millis() / 1000;
  unsigned long minutes = seconds / 60;
  unsigned long hours = minutes / 60;
  unsigned long days = hours / 24;
  
  hours = hours % 24;
  minutes = minutes % 60;
  seconds = seconds % 60;
  
  char timeStr[20];
  sprintf(timeStr, "%02lu:%02lu:%02lu", hours, minutes, seconds);
  return String(timeStr);
}

/* ===== HTTP API ENDPOINTS ===== */
void handleUpdate() {
  if (server.hasArg("id") && server.hasArg("percent")) {
    int id = server.arg("id").toInt();
    int percent = server.arg("percent").toInt();
    
    if (id >= 1 && id <= 4) {
      bool wasFull = node[id].percent >= 80;  // เปลี่ยนเป็น 80% สำหรับสถานะแดง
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
      
      // ตั้งค่า alert ถ้าเกิน 80% (สถานะแดง)
      if (percent >= 80 && !node[id].alertTriggered) {
        node[id].alertTriggered = true;
        node[id].alertActive = true;
        node[id].lastAlertTime = millis();
        node[id].telegramNotified = false;
        
        // ส่งแจ้งเตือน Telegram
        if (telegramEnabled) {
          sendTrashAlert(id);
        }
      } else if (percent < 50 && node[id].alertActive) {  // เคลียร์ alert เมื่อต่ำกว่า 50% (กลับสู่สถานะเขียว)
        bool wasAlerted = node[id].alertActive;
        node[id].alertActive = false;
        node[id].alertTriggered = false;
        node[id].telegramNotified = false;
        
        // ส่งแจ้งเตือนการเคลียร์ถ้าถังเคยเต็มมาก่อน
        if (wasAlerted && telegramEnabled && wasFull) {
          sendTrashCleared(id);
        }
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
    json += "\"alertActive\":" + String(node[i].alertActive ? "true" : "false") + ",";
    json += "\"alertTriggered\":" + String(node[i].alertTriggered ? "true" : "false") + ",";
    json += "\"telegramNotified\":" + String(node[i].telegramNotified ? "true" : "false") + ",";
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

void handleClearAlerts() {
  for (int i = 1; i <= 4; i++) {
    node[i].alertActive = false;
    node[i].alertTriggered = false;
    node[i].telegramNotified = false;
  }
  globalAlertActive = false;
  server.send(200, "text/plain", "Alerts cleared");
  Serial.println("🔔 All alerts cleared");
}

void handleResetNode() {
  if (server.hasArg("id")) {
    int id = server.arg("id").toInt();
    if (id >= 1 && id <= 4) {
      bool wasFull = node[id].percent >= 80;  // เปลี่ยนเป็น 80%
      node[id].percent = 0;
      node[id].alertActive = false;
      node[id].alertTriggered = false;
      node[id].telegramNotified = false;
      node[id].lastUpdate = millis();
      
      if (wasFull && telegramEnabled) {
        sendTrashCleared(id);
      }
      
      server.send(200, "application/json", "{\"status\":\"ok\",\"message\":\"Node " + String(id) + " reset\"}");
      Serial.println("🔄 Node " + String(id) + " reset");
      return;
    }
  }
  server.send(400, "application/json", "{\"status\":\"error\",\"message\":\"Bad request\"}");
}

void handleTelegramToggle() {
  telegramEnabled = !telegramEnabled;
  String message = telegramEnabled ? "Telegram notifications ENABLED" : "Telegram notifications DISABLED";
  server.send(200, "text/plain", message);
  Serial.println("📱 " + message);
}

void handleTelegramTest() {
  String message = "🔔 <b>ทดสอบการแจ้งเตือน Telegram</b>\n\n";
  message += "ระบบแจ้งเตือนถังขยะอัจฉริยะทำงานปกติ!\n";
  message += "🌐 IP: " + WiFi.localIP().toString() + "\n";
  message += "⏰ เวลา: " + getCurrentTime() + "\n\n";
  message += "✅ <i>ระบบพร้อมรับการแจ้งเตือนเมื่อถังขยะเต็ม</i>";
  
  sendTelegramMessage(message);
  server.send(200, "text/plain", "Telegram test message sent");
  Serial.println("📱 Telegram test message sent");
}

void handleTelegramReport() {
  sendDailyReport();
  server.send(200, "text/plain", "Daily report sent to Telegram");
}

/* ===== CHECK AND SEND ALERTS ===== */
void checkAndSendAlerts() {
  static unsigned long lastAlertCheck = 0;
  static unsigned long lastDailyReport = 0;
  
  if (millis() - lastAlertCheck < 5000) {
    return;
  }
  
  globalAlertActive = false;
  
  for (int i = 1; i <= 4; i++) {
    // แดง: 80% ขึ้นไป (เปลี่ยนจาก 85%)
    if (node[i].percent >= 80 && !node[i].alertTriggered) {
      node[i].alertActive = true;
      node[i].alertTriggered = true;
      node[i].lastAlertTime = millis();
      node[i].telegramNotified = false;
      globalAlertActive = true;
      
      Serial.print("🚨 ALERT: Node ");
      Serial.print(i);
      Serial.print(" (");
      Serial.print(node[i].location);
      Serial.print(") is ");
      Serial.print(node[i].percent);
      Serial.println("% FULL!");
      
      if (telegramEnabled) {
        sendTrashAlert(i);
      }
      
      lastNotificationTime = millis();
    } 
    // เคลียร์ alert เมื่อต่ำกว่า 50% (เปลี่ยนจาก 70%)
    else if (node[i].percent < 50 && node[i].alertActive) {
      node[i].alertActive = false;
      node[i].alertTriggered = false;
      node[i].telegramNotified = false;
      Serial.print("✅ Alert cleared for Node ");
      Serial.println(i);
    }
  }
  
  if (millis() - lastDailyReport >= 86400000) {
    if (telegramEnabled) {
      sendDailyReport();
    }
    lastDailyReport = millis();
  }
  
  lastAlertCheck = millis();
}

/* ===== HELPER FUNCTIONS ===== */
String repeatString(const char* str, int n) {
  String result = "";
  for (int i = 0; i < n; i++) {
    result += str;
  }
  return result;
}

/* ===== WEB CARD ===== */
String card(int id) {
  bool online = (millis() - node[id].lastUpdate) < 10000;
  unsigned long secondsAgo = (millis() - node[id].lastUpdate) / 1000;
  
  String mapLink = "https://www.google.com/maps?q=" +
                   String(node[id].latitude, 6) + "," +
                   String(node[id].longitude, 6);

  int displayPercent = node[id].percent;

  String colorClass = "good";  // เริ่มต้นที่เขียว
  String alertBadge = "";
  String statusIcon = "🟢";
  String statusText = "ว่าง";
  String telegramBadge = "";
  
  // กำหนดสีตามเปอร์เซ็นต์ (3 สี)
  if (node[id].percent >= 80) {  // แดง: 80% ขึ้นไป
    colorClass = "alert";
    alertBadge = "<div class='alert-badge'><i class='fas fa-exclamation-triangle'></i> เต็มแล้ว!</div>";
    statusIcon = "🔴";
    statusText = "เต็มแล้ว!";
    if (node[id].telegramNotified) {
      telegramBadge = "<div class='telegram-badge'><i class='fab fa-telegram'></i> แจ้งแล้ว</div>";
    } else {
      telegramBadge = "<div class='telegram-badge pending'><i class='fab fa-telegram'></i> รอแจ้ง</div>";
    }
  } else if (node[id].percent >= 50) {  // เหลือง: 50-79%
    colorClass = "warning";
    alertBadge = "";
    statusIcon = "🟡";
    statusText = "เกือบเต็ม";
  } else {  // เขียว: 0-49%
    colorClass = "good";
    alertBadge = "";
    statusIcon = "🟢";
    statusText = "ว่าง";
  }

  String lastUpdate = "";
  if (secondsAgo < 60) {
    lastUpdate = "อัพเดท " + String(secondsAgo) + " วินาทีที่แล้ว";
  } else if (secondsAgo < 3600) {
    lastUpdate = "อัพเดท " + String(secondsAgo / 60) + " นาทีที่แล้ว";
  } else {
    lastUpdate = "อัพเดท " + String(secondsAgo / 3600) + " ชั่วโมงที่แล้ว";
  }

  String connectionInfo = "";
  if (id == 1) connectionInfo = "<small class='connection-label'><i class='fas fa-microchip'></i> เซ็นเซอร์ในตัว (HC-SR04)</small>";

  String actionButtons = "";
  if (node[id].percent >= 80) {  // แสดงปุ่มเมื่อเต็ม (80% ขึ้นไป)
    actionButtons = 
      "<div class='action-buttons'>"
      "<button class='action-btn reset-btn' onclick='resetNode(" + String(id) + ")'><i class='fas fa-redo'></i> รีเซ็ต</button>"
      "<button class='action-btn clear-btn' onclick='clearNodeAlert(" + String(id) + ")'><i class='fas fa-check'></i> จัดการแล้ว</button>"
      "<button class='action-btn telegram-btn' onclick='sendTelegramAlert(" + String(id) + ")'><i class='fab fa-telegram'></i> ส่งแจ้งเตือน</button>"
      "</div>";
  }

  return
    "<div class='card " + String(node[id].alertActive ? "alert-card" : "") + "' id='node-card-" + String(id) + "'>" +
    alertBadge +
    telegramBadge +
    "<div class='card-header'>"
    "<h3><i class='fas fa-trash-alt'></i> " + String(node[id].location) + "</h3>"
    + connectionInfo +
    "</div>"
    "<div class='node-info'>"
    "<div class='node-id'><i class='fas fa-microchip'></i> Node " + String(id) + "</div>"
    "<div class='status-display'>"
    "<span class='status-icon'>" + statusIcon + "</span>"
    "<span class='status-text'>" + statusText + "</span>"
    "</div>"
    "</div>"
    
    "<div class='progress-container'>"
    "<div class='progress-labels'>"
    "<span>ระดับขยะ:</span>"
    "<span class='percent-display'>" + String(node[id].percent) + "%</span>"
    "</div>"
    "<div class='progress-bar'>"
    "<div class='progress-fill " + colorClass + "' style='width:" + String(displayPercent > 100 ? 100 : displayPercent) + "%'></div>"
    "</div>"
    "<div class='progress-markers'>"
    "<span>0%</span><span>50%</span><span>80%</span><span>100%</span>"
    "</div>"
    "<div class='progress-legend'>"
    "<div class='legend-item good'><div class='legend-color good'></div>ว่าง (0-49%)</div>"
    "<div class='legend-item warning'><div class='legend-color warning'></div>เกือบเต็ม (50-79%)</div>"
    "<div class='legend-item alert'><div class='legend-color alert'></div>เต็มแล้ว (80-100%)</div>"
    "</div>"
    "</div>"
    
    "<div class='card-details'>"
    "<div class='detail-row'>"
    "<i class='fas fa-map-marker-alt'></i>"
    "<span>พิกัด: " + String(node[id].latitude, 6) + ", " + String(node[id].longitude, 6) + "</span>"
    "</div>"
    "<div class='detail-row'>"
    "<i class='fas fa-clock'></i>"
    "<span>" + lastUpdate + "</span>"
    "</div>"
    "<div class='detail-row'>"
    "<i class='fas fa-satellite-dish'></i>"
    "<span class='connection-status " + String(online?"online":"offline") + "'>" + (online?"ออนไลน์":"ออฟไลน์") + "</span>"
    "</div>"
    "<div class='detail-row'>"
    "<i class='fas fa-sensor'></i>"
    "<span>เซ็นเซอร์: HC-SR04</span>"
    "</div>"
    "</div>"
    
    + actionButtons +
    
    "<div class='card-footer'>"
    "<a href='" + mapLink + "' target='_blank' class='map-link'><i class='fas fa-directions'></i> นำทาง</a>"
    "<button class='info-btn' onclick='showNodeDetails(" + String(id) + ")'><i class='fas fa-info-circle'></i> รายละเอียด</button>"
    "</div>"
    "</div>";
}

/* ===== WEB ROOT ===== */
void handleRoot() {
  // นับจำนวนถังตามระดับใหม่
  int fullBins = 0;     // แดง 80% ขึ้น
  int warningBins = 0;  // เหลือง 50-79%
  int totalPercent = 0;
  
  for (int i = 1; i <= 4; i++) {
    totalPercent += node[i].percent;
    if (node[i].percent >= 80) fullBins++;
    else if (node[i].percent >= 50) warningBins++;
  }
  
  int avgPercent = totalPercent / 4;
  
  String systemStatus = "ปกติ";
  String statusColor = "#27ae60";  // เขียว
  String statusIcon = "🟢";
  
  if (fullBins > 0) {
    systemStatus = "มี " + String(fullBins) + " ถังเต็ม";
    statusColor = "#ff3838";  // แดง
    statusIcon = "🔴";
  } else if (warningBins > 0) {
    systemStatus = "มี " + String(warningBins) + " ถังเกือบเต็ม";
    statusColor = "#f39c12";  // เหลือง
    statusIcon = "🟡";
  }

  String telegramStatus = telegramEnabled ? 
    "<span style='color:#27ae60'><i class='fab fa-telegram'></i> เปิดใช้งาน</span>" : 
    "<span style='color:#e74c3c'><i class='fab fa-telegram'></i> ปิดใช้งาน</span>";

  String html =
  "<!DOCTYPE html><html><head>"
  "<meta charset='UTF-8'>"
  "<meta name='viewport' content='width=device-width, initial-scale=1.0'>"
  "<title>ระบบจัดการถังขยะอัจฉริยะ</title>"
  "<link rel='stylesheet' href='https://cdnjs.cloudflare.com/ajax/libs/font-awesome/6.0.0/css/all.min.css'>"
  "<style>"
  "* { margin: 0; padding: 0; box-sizing: border-box; }"
  
  "body {"
  "  font-family: 'Segoe UI', 'Prompt', sans-serif;"
  "  background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);"
  "  min-height: 100vh;"
  "  padding: 20px;"
  "  color: #333;"
  "}"
  
  ".container {"
  "  max-width: 1400px;"
  "  margin: 0 auto;"
  "}"
  
  "/* Header Styles */"
  ".header {"
  "  background: rgba(255, 255, 255, 0.95);"
  "  border-radius: 20px;"
  "  padding: 25px;"
  "  margin-bottom: 30px;"
  "  box-shadow: 0 10px 30px rgba(0, 0, 0, 0.1);"
  "  backdrop-filter: blur(10px);"
  "}"
  
  ".header-content {"
  "  display: flex;"
  "  justify-content: space-between;"
  "  align-items: center;"
  "  flex-wrap: wrap;"
  "  gap: 20px;"
  "}"
  
  ".title-section h1 {"
  "  color: #2c3e50;"
  "  margin-bottom: 10px;"
  "  font-size: 28px;"
  "}"
  
  ".title-section p {"
  "  color: #7f8c8d;"
  "  font-size: 14px;"
  "}"
  
  ".stats-section {"
  "  display: flex;"
  "  gap: 20px;"
  "  flex-wrap: wrap;"
  "}"
  
  ".stat-item {"
  "  background: #f8f9fa;"
  "  padding: 15px 20px;"
  "  border-radius: 12px;"
  "  text-align: center;"
  "  min-width: 120px;"
  "}"
  
  ".stat-value {"
  "  font-size: 28px;"
  "  font-weight: bold;"
  "  color: #2c3e50;"
  "}"
  
  ".stat-label {"
  "  font-size: 12px;"
  "  color: #7f8c8d;"
  "  margin-top: 5px;"
  "}"
  
  ".system-status {"
  "  background: " + String(statusColor) + ";"
  "  color: white;"
  "  padding: 12px 25px;"
  "  border-radius: 12px;"
  "  font-weight: bold;"
  "  display: flex;"
  "  align-items: center;"
  "  gap: 10px;"
  "}"
  
  "/* Controls */"
  ".controls-section {"
  "  background: rgba(255, 255, 255, 0.95);"
  "  border-radius: 20px;"
  "  padding: 20px;"
  "  margin-bottom: 30px;"
  "  box-shadow: 0 10px 30px rgba(0, 0, 0, 0.1);"
  "}"
  
  ".controls-title {"
  "  margin-bottom: 15px;"
  "  color: #2c3e50;"
  "  font-size: 18px;"
  "}"
  
  ".controls-grid {"
  "  display: grid;"
  "  grid-template-columns: repeat(auto-fit, minmax(200px, 1fr));"
  "  gap: 15px;"
  "}"
  
  ".control-btn {"
  "  background: #3498db;"
  "  color: white;"
  "  border: none;"
  "  padding: 12px 20px;"
  "  border-radius: 10px;"
  "  cursor: pointer;"
  "  font-size: 14px;"
  "  font-weight: 500;"
  "  display: flex;"
  "  align-items: center;"
  "  justify-content: center;"
  "  gap: 8px;"
  "  transition: all 0.3s;"
  "}"
  
  ".control-btn:hover {"
  "  transform: translateY(-2px);"
  "  box-shadow: 0 5px 15px rgba(52, 152, 219, 0.3);"
  "}"
  
  ".control-btn.danger { background: #ff3838; }"
  ".control-btn.danger:hover { box-shadow: 0 5px 15px rgba(255, 56, 56, 0.3); }"
  ".control-btn.warning { background: #f39c12; }"
  ".control-btn.warning:hover { box-shadow: 0 5px 15px rgba(243, 156, 18, 0.3); }"
  ".control-btn.success { background: #27ae60; }"
  ".control-btn.success:hover { box-shadow: 0 5px 15px rgba(39, 174, 96, 0.3); }"
  ".control-btn.telegram { background: #0088cc; }"
  ".control-btn.telegram:hover { box-shadow: 0 5px 15px rgba(0, 136, 204, 0.3); }"
  
  "/* Cards Grid */"
  ".cards-grid {"
  "  display: grid;"
  "  grid-template-columns: repeat(auto-fit, minmax(350px, 1fr));"
  "  gap: 25px;"
  "  margin-bottom: 30px;"
  "}"
  
  "/* Card Styles */"
  ".card {"
  "  background: rgba(255, 255, 255, 0.95);"
  "  border-radius: 20px;"
  "  padding: 25px;"
  "  box-shadow: 0 10px 30px rgba(0, 0, 0, 0.1);"
  "  transition: all 0.3s;"
  "  position: relative;"
  "  overflow: hidden;"
  "}"
  
  ".card:hover {"
  "  transform: translateY(-5px);"
  "  box-shadow: 0 15px 40px rgba(0, 0, 0, 0.15);"
  "}"
  
  ".alert-card {"
  "  border: 3px solid #ff3838;"
  "  animation: pulse 2s infinite;"
  "}"
  
  ".alert-badge {"
  "  position: absolute;"
  "  top: 15px;"
  "  right: 15px;"
  "  background: #ff3838;"
  "  color: white;"
  "  padding: 8px 15px;"
  "  border-radius: 20px;"
  "  font-size: 12px;"
  "  font-weight: bold;"
  "  display: flex;"
  "  align-items: center;"
  "  gap: 5px;"
  "  animation: pulse 1s infinite;"
  "  z-index: 1;"
  "}"
  
  ".telegram-badge {"
  "  position: absolute;"
  "  top: 15px;"
  "  right: 120px;"
  "  background: #0088cc;"
  "  color: white;"
  "  padding: 8px 12px;"
  "  border-radius: 20px;"
  "  font-size: 11px;"
  "  font-weight: bold;"
  "  display: flex;"
  "  align-items: center;"
  "  gap: 5px;"
  "  z-index: 1;"
  "}"
  
  ".telegram-badge.pending {"
  "  background: #f39c12;"
  "}"
  
  ".card-header {"
  "  margin-bottom: 20px;"
  "}"
  
  ".card-header h3 {"
  "  color: #2c3e50;"
  "  font-size: 20px;"
  "  margin-bottom: 5px;"
  "  display: flex;"
  "  align-items: center;"
  "  gap: 10px;"
  "}"
  
  ".connection-label {"
  "  background: #e8f4fc;"
  "  color: #3498db;"
  "  padding: 4px 10px;"
  "  border-radius: 12px;"
  "  font-size: 12px;"
  "  display: inline-flex;"
  "  align-items: center;"
  "  gap: 5px;"
  "}"
  
  ".node-info {"
  "  display: flex;"
  "  justify-content: space-between;"
  "  align-items: center;"
  "  margin-bottom: 20px;"
  "}"
  
  ".node-id {"
  "  background: #e8f4fc;"
  "  color: #3498db;"
  "  padding: 6px 12px;"
  "  border-radius: 15px;"
  "  font-size: 13px;"
  "  font-weight: 500;"
  "  display: inline-flex;"
  "  align-items: center;"
  "  gap: 6px;"
  "}"
  
  ".status-display {"
  "  display: flex;"
  "  align-items: center;"
  "  gap: 8px;"
  "}"
  
  ".status-icon { font-size: 18px; }"
  ".status-text { font-size: 14px; font-weight: 500; }"
  
  "/* Progress Bar */"
  ".progress-container {"
  "  margin-bottom: 25px;"
  "}"
  
  ".progress-labels {"
  "  display: flex;"
  "  justify-content: space-between;"
  "  align-items: center;"
  "  margin-bottom: 8px;"
  "  font-size: 14px;"
  "}"
  
  ".percent-display {"
  "  font-size: 24px;"
  "  font-weight: bold;"
  "  color: #2c3e50;"
  "}"
  
  ".progress-bar {"
  "  height: 20px;"
  "  background: #ecf0f1;"
  "  border-radius: 10px;"
  "  overflow: hidden;"
  "  margin-bottom: 5px;"
  "}"
  
  ".progress-fill {"
  "  height: 100%;"
  "  border-radius: 10px;"
  "  transition: width 0.5s;"
  "}"
  
  ".progress-fill.good { background: linear-gradient(90deg, #2ecc71, #27ae60); }"
  ".progress-fill.warning { background: linear-gradient(90deg, #f39c12, #e67e22); }"
  ".progress-fill.alert { background: linear-gradient(90deg, #ff3838, #ff0000); animation: pulse 1s infinite; }"
  
  ".progress-markers {"
  "  display: flex;"
  "  justify-content: space-between;"
  "  font-size: 12px;"
  "  color: #7f8c8d;"
  "}"
  
  ".progress-legend {"
  "  display: flex;"
  "  justify-content: space-between;"
  "  margin-top: 10px;"
  "  font-size: 11px;"
  "  color: #7f8c8d;"
  "}"
  
  ".legend-item {"
  "  display: flex;"
  "  align-items: center;"
  "  gap: 5px;"
  "}"
  
  ".legend-color {"
  "  width: 12px;"
  "  height: 12px;"
  "  border-radius: 3px;"
  "}"
  
  ".legend-color.good { background: #27ae60; }"
  ".legend-color.warning { background: #f39c12; }"
  ".legend-color.alert { background: #ff3838; }"
  
  "/* Card Details */"
  ".card-details {"
  "  margin-bottom: 20px;"
  "}"
  
  ".detail-row {"
  "  display: flex;"
  "  align-items: center;"
  "  gap: 10px;"
  "  margin-bottom: 10px;"
  "  font-size: 14px;"
  "}"
  
  ".detail-row i {"
  "  color: #3498db;"
  "  width: 16px;"
  "}"
  
  ".connection-status {"
  "  padding: 3px 10px;"
  "  border-radius: 12px;"
  "  font-size: 12px;"
  "  font-weight: 500;"
  "}"
  
  ".connection-status.online { background: #d5f4e6; color: #27ae60; }"
  ".connection-status.offline { background: #fdeaea; color: #e74c3c; }"
  
  "/* Action Buttons */"
  ".action-buttons {"
  "  display: flex;"
  "  gap: 10px;"
  "  margin-bottom: 20px;"
  "}"
  
  ".action-btn {"
  "  flex: 1;"
  "  padding: 10px;"
  "  border: none;"
  "  border-radius: 10px;"
  "  cursor: pointer;"
  "  font-size: 14px;"
  "  font-weight: 500;"
  "  display: flex;"
  "  align-items: center;"
  "  justify-content: center;"
  "  gap: 8px;"
  "  transition: all 0.3s;"
  "}"
  
  ".reset-btn {"
  "  background: #f8f9fa;"
  "  color: #3498db;"
  "  border: 1px solid #3498db;"
  "}"
  
  ".reset-btn:hover { background: #e8f4fc; }"
  
  ".clear-btn {"
  "  background: #27ae60;"
  "  color: white;"
  "}"
  
  ".clear-btn:hover { background: #229954; }"
  
  ".telegram-btn {"
  "  background: #0088cc;"
  "  color: white;"
  "}"
  
  ".telegram-btn:hover { background: #0077b3; }"
  
  "/* Card Footer */"
  ".card-footer {"
  "  display: flex;"
  "  gap: 10px;"
  "}"
  
  ".map-link, .info-btn {"
  "  flex: 1;"
  "  text-align: center;"
  "  padding: 10px;"
  "  border-radius: 10px;"
  "  text-decoration: none;"
  "  font-size: 14px;"
  "  font-weight: 500;"
  "  transition: all 0.3s;"
  "  display: flex;"
  "  align-items: center;"
  "  justify-content: center;"
  "  gap: 8px;"
  "}"
  
  ".map-link {"
  "  background: #3498db;"
  "  color: white;"
  "}"
  
  ".map-link:hover {"
  "  background: #2980b9;"
  "  transform: translateY(-2px);"
  "}"
  
  ".info-btn {"
  "  background: #f8f9fa;"
  "  color: #7f8c8d;"
  "  border: 1px solid #ddd;"
  "  cursor: pointer;"
  "}"
  
  ".info-btn:hover {"
  "  background: #e8e8e8;"
  "  transform: translateY(-2px);"
  "}"
  
  "/* Footer */"
  ".footer {"
  "  text-align: center;"
  "  color: white;"
  "  margin-top: 40px;"
  "  padding: 20px;"
  "  font-size: 14px;"
  "}"
  
  ".footer-info {"
  "  display: flex;"
  "  justify-content: center;"
  "  gap: 30px;"
  "  margin-bottom: 10px;"
  "  flex-wrap: wrap;"
  "}"
  
  "/* Notification */"
  ".notification {"
  "  position: fixed;"
  "  top: 20px;"
  "  right: 20px;"
  "  background: #ff3838;"
  "  color: white;"
  "  padding: 20px 25px;"
  "  border-radius: 15px;"
  "  box-shadow: 0 10px 30px rgba(255, 56, 56, 0.3);"
  "  z-index: 1000;"
  "  animation: slideIn 0.5s, pulse 2s infinite;"
  "  max-width: 400px;"
  "  display: none;"
  "}"
  
  ".notification-content {"
  "  display: flex;"
  "  align-items: center;"
  "  gap: 15px;"
  "}"
  
  ".notification-icon { font-size: 28px; }"
  
  ".notification-text h4 {"
  "  margin: 0 0 5px 0;"
  "  font-size: 16px;"
  "}"
  
  ".notification-text p {"
  "  margin: 0;"
  "  font-size: 14px;"
  "  opacity: 0.9;"
  "}"
  
  ".close-notification {"
  "  background: none;"
  "  border: none;"
  "  color: white;"
  "  font-size: 20px;"
  "  cursor: pointer;"
  "  padding: 0;"
  "  margin-left: 10px;"
  "}"
  
  "/* Animations */"
  "@keyframes pulse {"
  "  0% { box-shadow: 0 0 0 0 rgba(255, 56, 56, 0.7); }"
  "  70% { box-shadow: 0 0 0 15px rgba(255, 56, 56, 0); }"
  "  100% { box-shadow: 0 0 0 0 rgba(255, 56, 56, 0); }"
  "}"
  
  "@keyframes slideIn {"
  "  from { transform: translateX(100%); opacity: 0; }"
  "  to { transform: translateX(0); opacity: 1; }"
  "}"
  
  "/* Responsive */"
  "@media (max-width: 768px) {"
  "  .cards-grid { grid-template-columns: 1fr; }"
  "  .header-content { flex-direction: column; }"
  "  .stats-section { justify-content: center; }"
  "  .telegram-badge { display: none; }"
  "  .progress-legend { flex-direction: column; gap: 5px; }"
  "}"
  "</style>"
  "</head><body>"
  
  "<div class='notification' id='notification'>"
  "  <div class='notification-content'>"
  "    <div class='notification-icon'>🚨</div>"
  "    <div class='notification-text'>"
  "      <h4 id='notificationTitle'></h4>"
  "      <p id='notificationMessage'></p>"
  "    </div>"
  "  </div>"
  "  <button class='close-notification' onclick='closeNotification()'>&times;</button>"
  "</div>"
  
  "<div class='container'>"
  
  "<div class='header'>"
  "<div class='header-content'>"
  "<div class='title-section'>"
  "<h1><i class='fas fa-trash-alt'></i> ระบบจัดการถังขยะอัจฉริยะ</h1>"
  "<p>สถานะการใช้งานเรียลไทม์ • อัพเดทอัตโนมัติ • " + telegramStatus + " • เซ็นเซอร์: HC-SR04</p>"
  "</div>"
  "<div class='stats-section'>"
  "<div class='stat-item'>"
  "<div class='stat-value'>" + String(avgPercent) + "%</div>"
  "<div class='stat-label'>ระดับขยะเฉลี่ย</div>"
  "</div>"
  "<div class='stat-item'>"
  "<div class='stat-value'>" + String(fullBins) + "</div>"
  "<div class='stat-label'>ถังที่เต็มแล้ว (≥80%)</div>"
  "</div>"
  "<div class='stat-item'>"
  "<div class='stat-value'>4</div>"
  "<div class='stat-label'>จำนวนถังทั้งหมด</div>"
  "</div>"
  "<div class='system-status'>"
  "<span class='status-icon'>" + statusIcon + "</span>"
  "<span>" + systemStatus + "</span>"
  "</div>"
  "</div>"
  "</div>"
  "</div>"
  
  "<div class='controls-section'>"
  "<h3 class='controls-title'><i class='fas fa-cogs'></i> การควบคุมระบบ</h3>"
  "<div class='controls-grid'>"
  "<button class='control-btn' onclick='toggleSimulator()'>"
  "<i class='fas fa-play'></i> เปิด/ปิด Simulator"
  "</button>"
  "<button class='control-btn warning' onclick='testAlert()'>"
  "<i class='fas fa-bell'></i> ทดสอบการแจ้งเตือน"
  "</button>"
  "<button class='control-btn danger' onclick='testFullAlert()'>"
  "<i class='fas fa-exclamation-triangle'></i> ทดสอบถังเต็ม (80%)"
  "</button>"
  "<button class='control-btn telegram' onclick='toggleTelegram()'>"
  "<i class='fab fa-telegram'></i> เปิด/ปิด Telegram"
  "</button>"
  "<button class='control-btn telegram' onclick='testTelegram()'>"
  "<i class='fab fa-telegram'></i> ทดสอบ Telegram"
  "</button>"
  "<button class='control-btn telegram' onclick='sendDailyReport()'>"
  "<i class='fas fa-chart-bar'></i> ส่งรายงาน"
  "</button>"
  "<button class='control-btn success' onclick='clearAllAlerts()'>"
  "<i class='fas fa-check-circle'></i> เคลียร์การแจ้งเตือน"
  "</button>"
  "<button class='control-btn' onclick='refreshData()'>"
  "<i class='fas fa-sync-alt'></i> รีเฟรช"
  "</button>"
  "</div>"
  "</div>"
  
  "<div class='cards-grid'>";

  for (int i = 1; i <= 4; i++) {
    html += card(i);
  }

  html += 
    "</div>"
    
    "<div class='footer'>"
    "<div class='footer-info'>"
    "<span><i class='fas fa-wifi'></i> IP: " + WiFi.localIP().toString() + "</span>"
    "<span><i class='fas fa-clock'></i> อัพเดทล่าสุด: <span id='updateTime'>0</span> วินาทีที่แล้ว</span>"
    "<span><i class='fab fa-telegram'></i> Telegram: " + (telegramEnabled ? "เปิด" : "ปิด") + "</span>"
    "<span><i class='fas fa-sensor'></i> เซ็นเซอร์: HC-SR04</span>"
    "</div>"
    "<p>ระบบจัดการถังขยะอัจฉริยะ • © 2024 Smart Trash Management System • ระดับสี: 🟢0-49% 🟡50-79% 🔴80-100%</p>"
    "</div>"
    
    "</div>"
    
    "<script>"
    "let lastUpdateTime = 0;"
    "let notificationTimeout = null;"
    "let alertHistory = [];"
    ""
    "function showNotification(title, message) {"
    "  const notification = document.getElementById('notification');"
    "  const titleEl = document.getElementById('notificationTitle');"
    "  const messageEl = document.getElementById('notificationMessage');"
    "  "
    "  titleEl.textContent = title;"
    "  messageEl.textContent = message;"
    "  notification.style.display = 'block';"
    "  "
    "  playNotificationSound();"
    "  "
    "  if (notificationTimeout) clearTimeout(notificationTimeout);"
    "  notificationTimeout = setTimeout(() => {"
    "    notification.style.display = 'none';"
    "  }, 10000);"
    "}"
    ""
    "function closeNotification() {"
    "  document.getElementById('notification').style.display = 'none';"
    "  if (notificationTimeout) clearTimeout(notificationTimeout);"
    "}"
    ""
    "function playNotificationSound() {"
    "  try {"
    "    const audio = new Audio('https://assets.mixkit.co/sfx/preview/mixkit-alarm-digital-clock-beep-989.mp3');"
    "    audio.volume = 0.5;"
    "    audio.play();"
    "  } catch(e) {"
    "    console.log('Could not play sound');"
    "  }"
    "}"
    ""
    "function updateData() {"
    "  fetch('/api')"
    "    .then(response => response.json())"
    "    .then(data => {"
    "      let hasNewAlert = false;"
    "      let newAlertNode = null;"
    "      let fullBins = 0;"
    "      "
    "      data.forEach(node => {"
    "        const card = document.getElementById('node-card-' + node.id);"
    "        if (card) {"
    "          const percent = node.percent > 100 ? 100 : node.percent;"
    "          card.querySelector('.progress-fill').style.width = percent + '%';"
    "          card.querySelector('.percent-display').textContent = node.percent + '%';"
    "          "
    "          // กำหนดสีตามเปอร์เซ็นต์ใหม่ (3 สี)"
    "          let colorClass = 'good';"
    "          let statusIcon = '🟢';"
    "          let statusText = 'ว่าง';"
    "          "
    "          if (node.percent >= 80) {"  // แดง: 80% ขึ้น
    "            fullBins++;"
    "            colorClass = 'alert';"
    "            statusIcon = '🔴';"
    "            statusText = 'เต็มแล้ว!';"
    "            card.classList.add('alert-card');"
    "            "
    "            let telegramBadge = card.querySelector('.telegram-badge');"
    "            if (!telegramBadge) {"
    "              telegramBadge = document.createElement('div');"
    "              telegramBadge.className = 'telegram-badge' + (node.telegramNotified ? '' : ' pending');"
    "              telegramBadge.innerHTML = '<i class=\"fab fa-telegram\"></i> ' + (node.telegramNotified ? 'แจ้งแล้ว' : 'รอแจ้ง');"
    "              card.prepend(telegramBadge);"
    "            } else {"
    "              telegramBadge.className = 'telegram-badge' + (node.telegramNotified ? '' : ' pending');"
    "              telegramBadge.innerHTML = '<i class=\"fab fa-telegram\"></i> ' + (node.telegramNotified ? 'แจ้งแล้ว' : 'รอแจ้ง');"
    "            }"
    "            "
    "            if (node.alertTriggered && !alertHistory.includes(node.id + '-' + node.percent)) {"
    "              hasNewAlert = true;"
    "              newAlertNode = node;"
    "              alertHistory.push(node.id + '-' + node.percent);"
    "            }"
    "          } else if (node.percent >= 50) {"  // เหลือง: 50-79%
    "            colorClass = 'warning';"
    "            statusIcon = '🟡';"
    "            statusText = 'เกือบเต็ม';"
    "            card.classList.remove('alert-card');"
    "            "
    "            const telegramBadge = card.querySelector('.telegram-badge');"
    "            if (telegramBadge) telegramBadge.remove();"
    "          } else {"  // เขียว: 0-49%
    "            colorClass = 'good';"
    "            statusIcon = '🟢';"
    "            statusText = 'ว่าง';"
    "            card.classList.remove('alert-card');"
    "            "
    "            const telegramBadge = card.querySelector('.telegram-badge');"
    "            if (telegramBadge) telegramBadge.remove();"
    "          }"
    "          "
    "          card.querySelector('.progress-fill').className = 'progress-fill ' + colorClass;"
    "          card.querySelector('.status-icon').textContent = statusIcon;"
    "          card.querySelector('.status-text').textContent = statusText;"
    "          "
    "          const statusEl = card.querySelector('.connection-status');"
    "          statusEl.textContent = node.online ? 'ออนไลน์' : 'ออฟไลน์';"
    "          statusEl.className = 'connection-status ' + (node.online ? 'online' : 'offline');"
    "          "
    "          const secondsAgo = Math.floor((Date.now() - node.lastUpdate) / 1000);"
    "          const timeEl = card.querySelector('.detail-row:nth-child(2) span');"
    "          if (secondsAgo < 60) {"
    "            timeEl.textContent = 'อัพเดท ' + secondsAgo + ' วินาทีที่แล้ว';"
    "          } else if (secondsAgo < 3600) {"
    "            timeEl.textContent = 'อัพเดท ' + Math.floor(secondsAgo / 60) + ' นาทีที่แล้ว';"
    "          } else {"
    "            timeEl.textContent = 'อัพเดท ' + Math.floor(secondsAgo / 3600) + ' ชั่วโมงที่แล้ว';"
    "          }"
    "        }"
    "      });"
    "      "
    "      document.querySelector('.stat-item:nth-child(1) .stat-value').textContent = "
    "        Math.floor(data.reduce((sum, node) => sum + node.percent, 0) / data.length) + '%';"
    "      document.querySelector('.stat-item:nth-child(2) .stat-value').textContent = fullBins;"
    "      document.querySelector('.stat-item:nth-child(2) .stat-label').textContent = 'ถังที่เต็มแล้ว (≥80%)';"
    "      "
    "      const statusEl = document.querySelector('.system-status');"
    "      if (fullBins > 0) {"
    "        statusEl.style.background = '#ff3838';"
    "        statusEl.innerHTML = '<span class=\"status-icon\">🔴</span><span>มี ' + fullBins + ' ถังเต็ม (≥80%)</span>';"
    "      } else if (data.some(n => n.percent >= 50)) {"
    "        statusEl.style.background = '#f39c12';"
    "        statusEl.innerHTML = '<span class=\"status-icon\">🟡</span><span>มีถังเกือบเต็ม (50-79%)</span>';"
    "      } else {"
    "        statusEl.style.background = '#27ae60';"
    "        statusEl.innerHTML = '<span class=\"status-icon\">🟢</span><span>ระบบปกติ (0-49%)</span>';"
    "      }"
    "      "
    "      if (hasNewAlert && newAlertNode) {"
    "        setTimeout(() => {"
    "          showNotification("
    "            '🚨 ถังขยะเต็มแล้ว! (≥80%)',"
    "            'ถังขยะที่ ' + newAlertNode.location + ' เต็มแล้ว ' + newAlertNode.percent + '% โปรดรีบดำเนินการเก็บขยะ'"
    "          );"
    "        }, 500);"
    "      }"
    "      "
    "      lastUpdateTime = Date.now();"
    "      document.getElementById('updateTime').textContent = '0';"
    "    })"
    "    .catch(error => console.error('Error:', error));"
    "}"
    ""
    "function toggleSimulator() {"
    "  fetch('/simulate')"
    "    .then(response => response.text())"
    "    .then(text => {"
    "      alert('สถานะ Simulator: ' + text);"
    "      updateData();"
    "    });"
    "}"
    ""
    "function testAlert() {"
    "  const randomNode = Math.floor(Math.random() * 4) + 1;"
    "  const testPercent = 85;"  // ใช้ 85% สำหรับการทดสอบ
    "  "
    "  fetch('/update?id=' + randomNode + '&percent=' + testPercent)"
    "    .then(() => {"
    "      showNotification('🔔 ทดสอบการแจ้งเตือน', 'กำลังทดสอบการแจ้งเตือนสำหรับ Node ' + randomNode);"
    "      setTimeout(updateData, 1000);"
    "    });"
    "}"
    ""
    "function testFullAlert() {"
    "  const testPercent = 85;"
    "  const randomNode = Math.floor(Math.random() * 4) + 1;"
    "  "
    "  fetch('/update?id=' + randomNode + '&percent=' + testPercent)"
    "    .then(() => {"
    "      showNotification("
    "        '🚨 ทดสอบ: ถังขยะเต็มแล้ว!',"
    "        'ถังขยะหมายเลข ' + randomNode + ' เต็มแล้ว ' + testPercent + '% (สถานะแดง) โปรดรีบดำเนินการเก็บขยะ'"
    "      );"
    "      setTimeout(updateData, 1000);"
    "    });"
    "}"
    ""
    "function toggleTelegram() {"
    "  fetch('/telegramtoggle')"
    "    .then(response => response.text())"
    "    .then(text => {"
    "      alert('สถานะ Telegram: ' + text);"
    "      updateData();"
    "    });"
    "}"
    ""
    "function testTelegram() {"
    "  fetch('/telegramtest')"
    "    .then(response => response.text())"
    "    .then(text => {"
    "      alert('Telegram: ' + text);"
    "    });"
    "}"
    ""
    "function sendDailyReport() {"
    "  fetch('/telegramreport')"
    "    .then(response => response.text())"
    "    .then(text => {"
    "      alert('Telegram Report: ' + text);"
    "    });"
    "}"
    ""
    "function sendTelegramAlert(nodeId) {"
    "  if (confirm('ส่งแจ้งเตือนผ่าน Telegram สำหรับถังขยะหมายเลข ' + nodeId + ' ใช่หรือไม่?')) {"
    "    fetch('/update?id=' + nodeId + '&percent=' + document.querySelector('#node-card-' + nodeId + ' .percent-display').textContent.replace('%', ''))"
    "      .then(() => {"
    "        showNotification('📱 ส่งแจ้งเตือน Telegram', 'ส่งแจ้งเตือนสำหรับถังขยะหมายเลข ' + nodeId + ' แล้ว');"
    "        setTimeout(updateData, 1000);"
    "      });"
    "  }"
    "}"
    ""
    "function clearAllAlerts() {"
    "  if (confirm('คุณต้องการเคลียร์การแจ้งเตือนทั้งหมดใช่หรือไม่?')) {"
    "    fetch('/clearalerts')"
    "      .then(() => {"
    "        showNotification('✅ เคลียร์การแจ้งเตือน', 'เคลียร์การแจ้งเตือนทั้งหมดแล้ว');"
    "        alertHistory = [];"
    "        updateData();"
    "      });"
    "  }"
    "}"
    ""
    "function resetNode(nodeId) {"
    "  if (confirm('คุณต้องการรีเซ็ตถังขยะหมายเลข ' + nodeId + ' ใช่หรือไม่?')) {"
    "    fetch('/resetnode?id=' + nodeId)"
    "      .then(() => {"
    "        showNotification('🔄 รีเซ็ตถังขยะ', 'รีเซ็ตถังขยะหมายเลข ' + nodeId + ' แล้ว');"
    "        updateData();"
    "      });"
    "  }"
    "}"
    ""
    "function clearNodeAlert(nodeId) {"
    "  if (confirm('ยืนยันว่าจัดการถังขยะหมายเลข ' + nodeId + ' แล้วใช่หรือไม่?')) {"
    "    fetch('/update?id=' + nodeId + '&percent=30')"  // ตั้งค่าเป็น 30% (สถานะเขียว)
    "      .then(() => {"
    "        showNotification('✅ จัดการถังขยะแล้ว', 'บันทึกการจัดการถังขยะหมายเลข ' + nodeId + ' แล้ว');"
    "        updateData();"
    "      });"
    "  }"
    "}"
    ""
    "function showNodeDetails(nodeId) {"
    "  const card = document.querySelector('#node-card-' + nodeId);"
    "  let statusText = '🟢 ว่าง (0-49%)';"
    "  const percent = parseInt(card.querySelector('.percent-display').textContent);"
    "  "
    "  if (percent >= 80) {"
    "    statusText = '🔴 เต็มแล้ว (80-100%)';"
    "  } else if (percent >= 50) {"
    "    statusText = '🟡 เกือบเต็ม (50-79%)';"
    "  }"
    "  "
    "  alert('รายละเอียดถังขยะหมายเลข ' + nodeId + '\\n' +"
    "        'สถานที่: ' + card.querySelector('h3').textContent.replace('🗑️ ', '') + '\\n' +"
    "        'ระดับขยะ: ' + percent + '%\\n' +"
    "        'สถานะ: ' + statusText + '\\n' +"
    "        'เซ็นเซอร์: HC-SR04');"
    "}"
    ""
    "function refreshData() {"
    "  updateData();"
    "  showNotification('🔄 รีเฟรชข้อมูล', 'กำลังอัพเดทข้อมูลล่าสุด...');"
    "}"
    ""
    "// อัพเดทข้อมูลทุก 2 วินาที"
    "setInterval(updateData, 2000);"
    ""
    "// อัพเดทเวลาที่แล้วทุก 1 วินาที"
    "setInterval(() => {"
    "  if (lastUpdateTime > 0) {"
    "    const seconds = Math.floor((Date.now() - lastUpdateTime) / 1000);"
    "    document.getElementById('updateTime').textContent = seconds;"
    "  }"
    "}, 1000);"
    ""
    "// โหลดข้อมูลครั้งแรก"
    "window.onload = function() {"
    "  updateData();"
    "  showNotification('🚀 ระบบพร้อมใช้งาน', 'ระบบจัดการถังขยะอัจฉริยะเริ่มทำงานแล้ว (HC-SR04)');"
    "}"
    ""
    "// ปิด notification เมื่อคลิกที่พื้นหลัง"
    "document.addEventListener('click', function(event) {"
    "  const notification = document.getElementById('notification');"
    "  if (event.target === notification) {"
    "    closeNotification();"
    "  }"
    "});"
    "</script>"
    "</body></html>";
    
  server.send(200, "text/html", html);
}

/* ===== SIMULATOR ===== */
void simulateSensorData() {
  static unsigned long lastSimulation = 0;
  
  if (!simulatorEnabled || (millis() - lastSimulation < 5000)) {
    return;
  }
  
  for (int i = 2; i <= 4; i++) {
    if (millis() - node[i].lastUpdate > 30000) {
      int randomPercent = random(10, 90);
      node[i].percent = randomPercent;
      node[i].lastUpdate = millis() - random(1000, 10000);
      
      // ใช้ 80% เป็นเกณฑ์สำหรับสถานะแดง
      if (randomPercent >= 80 && !node[i].alertTriggered) {
        node[i].alertTriggered = true;
        node[i].alertActive = true;
        node[i].lastAlertTime = millis();
        node[i].telegramNotified = false;
      }
      
      Serial.print("🎲 Simulated Node ");
      Serial.print(i);
      Serial.print(": ");
      Serial.print(randomPercent);
      Serial.print("% (");
      if (randomPercent >= 80) Serial.print("🔴");
      else if (randomPercent >= 50) Serial.print("🟡");
      else Serial.print("🟢");
      Serial.println(")");
    }
  }
  
  lastSimulation = millis();
}

/* ===== SETUP ===== */
void setup() {
  Serial.begin(115200);
  delay(1000);
  
  Serial.println("\n================================================");
  Serial.println("        ระบบจัดการถังขยะอัจฉริยะ");
  Serial.println("================================================");
  Serial.println("📍 สถานที่: โรงยิม 1");
  Serial.println("📡 โหมด: Node 1 - Web Server");
  Serial.println("📱 Telegram Bot: Enabled");
  Serial.println("🔧 เซ็นเซอร์: HC-SR04");
  Serial.println("🎨 ระดับสี: 🟢0-49% 🟡50-79% 🔴80-100%");
  Serial.println("================================================\n");
  
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  digitalWrite(TRIG_PIN, LOW);
  
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  
  Serial.print("กำลังเชื่อมต่อ WiFi");
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 30) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n✅ เชื่อมต่อ WiFi สำเร็จ!");
    Serial.print("📱 ที่อยู่ IP: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("\n❌ การเชื่อมต่อ WiFi ล้มเหลว");
  }
  
  randomSeed(analogRead(0));
  
  for (int i = 1; i <= 4; i++) {
    node[i].sender = i;
    node[i].percent = 0;
    node[i].lastUpdate = millis() - 60000;
    node[i].alertActive = false;
    node[i].alertTriggered = false;
    node[i].telegramNotified = false;
    node[i].lastAlertTime = 0;
  }
  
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
  
  server.on("/", handleRoot);
  server.on("/api", handleAPI);
  server.on("/update", handleUpdate);
  server.on("/simulate", handleSimulate);
  server.on("/clearalerts", handleClearAlerts);
  server.on("/resetnode", handleResetNode);
  server.on("/telegramtoggle", handleTelegramToggle);
  server.on("/telegramtest", handleTelegramTest);
  server.on("/telegramreport", handleTelegramReport);
  server.begin();
  
  Serial.println("\n✅ เว็บเซิร์ฟเวอร์เริ่มทำงานแล้ว");
  Serial.println("🌐 เปิดเบราว์เซอร์ที่: http://" + WiFi.localIP().toString());
  Serial.println("\n🚨 ระบบแจ้งเตือน: พร้อมใช้งาน");
  Serial.println("🎨 ระดับสี: 🟢0-49% 🟡50-79% 🔴80-100%");
  Serial.println("📱 Telegram Bot: " + String(telegramEnabled ? "เปิดใช้งาน" : "ปิดใช้งาน"));
  Serial.println("🔧 เซ็นเซอร์: HC-SR04 (ความสูงถัง: " + String(BIN_HEIGHT) + "cm)");
  
  if (telegramEnabled && strlen(TELEGRAM_BOT_TOKEN) > 10 && strlen(TELEGRAM_CHAT_ID) > 5) {
    delay(2000);
    String startupMessage = "🚀 <b>ระบบจัดการถังขยะอัจฉริยะเริ่มทำงานแล้ว!</b>\n\n";
    startupMessage += "🌐 <b>IP Address:</b> " + WiFi.localIP().toString() + "\n";
    startupMessage += "📍 <b>สถานที่:</b> โรงยิม 1\n";
    startupMessage += "🔧 <b>เซ็นเซอร์:</b> HC-SR04\n";
    startupMessage += "🎨 <b>ระดับสี:</b> 🟢0-49% 🟡50-79% 🔴80-100%\n";
    startupMessage += "⏰ <b>เวลาเริ่มระบบ:</b> " + getCurrentTime() + "\n\n";
    startupMessage += "✅ <i>ระบบพร้อมรับการแจ้งเตือนเมื่อถังขยะเต็ม (≥80%)</i>";
    sendTelegramMessage(startupMessage);
  }
}

/* ===== LOOP ===== */
void loop() {
  server.handleClient();
  
  static unsigned long lastSensorUpdate = 0;
  static unsigned long lastStatus = 0;
  
  // อ่านเซนเซอร์ HC-SR04 สำหรับ Node 1 ทุก 2 วินาที
  if (millis() - lastSensorUpdate >= 2000) {
    long distance = readDistance();
    int percent = map(distance, BIN_HEIGHT, 5, 0, 100);
    percent = constrain(percent, 0, 100);
    
    // ใช้ 80% เป็นเกณฑ์สำหรับสถานะแดง
    if (percent >= 80 && !node[1].alertTriggered) {
      node[1].alertTriggered = true;
      node[1].alertActive = true;
      node[1].lastAlertTime = millis();
      node[1].telegramNotified = false;
      
      if (telegramEnabled) {
        sendTrashAlert(1);
      }
    } else if (percent < 50 && node[1].alertActive) {  // เคลียร์เมื่อต่ำกว่า 50%
      bool wasAlerted = node[1].alertActive;
      node[1].alertActive = false;
      node[1].alertTriggered = false;
      node[1].telegramNotified = false;
      
      if (wasAlerted && telegramEnabled && node[1].percent >= 80) {
        sendTrashCleared(1);
      }
    }
    
    node[1].percent = percent;
    node[1].lastUpdate = millis();
    
    if (millis() - lastSensorUpdate >= 10000) {
      Serial.print("📊 HC-SR04 Node 1: ");
      Serial.print(distance);
      Serial.print("cm = ");
      Serial.print(percent);
      Serial.print("% (");
      if (percent >= 80) Serial.print("🔴");
      else if (percent >= 50) Serial.print("🟡");
      else Serial.print("🟢");
      Serial.println(")");
    }
    
    lastSensorUpdate = millis();
  }
  
  simulateSensorData();
  checkAndSendAlerts();
  
  if (millis() - lastStatus >= 15000) {
    int alertCount = 0;
    Serial.println("\n📡 สถานะระบบ:");
    Serial.println("IP: " + WiFi.localIP().toString());
    Serial.println("Telegram: " + String(telegramEnabled ? "Enabled" : "Disabled"));
    Serial.println("เซ็นเซอร์: HC-SR04");
    Serial.println("ระดับสี: 🟢0-49% 🟡50-79% 🔴80-100%");
    
    for (int i = 1; i <= 4; i++) {
      if (node[i].percent >= 80) alertCount++;
      
      String color = "🟢";
      if (node[i].percent >= 80) color = "🔴";
      else if (node[i].percent >= 50) color = "🟡";
      
      Serial.printf("ถัง %d (%s): %d%% %s %s\n", 
        i, node[i].location, node[i].percent,
        color.c_str(),
        node[i].telegramNotified ? "📱" : "");
    }
    
    if (alertCount > 0) {
      Serial.printf("⚠️  แจ้งเตือน: มี %d ถังที่เต็มแล้ว! (≥80%%)\n", alertCount);
    }
    
    lastStatus = millis();
  }
  
  delay(10);
}