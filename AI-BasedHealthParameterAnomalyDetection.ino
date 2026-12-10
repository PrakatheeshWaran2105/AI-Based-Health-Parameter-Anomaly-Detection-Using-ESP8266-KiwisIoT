
#include <ESP8266WiFi.h>
#include <KiwisIoT.h>

// -------- WIFI CONFIGURATION --------

const char* ssid = "wifiname";
const char* pass = "wifipassword";

// -------- KIWISIOT CONFIGURATION --------

const char* topic = "dash_ID";

KiwisIoT kiwisiot(ssid, pass, topic);

// -------- PIN CONFIGURATION --------

#define IR_SENSOR D5

#define RED_LED D1
#define YELLOW_LED D2
#define GREEN_LED D6

// Most IR modules output LOW when an object is detected
#define IR_ACTIVE LOW

// -------- TIMING --------

const unsigned long GREEN_TIME = 5000;
const unsigned long YELLOW_TIME = 2000;
const unsigned long SEND_INTERVAL = 2000;

// -------- SIGNAL STATES --------

enum SignalState {
  RED,
  YELLOW,
  GREEN
};

SignalState currentState = RED;

unsigned long stateStartTime = 0;
unsigned long previousSendTime = 0;

int vehicleDetected = 0;

// -------- LED CONTROL --------

void setSignal(SignalState state) {

  digitalWrite(RED_LED, LOW);
  digitalWrite(YELLOW_LED, LOW);
  digitalWrite(GREEN_LED, LOW);

  currentState = state;
  stateStartTime = millis();

  switch (state) {

    case RED:
      digitalWrite(RED_LED, HIGH);
      Serial.println("TRAFFIC SIGNAL: RED");
      break;

    case YELLOW:
      digitalWrite(YELLOW_LED, HIGH);
      Serial.println("TRAFFIC SIGNAL: YELLOW");
      break;

    case GREEN:
      digitalWrite(GREEN_LED, HIGH);
      Serial.println("TRAFFIC SIGNAL: GREEN");
      break;
  }
}

// -------- READ IR SENSOR --------

void readVehicleSensor() {

  int sensorValue = digitalRead(IR_SENSOR);

  if (sensorValue == IR_ACTIVE) {
    vehicleDetected = 1;
  }
  else {
    vehicleDetected = 0;
  }
}

// -------- TRAFFIC CONTROL --------

void controlTraffic() {

  unsigned long currentTime = millis();

  switch (currentState) {

    case RED:

      // Vehicle detected: allow traffic
      if (vehicleDetected == 1) {
        setSignal(GREEN);
      }

      break;

    case GREEN:

      if (currentTime - stateStartTime >= GREEN_TIME) {
        setSignal(YELLOW);
      }

      break;

    case YELLOW:

      if (currentTime - stateStartTime >= YELLOW_TIME) {
        setSignal(RED);
      }

      break;
  }
}

// -------- SEND DATA TO KIWISIOT --------

void sendToKiwisIoT() {

  // Channel 0: Vehicle detection
  String vehicleData = String(vehicleDetected);

  kiwisiot.send("0", vehicleData);

  // Channel 1: Traffic signal status
  int signalValue = 0;

  if (currentState == RED) {
    signalValue = 0;
  }
  else if (currentState == YELLOW) {
    signalValue = 1;
  }
  else if (currentState == GREEN) {
    signalValue = 2;
  }

  String signalData = String(signalValue);

  kiwisiot.send("1", signalData);

  Serial.println();
  Serial.println("------ KIWISIOT DATA ------");

  Serial.print("Vehicle Detected: ");
  Serial.println(vehicleData);

  Serial.print("Signal Status: ");
  Serial.println(signalData);

  Serial.println("Data sent to KiwisIoT!");
}

// -------- SETUP --------

void setup() {

  Serial.begin(115200);

  pinMode(IR_SENSOR, INPUT);

  pinMode(RED_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);

  Serial.println();
  Serial.println("==============================");
  Serial.println(" SMART TRAFFIC SIGNAL CONTROL");
  Serial.println(" NODEMCU ESP8266");
  Serial.println("==============================");

  // Initial traffic signal
  setSignal(RED);

  // Initialize KiwisIoT
  Serial.println("Connecting to KiwisIoT...");

  kiwisiot.begin();

  Serial.println("KiwisIoT Initialized!");
  Serial.println("System Started Successfully!");
}

// -------- MAIN LOOP --------

void loop() {

  // Maintain KiwisIoT connection
  kiwisiot.run();

  // Read vehicle sensor
  readVehicleSensor();

  // Control traffic signal
  controlTraffic();

  // Upload data periodically
  if (millis() - previousSendTime >= SEND_INTERVAL) {

    previousSendTime = millis();

    sendToKiwisIoT();
  }

  delay(10);
}
