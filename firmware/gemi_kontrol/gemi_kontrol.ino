#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <HardwareSerial.h>
#include <TinyGPSPlus.h>
#include <QMC5883LCompass.h>
#include <Wire.h>

// =============================================
// WIFI BİLGİLERİNİ BURAYA YAZ
const char* WIFI_SSID = "TelefonAdi";
const char* WIFI_PASS = "TelefonSifre";
// =============================================

// L298N #1 - Tahrik motorları
#define ENA 32
#define IN1 25
#define IN2 26
#define ENB 33
#define IN3 27
#define IN4 14

// L298N #2 - Yem motorları
#define YEM_PIN 5

// LED (4 ışık paralel)
#define LED_PIN 13

// GPS UART2
#define GPS_RX 16
#define GPS_TX 17

WebServer server(80);
TinyGPSPlus gps;
QMC5883LCompass compass;
HardwareSerial gpsSerial(2);

bool ledState = false;
float gpsLat = 0, gpsLon = 0;
int gpsSats = 0;
float gpsSpeed = 0;
int heading = 0;

// ---- Motor fonksiyonları ----
void motorSol(int hiz) {
  hiz = constrain(hiz, -255, 255);
  if (hiz > 0) { digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW); }
  else if (hiz < 0) { digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH); hiz = -hiz; }
  else { digitalWrite(IN1, LOW); digitalWrite(IN2, LOW); }
  ledcWrite(ENA, hiz);
}

void motorSag(int hiz) {
  hiz = constrain(hiz, -255, 255);
  if (hiz > 0) { digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW); }
  else if (hiz < 0) { digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH); hiz = -hiz; }
  else { digitalWrite(IN3, LOW); digitalWrite(IN4, LOW); }
  ledcWrite(ENB, hiz);
}

// ---- Web endpoint'leri ----
void handleMotor() {
  motorSol(server.arg("sol").toInt());
  motorSag(server.arg("sag").toInt());
  server.send(200, "text/plain", "OK");
}

void handleIsik() {
  ledState = !ledState;
  digitalWrite(LED_PIN, ledState ? HIGH : LOW);
  server.send(200, "text/plain", ledState ? "1" : "0");
}

void handleYem() {
  digitalWrite(YEM_PIN, HIGH);
  server.send(200, "text/plain", "OK");
}

void handleDurum() {
  String json = "{";
  json += "\"lat\":" + String(gpsLat, 6) + ",";
  json += "\"lon\":" + String(gpsLon, 6) + ",";
  json += "\"sats\":" + String(gpsSats) + ",";
  json += "\"speed\":" + String(gpsSpeed, 1) + ",";
  json += "\"heading\":" + String(heading) + ",";
  json += "\"led\":" + String(ledState ? 1 : 0);
  json += "}";
  server.send(200, "application/json", json);
}

void handleRoot() {
  String html = R"rawliteral(
<!DOCTYPE html><html><head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0, user-scalable=no">
<title>Gemi Kontrol</title>
<link rel="stylesheet" href="https://unpkg.com/leaflet@1.9.4/dist/leaflet.css"/>
<script src="https://unpkg.com/leaflet@1.9.4/dist/leaflet.js"></script>
<style>
*{margin:0;padding:0;box-sizing:border-box;}
body{background:#0a0a0a;color:white;font-family:Arial,sans-serif;height:100vh;overflow:hidden;display:flex;flex-direction:column;}
#map{width:100%;height:40vh;}
#controls{padding:10px;flex:1;display:flex;flex-direction:column;gap:8px;}
.info-bar{display:flex;gap:6px;justify-content:center;flex-wrap:wrap;}
.info-item{background:#1a1a2e;padding:5px 10px;border-radius:8px;text-align:center;}
.info-label{color:#888;font-size:9px;}
.info-val{color:#00d4ff;font-weight:bold;font-size:13px;}
.btn-row{display:flex;gap:10px;}
.btn{padding:14px;border:none;border-radius:12px;font-size:14px;font-weight:bold;cursor:pointer;flex:1;}
.btn-light{background:#2a2a2a;color:white;}
.btn-light.on{background:#f59e0b;color:black;}
.btn-yem{background:#7c3aed;color:white;}
#joystick-area{display:flex;justify-content:center;flex:1;align-items:center;}
canvas#joystick{touch-action:none;}
</style></head><body>
<div id="map"></div>
<div id="controls">
<div class="info-bar">
<div class="info-item"><div class="info-label">UYDU</div><div class="info-val" id="sats">-</div></div>
<div class="info-item"><div class="info-label">HIZ</div><div class="info-val" id="speed">-</div></div>
<div class="info-item"><div class="info-label">YÖN</div><div class="info-val" id="heading">-</div></div>
<div class="info-item"><div class="info-label">LAT</div><div class="info-val" id="lat">-</div></div>
<div class="info-item"><div class="info-label">LON</div><div class="info-val" id="lon">-</div></div>
</div>
<div class="btn-row">
<button class="btn btn-light" id="btnIsik" onclick="toggleIsik()">ISIK</button>
<button class="btn btn-yem" onclick="yemAt()">YEM AT</button>
</div>
<div id="joystick-area"><canvas id="joystick" width="180" height="180"></canvas></div>
</div>
<script>
var map=L.map('map').setView([39.9,32.8],15);
L.tileLayer('https://{s}.tile.openstreetmap.org/{z}/{x}/{y}.png',{maxZoom:19}).addTo(map);
var marker=null;
var canvas=document.getElementById('joystick');
var ctx=canvas.getContext('2d');
var cx=90,cy=90,r=75,stickR=22;
var stick={x:cx,y:cy};
var touching=false,lastSend=0;
function drawJoystick(){
  ctx.clearRect(0,0,180,180);
  ctx.beginPath();ctx.arc(cx,cy,r,0,Math.PI*2);ctx.fillStyle='#1e1e1e';ctx.fill();
  ctx.strokeStyle='#333';ctx.lineWidth=2;ctx.stroke();
  ctx.beginPath();ctx.arc(stick.x,stick.y,stickR,0,Math.PI*2);ctx.fillStyle='#3b82f6';ctx.fill();
}
function getPos(e){var rect=canvas.getBoundingClientRect();var t=e.touches?e.touches[0]:e;return{x:t.clientX-rect.left,y:t.clientY-rect.top};}
function updateStick(pos){
  var dx=pos.x-cx,dy=pos.y-cy,dist=Math.sqrt(dx*dx+dy*dy);
  if(dist>r){dx=dx/dist*r;dy=dy/dist*r;}
  stick={x:cx+dx,y:cy+dy};drawJoystick();
  var now=Date.now();if(now-lastSend<80)return;lastSend=now;
  var sol=Math.round(((-dy/r)+(dx/r))*255);
  var sag=Math.round(((-dy/r)-(dx/r))*255);
  fetch('/motor?sol='+Math.max(-255,Math.min(255,sol))+'&sag='+Math.max(-255,Math.min(255,sag)));
}
canvas.addEventListener('touchstart',e=>{e.preventDefault();touching=true;updateStick(getPos(e));});
canvas.addEventListener('touchmove',e=>{e.preventDefault();if(touching)updateStick(getPos(e));});
canvas.addEventListener('touchend',e=>{e.preventDefault();touching=false;stick={x:cx,y:cy};drawJoystick();fetch('/motor?sol=0&sag=0');});
canvas.addEventListener('mousedown',e=>{touching=true;updateStick(getPos(e));});
canvas.addEventListener('mousemove',e=>{if(touching)updateStick(getPos(e));});
canvas.addEventListener('mouseup',e=>{touching=false;stick={x:cx,y:cy};drawJoystick();fetch('/motor?sol=0&sag=0');});
drawJoystick();
var isikOn=false;
function toggleIsik(){fetch('/isik').then(r=>r.text()).then(s=>{isikOn=s==='1';document.getElementById('btnIsik').className='btn btn-light'+(isikOn?' on':'');});}
function yemAt(){fetch('/yem');}
setInterval(()=>{fetch('/durum').then(r=>r.json()).then(d=>{
  document.getElementById('sats').textContent=d.sats;
  document.getElementById('speed').textContent=d.speed.toFixed(1)+'km/h';
  document.getElementById('heading').textContent=d.heading+'°';
  document.getElementById('lat').textContent=d.lat.toFixed(5);
  document.getElementById('lon').textContent=d.lon.toFixed(5);
  if(d.lat!==0){if(!marker){marker=L.marker([d.lat,d.lon]).addTo(map);map.setView([d.lat,d.lon],17);}else{marker.setLatLng([d.lat,d.lon]);}}
}).catch(()=>{});},1000);
</script></body></html>
)rawliteral";
  server.send(200, "text/html", html);
}

void setup() {
  Serial.begin(115200);
  pinMode(IN1,OUTPUT);pinMode(IN2,OUTPUT);pinMode(IN3,OUTPUT);pinMode(IN4,OUTPUT);
  digitalWrite(IN1,LOW);digitalWrite(IN2,LOW);digitalWrite(IN3,LOW);digitalWrite(IN4,LOW);
  ledcAttach(ENA,1000,8);
  ledcAttach(ENB,1000,8);
  ledcWrite(ENA,0);ledcWrite(ENB,0);
  pinMode(YEM_PIN,OUTPUT);digitalWrite(YEM_PIN,LOW);
  pinMode(LED_PIN,OUTPUT);digitalWrite(LED_PIN,LOW);
  gpsSerial.begin(9600,SERIAL_8N1,GPS_RX,GPS_TX);
  Wire.begin();
  compass.init();
  WiFi.begin(WIFI_SSID,WIFI_PASS);
  Serial.print("WiFi baglanıyor");
  int deneme = 0;
  while(WiFi.status()!=WL_CONNECTED){
    delay(500);
    Serial.print(".");
    deneme++;
    if(deneme > 20){
      Serial.println("\nHata kodu: " + String(WiFi.status()));
      Serial.println("SSID: " + String(WIFI_SSID));
      break;
    }
  }
  if(WiFi.status()==WL_CONNECTED){
    Serial.println("\nIP: "+WiFi.localIP().toString());
    MDNS.begin("gemi");
    Serial.println("Adres: http://gemi.local");
  }
  server.on("/",handleRoot);
  server.on("/motor",handleMotor);
  server.on("/isik",handleIsik);
  server.on("/yem",handleYem);
  server.on("/durum",handleDurum);
  server.begin();
}

void loop() {
  server.handleClient();
  while(gpsSerial.available())gps.encode(gpsSerial.read());
  if(gps.location.isValid()){
    gpsLat=gps.location.lat();
    gpsLon=gps.location.lng();
    gpsSats=gps.satellites.value();
    gpsSpeed=gps.speed.kmph();
  }
  compass.read();
  heading=compass.getAzimuth();
}
