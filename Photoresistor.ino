
/*
 * Photoresistor Module Test
 * Tests light level detection
 * 
 * Connections:
 * Photoresistor VCC -> 5V
 * Photoresistor GND -> GND
 * Photoresistor Signal -> Pin A1
 */

#define PHOTORESISTOR A1
#define LED_PIN 13

int lightLevel = 0;
int minLight = 1023;
int maxLight = 0;
int readingCount = 0;
String lightCondition = "";

void setup() {
  Serial.begin(9600);
  Serial.println("Photoresistor Test Starting...");
  
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  
  Serial.println("Monitoring light levels...");
  Serial.println("Cover sensor with hand for darkness, shine light for brightness");
  Serial.println("Light Level | Condition | Min | Max | Count");
  Serial.println("--------------------------------------------");
}

void loop() {
  // Read light level
  lightLevel = analogRead(PHOTORESISTOR);
  readingCount++;
  
  // Update min/max values
  if (lightLevel < minLight) {
    minLight = lightLevel;
  }
  if (lightLevel > maxLight) {
    maxLight = lightLevel;
  }
  
  // Determine light condition
  if (lightLevel < 100) {
    lightCondition = "VERY DARK";
    // Rapid blink for very dark
    digitalWrite(LED_PIN, HIGH);
    delay(100);
    digitalWrite(LED_PIN, LOW);
    delay(100);
  } else if (lightLevel < 300) {
    lightCondition = "DARK";
    // Slow blink for dark
    digitalWrite(LED_PIN, HIGH);
    delay(800);
    digitalWrite(LED_PIN, LOW);
    delay(200);
  } else if (lightLevel < 600) {
    lightCondition = "MEDIUM";
    // Medium blink for medium light
    digitalWrite(LED_PIN, HIGH);
    delay(400);
    digitalWrite(LED_PIN, LOW);
    delay(600);
  } else if (lightLevel < 900) {
    lightCondition = "BRIGHT";
    // Fast blink for bright
    digitalWrite(LED_PIN, HIGH);
    delay(200);
    digitalWrite(LED_PIN, LOW);
    delay(800);
  } else {
    lightCondition = "VERY BRIGHT";
    // Very fast blink for very bright
    digitalWrite(LED_PIN, HIGH);
    delay(50);
    digitalWrite(LED_PIN, LOW);
    delay(50);
    digitalWrite(LED_PIN, HIGH);
    delay(50);
    digitalWrite(LED_PIN, LOW);
    delay(850);
  }
  
  // Display readings
  Serial.print("     ");
  if (lightLevel < 100) Serial.print("0");
  if (lightLevel < 10) Serial.print("0");
  Serial.print(lightLevel);
  Serial.print("     |    ");
  Serial.print(lightCondition);
  
  // Pad condition string for alignment
  for (int i = lightCondition.length(); i < 11; i++) {
    Serial.print(" ");
  }
  
  Serial.print("| ");
  Serial.print(minLight);
  Serial.print(" | ");
  Serial.print(maxLight);
  Serial.print(" |   ");
  Serial.println(readingCount);
  
  // Special alerts for extreme changes
  static int lastLightLevel = lightLevel;
  int change = abs(lightLevel - lastLightLevel);
  
  if (change > 200) {
    Serial.println("   *** SUDDEN LIGHT CHANGE DETECTED! ***");
    // Alert pattern
    for(int i = 0; i < 5; i++) {
      digitalWrite(LED_PIN, HIGH);
      delay(100);
      digitalWrite(LED_PIN, LOW);
      delay(100);
    }
  }
  
  lastLightLevel = lightLevel;
  
  // Reset statistics every 30 readings
  if (readingCount >= 30) {
    Serial.println("*** Light Statistics Reset ***");
    Serial.print("Range during test: ");
    Serial.print(maxLight - minLight);
    Serial.println(" units");
    
    readingCount = 0;
    minLight = 1023;
    maxLight = 0;
    
    // Reset indication
    digitalWrite(LED_PIN, HIGH);
    delay(2000);
    digitalWrite(LED_PIN, LOW);
  }
}