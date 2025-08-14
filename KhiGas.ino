#define BLYNK_TEMPLATE_ID "TMPL6PDlPICbp"
#define BLYNK_TEMPLATE_NAME "Khi Ga"
#define BLYNK_AUTH_TOKEN "5IFXex_JgL3Vu9HTd81ddf4Su0ipmp3m"
#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

// Blynk credentials
char auth[] = BLYNK_AUTH_TOKEN;
char ssid[] = "phong202";
char pass[] = "180604";

// Pin definitions
const int gasSensorPin = 32;   
const int buzzerPin    = 26;   
const int ledred       = 12;          
const int ledblue      = 14;   

// Gas threshold
const int gasThreshold = 1000;

BlynkTimer timer;

// Control flags
bool autoMode = true; 

// Manual control states
int redLEDState = 0;
int blueLEDState = 0;
int buzzerState = 0;

// V4 - AUTO MODE TOGGLE
BLYNK_WRITE(V4) {
  autoMode = param.asInt();
  Serial.print("Auto Mode: ");
  Serial.println(autoMode ? "ON" : "OFF");
}

// Manual control for LED RED
BLYNK_WRITE(V1) {
  redLEDState = param.asInt();
  if (!autoMode) {
    digitalWrite(ledred, redLEDState);
  }
}

// Manual control for Buzzer
BLYNK_WRITE(V2) {
  buzzerState = param.asInt();
  if (!autoMode) {
    digitalWrite(buzzerPin, buzzerState);
  }
}

// Manual control for LED BLUE
BLYNK_WRITE(V0) {
  blueLEDState = param.asInt();
  if (!autoMode) {
    digitalWrite(ledblue, blueLEDState);
  }
}

// Automatic gas monitoring
void checkGas() {
  int gasValue = analogRead(gasSensorPin);

  // Display gas value on Blynk
  Blynk.virtualWrite(V3, gasValue);

  Serial.print("Gas Value: ");
  Serial.println(gasValue);

  if (autoMode) {
    if (gasValue >= gasThreshold) {
      Serial.println("Gas level HIGH! Activating RED LED and BUZZER.");

      digitalWrite(ledred, HIGH);
      digitalWrite(buzzerPin, HIGH);
      digitalWrite(ledblue, LOW);

      // Update Blynk states
      Blynk.virtualWrite(V1, 1);  // RED LED
      Blynk.virtualWrite(V2, 1);  // Buzzer
      Blynk.virtualWrite(V0, 0);  // BLUE LED
    } else {
      Serial.println("Gas level normal. BLUE LED ON.");

      digitalWrite(ledred, LOW);
      digitalWrite(buzzerPin, LOW);
      digitalWrite(ledblue, HIGH);

      // Update Blynk states
      Blynk.virtualWrite(V1, 0);
      Blynk.virtualWrite(V2, 0);
      Blynk.virtualWrite(V0, 1);
    }
  } else {
    // Manual mode — no automatic action
    Serial.println("Manual mode active. Gas value monitored only.");
  }
}

void setup() {
  Serial.begin(115200);

  // Pin setup
  pinMode(gasSensorPin, INPUT);
  pinMode(buzzerPin, OUTPUT);
  pinMode(ledred, OUTPUT);
  pinMode(ledblue, OUTPUT);

  // Start Blynk
  Blynk.begin(auth, ssid, pass);

  // Timer to check gas every second
  timer.setInterval(1000L, checkGas);
}

void loop() {
  Blynk.run();
  timer.run();
}
