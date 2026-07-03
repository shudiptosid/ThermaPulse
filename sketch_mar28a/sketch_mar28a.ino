#define BLYNK_TEMPLATE_ID   "TMPL3i4u-gaWP"
#define BLYNK_TEMPLATE_NAME "Head Band"
#define BLYNK_AUTH_TOKEN    "N1JCeIDxNZmD8rpr9LEgY9hdtdvNPrgE"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

char ssid[] = "Thread_Repair 4G";
char pass[] = "Kuldip@123";

#define HEATER_PIN 32
#define MOTOR_PIN  33

#define HEATER_TIMEOUT_MS 300000UL  // 5 minutes

bool          heaterState     = false;
int           heaterPower     = 0;
unsigned long heaterStartTime = 0;

BlynkTimer timer;

void setupPins()
{
  ledcAttach(HEATER_PIN, 5000, 8);
  ledcWrite(HEATER_PIN, 0);

  ledcAttach(MOTOR_PIN, 5000, 8);
  ledcWrite(MOTOR_PIN, 0);
}

BLYNK_CONNECTED()
{
  Blynk.syncAll();
  Serial.println("[Blynk] Connected & synced");
}

// V0 = Heater slider (range 0-150 in Blynk app)
BLYNK_WRITE(V0)
{
  heaterPower = param.asInt();
  if (heaterPower > 200) heaterPower = 200;

  if (heaterPower > 0)
  {
    heaterState     = true;
    heaterStartTime = millis();
    ledcWrite(HEATER_PIN, heaterPower);
    Serial.print("[Heater] ON | Power: ");
    Serial.println(heaterPower);
  }
  else
  {
    heaterState = false;
    ledcWrite(HEATER_PIN, 0);
    Serial.println("[Heater] OFF");
  }
}

// V1 = Motor slider (range 0-4 in Blynk app)
// 0 = OFF, 1 = 190, 2 = 210, 3 = 230, 4 = 255
BLYNK_WRITE(V1)
{
  int level = param.asInt();
  int motorPower = 0;

  switch (level)
  {
    case 0: motorPower = 0;   break;  // OFF
    case 1: motorPower = 190; break;  // low
    case 2: motorPower = 210; break;  // medium
    case 3: motorPower = 230; break;  // high
    case 4: motorPower = 255; break;  // max
  }

  ledcWrite(MOTOR_PIN, motorPower);
  Serial.print("[Motor] Level: ");
  Serial.print(level);
  Serial.print(" | Power: ");
  Serial.println(motorPower);
}

void checkSafety()
{
  if (heaterState && (millis() - heaterStartTime > HEATER_TIMEOUT_MS))
  {
    heaterState = false;
    ledcWrite(HEATER_PIN, 0);
    Blynk.virtualWrite(V0, 0);
    Serial.println("[Safety] Heater auto-shutdown after 5 min!");
  }
}

void setup()
{
  Serial.begin(115200);
  delay(500);
  setupPins();
  Serial.println("[Boot] Connecting to Blynk...");
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  timer.setInterval(500L, checkSafety);
}

void loop()
{
  Blynk.run();
  timer.run();
}