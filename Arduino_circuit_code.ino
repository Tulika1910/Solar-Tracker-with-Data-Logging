#include <Servo.h>
#include <SD.h>
#include <SPI.h>

// Pin definitions
const int LDR_TOP_LEFT = A0;
const int LDR_TOP_RIGHT = A1;
const int LDR_BOTTOM_LEFT = A2;
const int LDR_BOTTOM_RIGHT = A3;
const int SOLAR_PANEL_PIN = A4;  // Solar panel voltage reading
const int SERVO_HORIZONTAL = 9;
const int SERVO_VERTICAL = 6;
const int SD_CS_PIN = 10;

// Servo objects
Servo horizontalServo;
Servo verticalServo;

// Tracking variables
int horizontalPos = 90;
int verticalPos = 90;
const int TOLERANCE = 15;
const int STEP_SIZE = 2;

// SD Card logging
String dataFileName = "tracker.txt";
unsigned long lastLogTime = 0;
const unsigned long LOG_INTERVAL = 5000;
bool sdCardWorking = false;
unsigned long startTime;

void setup() {
  Serial.begin(9600);
  delay(3000);
  
  Serial.println("=== SOLAR TRACKER WITH SD LOGGING ===");
  
  Serial.println("Step 1: Attaching servos...");
  horizontalServo.attach(SERVO_HORIZONTAL);
  verticalServo.attach(SERVO_VERTICAL);
  
  Serial.println("Step 2: Setting initial positions...");
  horizontalServo.write(horizontalPos);
  verticalServo.write(verticalPos);
  
  Serial.println("Step 3: Initializing SD card...");
  if (SD.begin(SD_CS_PIN)) {
    Serial.println("SD card SUCCESS!");
    sdCardWorking = true;
    
    File dataFile = SD.open(dataFileName, FILE_WRITE);
    if (dataFile) {
      if (dataFile.size() == 0) {
        dataFile.println("Time_ms,Runtime_min,TL,TR,BL,BR,H_Pos,V_Pos,H_Diff,V_Diff,Avg_Light,Max_Light,Solar_Voltage");
        Serial.println("Header added to " + dataFileName);
      }
      dataFile.close();
    }
  } else {
    Serial.println("SD card FAILED - continuing without logging");
    sdCardWorking = false;
  }
  
  startTime = millis();
  Serial.println("=====================================");
  Serial.println("STARTING SOLAR TRACKING...");
  Serial.println("=====================================");
  
  delay(2000);
}

void loop() {
  // Read LDR values
  int topLeft = analogRead(LDR_TOP_LEFT);
  int topRight = analogRead(LDR_TOP_RIGHT);
  int bottomLeft = analogRead(LDR_BOTTOM_LEFT);
  int bottomRight = analogRead(LDR_BOTTOM_RIGHT);
  
  // Read solar panel voltage
  int solarRaw = analogRead(SOLAR_PANEL_PIN);
  float solarVoltage = (solarRaw * 5.0) / 1023.0;  // Convert to actual voltage
  
  // Calculate differences
  int horizontalDiff = (topLeft + bottomLeft) - (topRight + bottomRight);
  int verticalDiff = (topLeft + topRight) - (bottomLeft + bottomRight);
  
  // Calculate total light intensity (average of all LDRs)
  int totalLightIntensity = (topLeft + topRight + bottomLeft + bottomRight) / 4;
  
  // Calculate maximum light reading (brightest spot)
  int maxLight = max(max(topLeft, topRight), max(bottomLeft, bottomRight));
  
  // Print readings
  Serial.print("LDR: TL="); Serial.print(topLeft);
  Serial.print(" TR="); Serial.print(topRight);
  Serial.print(" BL="); Serial.print(bottomLeft);
  Serial.print(" BR="); Serial.print(bottomRight);
  Serial.print(" | AVG="); Serial.print(totalLightIntensity);
  Serial.print(" MAX="); Serial.print(maxLight);
  Serial.print(" | SOLAR="); Serial.print(solarVoltage, 2); Serial.print("V");
  Serial.print(" | H_Diff="); Serial.print(horizontalDiff);
  Serial.print(" V_Diff="); Serial.print(verticalDiff);
  
  bool moved = false;
  
  // Horizontal tracking
  if (abs(horizontalDiff) > TOLERANCE) {
    if (horizontalDiff > 0 && horizontalPos > STEP_SIZE) {
      horizontalPos -= STEP_SIZE;
      horizontalServo.write(horizontalPos);
      Serial.print(" | LEFT->"); Serial.print(horizontalPos);
      moved = true;
    } 
    else if (horizontalDiff < 0 && horizontalPos < (180 - STEP_SIZE)) {
      horizontalPos += STEP_SIZE;
      horizontalServo.write(horizontalPos);
      Serial.print(" | RIGHT->"); Serial.print(horizontalPos);
      moved = true;
    }
  }
  
  // Vertical tracking
  if (abs(verticalDiff) > TOLERANCE) {
    if (verticalDiff > 0 && verticalPos > STEP_SIZE) {
      verticalPos -= STEP_SIZE;
      verticalServo.write(verticalPos);
      Serial.print(" | UP->"); Serial.print(verticalPos);
      moved = true;
    } 
    else if (verticalDiff < 0 && verticalPos < (180 - STEP_SIZE)) {
      verticalPos += STEP_SIZE;
      verticalServo.write(verticalPos);
      Serial.print(" | DOWN->"); Serial.print(verticalPos);
      moved = true;
    }
  }
  
  if (!moved) {
    Serial.print(" | TRACKING");
  }
  
  // Log data to SD card
  if (sdCardWorking && (millis() - lastLogTime >= LOG_INTERVAL)) {
    logDataToSD(topLeft, topRight, bottomLeft, bottomRight, horizontalDiff, verticalDiff, totalLightIntensity, maxLight, solarVoltage);
    lastLogTime = millis();
  }
  
  Serial.println();
  delay(100);
}

void logDataToSD(int tl, int tr, int bl, int br, int hDiff, int vDiff, int avgLight, int maxLight, float solarV) {
  File dataFile = SD.open(dataFileName, FILE_WRITE);
  
  if (dataFile) {
    float runtimeMin = (millis() - startTime) / 60000.0;
    
    dataFile.print(millis()); dataFile.print(",");
    dataFile.print(runtimeMin, 2); dataFile.print(",");
    dataFile.print(tl); dataFile.print(",");
    dataFile.print(tr); dataFile.print(",");
    dataFile.print(bl); dataFile.print(",");
    dataFile.print(br); dataFile.print(",");
    dataFile.print(horizontalPos); dataFile.print(",");
    dataFile.print(verticalPos); dataFile.print(",");
    dataFile.print(hDiff); dataFile.print(",");
    dataFile.print(vDiff); dataFile.print(",");
    dataFile.print(avgLight); dataFile.print(",");
    dataFile.print(maxLight); dataFile.print(",");
    dataFile.println(solarV, 3);
    
    dataFile.close();
    
    Serial.print(" *** DATA LOGGED (");
    Serial.print(runtimeMin, 1);
    Serial.print(" min) - Solar: ");
    Serial.print(solarV, 2);
    Serial.print("V ***");
  } else {
    Serial.print(" *** SD ERROR ***");
    sdCardWorking = false;
  }
}