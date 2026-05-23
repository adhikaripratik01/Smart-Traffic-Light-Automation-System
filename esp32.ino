#include <WiFi.h>
#include <WebServer.h>

//  WIFI SETTINGS 

const char* ssid = "Traffix_Network";
const char* password = "traffix@123";

WebServer server(80);

//  NORTH SIGNAL 
#define NORTH_RED     19
#define NORTH_YELLOW  18
#define NORTH_GREEN   5

//  SOUTH SIGNAL 
#define SOUTH_RED     25
#define SOUTH_YELLOW  26
#define SOUTH_GREEN   14

//  EAST SIGNAL =
#define EAST_RED      2
#define EAST_YELLOW   4
#define EAST_GREEN    15

//  WEST SIGNAL =
#define WEST_RED      21
#define WEST_YELLOW   22
#define WEST_GREEN    23

//===


// Setup all LED pins
void setupTrafficPins() {

  int pins[] = {

    NORTH_RED,
    NORTH_YELLOW,
    NORTH_GREEN,

    SOUTH_RED,
    SOUTH_YELLOW,
    SOUTH_GREEN,

    EAST_RED,
    EAST_YELLOW,
    EAST_GREEN,

    WEST_RED,
    WEST_YELLOW,
    WEST_GREEN
  };

  for (int i = 0; i < 12; i++) {

    pinMode(pins[i], OUTPUT);

    digitalWrite(pins[i], LOW);
  }
}


// TURN ALL SIGNALS RED
void allRed() {

  // NORTH
  digitalWrite(NORTH_RED, HIGH);
  digitalWrite(NORTH_YELLOW, LOW);
  digitalWrite(NORTH_GREEN, LOW);

  // SOUTH
  digitalWrite(SOUTH_RED, HIGH);
  digitalWrite(SOUTH_YELLOW, LOW);
  digitalWrite(SOUTH_GREEN, LOW);

  // EAST
  digitalWrite(EAST_RED, HIGH);
  digitalWrite(EAST_YELLOW, LOW);
  digitalWrite(EAST_GREEN, LOW);

  // WEST
  digitalWrite(WEST_RED, HIGH);
  digitalWrite(WEST_YELLOW, LOW);
  digitalWrite(WEST_GREEN, LOW);
}


// YELLOW TRANSITION PHASE

void yellowPhase(String direction) {

  // First make everything red
  allRed();

  // NORTH YELLOW
  if (direction == "north") {

    digitalWrite(NORTH_RED, LOW);
    digitalWrite(NORTH_YELLOW, HIGH);
  }

  // SOUTH YELLOW
  else if (direction == "south") {

    digitalWrite(SOUTH_RED, LOW);
    digitalWrite(SOUTH_YELLOW, HIGH);
  }

  // EAST YELLOW
  else if (direction == "east") {

    digitalWrite(EAST_RED, LOW);
    digitalWrite(EAST_YELLOW, HIGH);
  }

  // WEST YELLOW
  else if (direction == "west") {

    digitalWrite(WEST_RED, LOW);
    digitalWrite(WEST_YELLOW, HIGH);
  }

  Serial.println("YELLOW SIGNAL ACTIVE FOR: " + direction);

  // Yellow duration
  delay(3000);
}


// GREEN SIGNAL PHASE
void greenPhase(String direction) {

  // First make everything red
  allRed();

  // NORTH GREEN
  if (direction == "north") {

    digitalWrite(NORTH_RED, LOW);
    digitalWrite(NORTH_GREEN, HIGH);
  }

  // SOUTH GREEN
  else if (direction == "south") {

    digitalWrite(SOUTH_RED, LOW);
    digitalWrite(SOUTH_GREEN, HIGH);
  }

  // EAST GREEN
  else if (direction == "east") {

    digitalWrite(EAST_RED, LOW);
    digitalWrite(EAST_GREEN, HIGH);
  }

  // WEST GREEN
  else if (direction == "west") {

    digitalWrite(WEST_RED, LOW);
    digitalWrite(WEST_GREEN, HIGH);
  }

  Serial.println("GREEN SIGNAL ACTIVE FOR: " + direction);
}


// HANDLE REQUEST FROM PYTHON
void handleTrafficRequest() {

  // Check if direction parameter exists
  if (!server.hasArg("direction")) {

    server.send(400, "text/plain", "Direction Missing");
    return;
  }

  // Get selected direction
  String direction = server.arg("direction");

  Serial.println("\");
  Serial.println("NEW AI TRAFFIC DECISION RECEIVED");
  Serial.println("SELECTED ROAD: " + direction);
  Serial.println(\n");

  // Yellow transition first
  yellowPhase(direction);

  // Then green signal
  greenPhase(direction);

  server.send(200, "text/plain", "Traffic Updated");
}


// SETUP

void setup() {

  Serial.begin(115200);

  setupTrafficPins();

  // Initially everything red
  allRed();

  Serial.println("\nSMART TRAFFIC SYSTEM STARTING...\n");

  // Connect WiFi
  WiFi.begin(ssid, password);

  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {

    delay(500);
    Serial.print(".");
  }

  Serial.println("\n\nWiFi Connected Successfully!");

  Serial.print("ESP32 IP Address: ");

  Serial.println(WiFi.localIP());

  server.on("/traffic", handleTrafficRequest);

  server.begin();

  Serial.println("HTTP Server Started");
}

void loop() {

  server.handleClient();
}