// Include the ESP8266 WiFi library

#define BLYNK_TEMPLATE_ID "TMPL3fq71u0Tc"
// Define Blynk template name
#define BLYNK_TEMPLATE_NAME "IOT ENABLED LIGHT AND SECURITY SYSTEM"
// Define Blynk print output to Serial
#define BLYNK_PRINT Serial
// Define Blynk authentication token
#define BLYNK_AUTH_TOKEN "QrOOvx6B3LZ4vFu55JTIcClfQEzqAAqz"

#include <ESP8266WiFi.h>
// Include the Blynk library for ESP8266
#include <BlynkSimpleEsp8266.h>

// Define Blynk template ID


// Define the trigger pin for ultrasonic sensor
const int trigPin = D7;
// Define the echo pin for ultrasonic sensor
const int echoPin = D6;

// Define authentication token
char auth[] = BLYNK_AUTH_TOKEN;
// Define WiFi name
char ssid[] = "Yug";
// Define WiFi password
char pass[] = "123456789";

// Define speed of sound in air (cm/microsecond)
#define SOUND_VELOCITY 0.034

// Blynk virtual write handler for V0 (LED)
BLYNK_WRITE(V0) {
    // Read incoming value from Blynk app
    int pinValueR = param.asInt();
    // Set analog output on pin D0 based on Blynk value
    analogWrite(D0, pinValueR);
    // If value is greater than 99
    if (pinValueR > 99) {
        // Message is sent to the user
        Blynk.logEvent("send_message");
    }
}

// Blynk virtual write handler for V1 (LED)
BLYNK_WRITE(V1) {
    // Read incoming value from Blynk app
    int pinValueG = param.asInt();
    // Set analog output on pin D1 based on Blynk value
    analogWrite(D1, pinValueG);
}

// Blynk virtual write handler for V2 (LED)
BLYNK_WRITE(V2) {
    // Read incoming value from Blynk app
    int pinValueB = param.asInt();
    // Set analog output on pin D5 based on Blynk value
    analogWrite(D5, pinValueB);
}

// Variable to store the duration of the pulse
long duration;
// Variable to store the distance in centimeters
float distanceCm;
// Variable to store the distance in inches
float distanceInch;

void setup() {
    // Initialize Blynk with authentication and WiFi credentials
    Blynk.begin(auth, ssid, pass);
    // Initialize serial communication at baud rate 115200
    Serial.begin(115200);
    // Set trigPin as output to send ultrasonic waves
    pinMode(trigPin, OUTPUT);
    // Set echoPin as input to receive ultrasonic waves
    pinMode(echoPin, INPUT);
    // Set D8 pin as output (Buzzer)
    pinMode(D8, OUTPUT);
}

void loop() {
    // Run Blynk communication
    Blynk.run();
    // Turn off D8 pin (Buzzer)
    digitalWrite(D8, LOW);
    // Ensure trigger pin is low (No ultrasonic wave sent)
    digitalWrite(trigPin, LOW);
    // Short delay
    delayMicroseconds(2);
    // Sets trigger pin to high states for 10 microseconds
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    // Turn off trigger pin
    digitalWrite(trigPin, LOW);
    // Read the duration of the pulse from echo pin
    duration = pulseIn(echoPin, HIGH);
    // Calculate distance in centimeters
    distanceCm = duration * SOUND_VELOCITY / 2;
    // Print distance in centimeters
    Serial.print("Distance (cm): ");
    Serial.println(distanceCm);
    // If distance is less than 10 centimeters
    if (distanceCm < 10) {
        // Message is sent to the user
        Blynk.logEvent("send_message");
        // Buzzer activates
        digitalWrite(D8, HIGH); 
    }
    // Delay for 1 second
    delay(1000);
}
