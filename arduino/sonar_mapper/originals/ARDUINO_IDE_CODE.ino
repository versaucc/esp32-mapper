// By SciCraft

#include <WiFi.h>

// ★ Change these ★
const char* SSID     = "Your WiFi SSID";
const char* PASSWORD = "Your WiFi Password";
const int   TCP_PORT = 8888;

// --- ULN2003 pins (choose any 4 free GPIO) ---
const int IN1 = 19;
const int IN2 = 18;
const int IN3 = 5;
const int IN4 = 17;

// --- HC-SR04 pins ---
const int TRIG_PIN = 23;
const int ECHO_PIN = 22;   

// --- Stepper config ---
// 28BYJ-48 in half-step mode = 4096 steps per full revolution
const int   STEPS_PER_REV = 4096;
const int   STEPS_PER_SEND = 8;    // Steps between each sensor read + send
const int   STEP_DELAY_US  = 1200; // Microseconds between steps (lower = faster)

// Half-step sequence for 28BYJ-48 (8 phases)
const int STEP_SEQ[8][4] = {
  {1,0,0,0},
  {1,1,0,0},
  {0,1,0,0},
  {0,1,1,0},
  {0,0,1,0},
  {0,0,1,1},
  {0,0,0,1},
  {1,0,0,1}
};
int stepIndex  = 0;
long totalSteps = 0;

// --- WiFi server ---
WiFiServer server(TCP_PORT);
WiFiClient client;

bool motorRunning = false;
int direction = 1;   // 1 = forward, -1 = reverse

// ============================================================
void setup() {
  Serial.begin(115200);

  // Motor pins
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // Sensor pins
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  digitalWrite(TRIG_PIN, LOW);

  // Connect to WiFi
  Serial.print("Connecting to WiFi");
  WiFi.begin(SSID, PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected!");
  Serial.print("ESP32 IP Address: ");
  Serial.println(WiFi.localIP());   // ← Copy this IP into Processing

  // Start TCP server
  server.begin();
  Serial.print("TCP server started on port ");
  Serial.println(TCP_PORT);
}

// ============================================================
void loop() {

  // Accept new client
  if (!client || !client.connected()) {
    client = server.available();
  }

  // Read command from UI
  if (client && client.connected()) {
    if (client.available()) {

      String cmd = client.readStringUntil('\n');
      cmd.trim();

      Serial.println("Received: " + cmd);

      if (cmd == "START") {
        motorRunning = true;
        Serial.println("MOTOR START COMMAND RECEIVED");
        client.println("ACK_START");
      }

      else if (cmd == "STOP") {
        motorRunning = false;
        Serial.println("MOTOR STOP COMMAND RECEIVED");
        client.println("ACK_STOP");
      }
    }
  }

// Move motor ONLY if running
if (motorRunning) {

  for (int s = 0; s < STEPS_PER_SEND; s++) {
    doStep(direction);
  }

  totalSteps += direction * STEPS_PER_SEND;

  float angle = fmod((float)totalSteps / STEPS_PER_REV * 360.0, 360.0);

  // Fix negative angle
  if (angle < 0) angle += 360;

  // Reverse at edges
  if (angle >= 359.0) direction = -1;
  if (angle <= 1.0)   direction = 1;

  float distance = readDistance();

  if (client && client.connected()) {
    String data = String(angle, 1) + "," + String(distance, 1) + "\n";
    client.print(data);
  }

}
}

//  STEPPER — one half-step using direct GPIO (no library needed)
void doStep(int dir) {
  stepIndex = (stepIndex + dir + 8) % 8;

  digitalWrite(IN1, STEP_SEQ[stepIndex][0]);
  digitalWrite(IN2, STEP_SEQ[stepIndex][1]);
  digitalWrite(IN3, STEP_SEQ[stepIndex][2]);
  digitalWrite(IN4, STEP_SEQ[stepIndex][3]);

  delayMicroseconds(STEP_DELAY_US);
}


//  ULTRASONIC — non-blocking with 30ms timeout
//  Returns filtered distance in cm, or 0 if out of range
float readDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);  // 30ms timeout
  if (duration == 0) return 0.0;

  float cm = duration * 0.01715;
  if (cm < 5.0 || cm > 50.0) return 0.0;  // Filter outside range
  return cm;
}
