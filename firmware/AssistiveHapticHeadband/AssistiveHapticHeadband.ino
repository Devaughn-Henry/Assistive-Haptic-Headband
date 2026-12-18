#include <Wire.h>
#include "Adafruit_VL53L1X.h"
#include "Adafruit_DRV2605.h"

#define PCA_ADDR 0x70

// PCA channels
#define CH_VL_L  0
#define CH_VL_C  1
#define CH_VL_R  2
#define CH_DRV_L 3
#define CH_DRV_C 4
#define CH_DRV_R 5

// Behavior
const int VIBE_CUTOFF_MM = 1050;  // slightly > 3ft so you get a true 3ft response
const int MIN_MM = 60;            // clamp near
const int MAX_VALID_MM = 4000;    // ignore garbage

// Stability
const uint32_t I2C_HZ = 25000;
const uint16_t DATAREADY_TIMEOUT_MS = 1000; // single-shot needs a bit more time
const uint16_t LOOP_DELAY_MS = 80;

// Recovery
const uint8_t FAILS_TO_REINIT = 2;

Adafruit_VL53L1X vl;      // reused across channels
Adafruit_DRV2605 drv;     // reused across channels

bool sensOK[3] = {false,false,false};
bool drvOK[3]  = {false,false,false};

int lastD[3] = {2000,2000,2000};
uint8_t fails[3] = {0,0,0};

// ---------------- PCA select ----------------
static inline void pcaSelect(uint8_t ch){
  Wire.beginTransmission(PCA_ADDR);
  Wire.write(1 << ch);
  Wire.endTransmission();
  delay(2);
}

// ---------------- Linear mapping: within cutoff only ----------------
static uint8_t linearAmp(int d){
  if (d < 0) return 0;
  if (d > VIBE_CUTOFF_MM) return 0;

  if (d < MIN_MM) d = MIN_MM;

  long num = (long)(VIBE_CUTOFF_MM - d) * 127L;
  long den = (long)(VIBE_CUTOFF_MM - MIN_MM);
  int amp = (int)(num / den);

  if (amp < 0) amp = 0;
  if (amp > 127) amp = 127;

  if (amp < 4) amp = 0; // tiny values feel off anyway
  return (uint8_t)amp;
}

// ---------------- Init VL on channel ----------------
static bool initVL(uint8_t ch){
  pcaSelect(ch);

  // probe 0x29 present
  Wire.beginTransmission(0x29);
  if (Wire.endTransmission() != 0) return false;

  if (!vl.begin(0x29, &Wire)) return false;

  // start/stop once to ensure it’s responsive
  vl.stopRanging();
  delay(10);
  vl.startRanging();
  delay(60);
  vl.stopRanging();
  delay(10);

  return true;
}

// ---------------- Single-shot read (start->wait->read->stop) ----------------
static bool readVL_singleShot(uint8_t ch, int &outD){
  pcaSelect(ch);

  // start a fresh measurement every time (prevents mux timing desync)
  vl.stopRanging();
  delay(2);
  vl.startRanging();

  uint32_t t0 = millis();
  while(!vl.dataReady()){
    if (millis() - t0 > DATAREADY_TIMEOUT_MS){
      vl.stopRanging();
      outD = -1;
      return false;
    }
    delay(2);
  }

  int d = vl.distance();
  vl.clearInterrupt();
  vl.stopRanging();

  if (d < 0 || d > MAX_VALID_MM){
    outD = -1;
    return false;
  }

  outD = d;
  return true;
}

// ---------------- Init DRV ----------------
static bool initDRV(uint8_t ch){
  pcaSelect(ch);
  if (!drv.begin()) return false;

  drv.useERM(); // if you KNOW your motors are LRA, change to drv.useLRA();
  drv.setMode(DRV2605_MODE_REALTIME);
  drv.setRealtimeValue(0);
  return true;
}

static inline void driveMotor(uint8_t ch, uint8_t amp){
  pcaSelect(ch);
  drv.setMode(DRV2605_MODE_REALTIME); // re-assert mode with mux
  drv.setRealtimeValue(amp);
}

void setup(){
  Serial.begin(115200);
  delay(1200);

  Wire.begin();           // Nano: SDA=A4, SCL=A5
  Wire.setClock(I2C_HZ);

  Serial.println("FINAL FIX: single-shot VL reads per mux channel (prevents f0/f1 alternating).");

  // PCA check
  Wire.beginTransmission(PCA_ADDR);
  if (Wire.endTransmission() != 0) {
    Serial.println("ERROR: PCA9548A not found @0x70");
  } else {
    Serial.println("PCA9548A OK @0x70");
  }

  // Sensors
  Serial.println("Init sensors CH0/1/2...");
  sensOK[0] = initVL(CH_VL_L); Serial.print("L: "); Serial.println(sensOK[0] ? "OK" : "FAIL");
  sensOK[1] = initVL(CH_VL_C); Serial.print("C: "); Serial.println(sensOK[1] ? "OK" : "FAIL");
  sensOK[2] = initVL(CH_VL_R); Serial.print("R: "); Serial.println(sensOK[2] ? "OK" : "FAIL");

  // Drivers
  Serial.println("Init drivers CH3/4/5...");
  drvOK[0] = initDRV(CH_DRV_L); Serial.print("DL: "); Serial.println(drvOK[0] ? "OK" : "FAIL");
  drvOK[1] = initDRV(CH_DRV_C); Serial.print("DC: "); Serial.println(drvOK[1] ? "OK" : "FAIL");
  drvOK[2] = initDRV(CH_DRV_R); Serial.print("DR: "); Serial.println(drvOK[2] ? "OK" : "FAIL");

  Serial.println("Rule: <=~3ft vibrates (linear). >~3ft off.");
}

void loop(){
  int d;

  // LEFT
  if (sensOK[0]) {
    if (readVL_singleShot(CH_VL_L, d)) { lastD[0] = d; fails[0] = 0; }
    else {
      fails[0]++;
      if (fails[0] >= FAILS_TO_REINIT) { sensOK[0] = initVL(CH_VL_L); fails[0] = 0; }
    }
  }

  // CENTER
  if (sensOK[1]) {
    if (readVL_singleShot(CH_VL_C, d)) { lastD[1] = d; fails[1] = 0; }
    else {
      fails[1]++;
      if (fails[1] >= FAILS_TO_REINIT) { sensOK[1] = initVL(CH_VL_C); fails[1] = 0; }
    }
  }

  // RIGHT
  if (sensOK[2]) {
    if (readVL_singleShot(CH_VL_R, d)) { lastD[2] = d; fails[2] = 0; }
    else {
      fails[2]++;
      if (fails[2] >= FAILS_TO_REINIT) { sensOK[2] = initVL(CH_VL_R); fails[2] = 0; }
    }
  }

  // Amplitudes
  uint8_t aL = linearAmp(lastD[0]);
  uint8_t aC = linearAmp(lastD[1]);
  uint8_t aR = linearAmp(lastD[2]);

  // Motors
  if (drvOK[0]) driveMotor(CH_DRV_L, aL);
  if (drvOK[1]) driveMotor(CH_DRV_C, aC);
  if (drvOK[2]) driveMotor(CH_DRV_R, aR);

  // Print
  Serial.print("L "); Serial.print(lastD[0]); Serial.print("mm a"); Serial.print(aL); Serial.print(" f"); Serial.print(fails[0]);
  Serial.print(" | C "); Serial.print(lastD[1]); Serial.print("mm a"); Serial.print(aC); Serial.print(" f"); Serial.print(fails[1]);
  Serial.print(" | R "); Serial.print(lastD[2]); Serial.print("mm a"); Serial.print(aR); Serial.print(" f"); Serial.print(fails[2]);
  Serial.println();

  delay(LOOP_DELAY_MS);
}
