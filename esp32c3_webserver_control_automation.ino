#include <WiFi.h>

/* ===== WIFI DETAILS ===== */
const char* ssid = "Airtel_prav_9223";
const char* password = "air98106";

/* ===== SERVER ===== */
WiFiServer server(80);

/* ===== DEVICE PINS ===== */
#define DEVICE1 2   // Red LED
#define DEVICE2 3   // Yellow LED
#define DEVICE3 4   // Green LED

String activeDevice = "OFF";

/* ===== FUNCTIONS ===== */
void allOff() {
  digitalWrite(DEVICE1, LOW);
  digitalWrite(DEVICE2, LOW);
  digitalWrite(DEVICE3, LOW);
  activeDevice = "OFF";
}

/* ===== SETUP ===== */
void setup() {
  Serial.begin(115200);

  pinMode(DEVICE1, OUTPUT);
  pinMode(DEVICE2, OUTPUT);
  pinMode(DEVICE3, OUTPUT);

  allOff();

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConnected!");
  Serial.print("Open this IP in browser: ");
  Serial.println(WiFi.localIP());

  server.begin();
}

/* ===== LOOP ===== */
void loop() {

  WiFiClient client = server.available();
  if (!client) return;

  String request = client.readStringUntil('\r');
  client.flush();

  if (request.indexOf("/D1ON") >= 0) {
    allOff();
    digitalWrite(DEVICE1, HIGH);
    activeDevice = "DEVICE 1 ON";
  }
  else if (request.indexOf("/D2ON") >= 0) {
    allOff();
    digitalWrite(DEVICE2, HIGH);
    activeDevice = "DEVICE 2 ON";
  }
  else if (request.indexOf("/D3ON") >= 0) {
    allOff();
    digitalWrite(DEVICE3, HIGH);
    activeDevice = "DEVICE 3 ON";
  }
  else if (request.indexOf("/ALLOFF") >= 0) {
    allOff();
  }

  client.println("HTTP/1.1 200 OK");
  client.println("Content-Type: text/html");
  client.println();
  client.println("<!DOCTYPE html>");
  client.println("<html>");

  client.println("<head>");
  client.println("<meta name='viewport' content='width=device-width, initial-scale=1'>");
  client.println("<title>ESP32-C3 Webserver Control & Automation</title>");
  client.println("</head>");

  client.println("<body style='background:black;color:white;text-align:center;font-family:Arial;'>");
  client.println("<h2>ESP32-C3 Webserver Control & Automation</h2>");
  client.print("<h3>Status: ");
  client.print(activeDevice);
  client.println("</h3>");

  client.println("<a href='/D1ON'><button style='width:140px;height:45px;'>DEVICE 1</button></a><br><br>");
  client.println("<a href='/D2ON'><button style='width:140px;height:45px;'>DEVICE 2</button></a><br><br>");
  client.println("<a href='/D3ON'><button style='width:140px;height:45px;'>DEVICE 3</button></a><br><br>");
  client.println("<a href='/ALLOFF'><button style='width:140px;height:45px;'>ALL OFF</button></a>");

  client.println("</body>");
  client.println("</html>");

  client.stop();
}
