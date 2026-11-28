#include <string.h>

const int PIN_PEDAL_Y = A0;
const int PIN_BTN_FAULT = 2;
const int PIN_LED_OK = 8;
const int PIN_LED_ERR = 9;

int rpm = 800;
int boostReqMbar = 1050;
int boostActMbar = 1050;

bool limpMode = false;
bool forceOverboost = false;
char activeDtc[16] = "None";

unsigned long lastTickms = 0;
const unsigned long TICK_INTERVAL_MS = 100;


void setup() {

  Serial.begin(115200);

  pinMode(PIN_LED_OK,OUTPUT);
  pinMode(PIN_LED_ERR,OUTPUT);
  pinMode(PIN_BTN_FAULT, INPUT_PULLUP);

  digitalWrite(PIN_LED_OK,HIGH);
  digitalWrite(PIN_LED_ERR,LOW);

  Serial.println("ECU_SIM_READY");
  Serial.println("Comenzi: STATUS | OVERBOOST | CLEAR");

}

int readPedalPercent()
{
  int raw = analogRead(PIN_PEDAL_Y);

  int delta = abs(raw - 512);
  int pedal = map(delta, 15, 500, 0, 100);
  
  if(pedal < 0)
  {
    pedal = 0;
  }
  else if(pedal > 100)
  {
    pedal = 100;
  }

  return pedal;
}


void updateEngineStep(int pedalPct)
{

  int maxRpm = limpMode ? 2200 : 4500;
  int targetRpm = map(pedalPct, 0, 100, 800, maxRpm);

  rpm += (targetRpm - rpm) / 4;

  int maxBoostReq = limpMode ? 1300 : 2300;
  
  boostReqMbar = map(rpm, 800, 4500, 1050 , maxBoostReq);

  if(boostReqMbar > maxBoostReq)
  {
    boostReqMbar = maxBoostReq;
  }

  int targetBoostAct = boostReqMbar;

  if(forceOverboost)
  {
    targetBoostAct += 500;
  }


  int jitter = random(-20, 21);
  boostActMbar += ((targetBoostAct - boostActMbar) / 3 + jitter);

  if(boostActMbar < 950)
  {
    boostActMbar = 950;
  }

  if((boostActMbar - boostReqMbar) >350)
  {
    strcpy(activeDtc, "P0234");
    limpMode = true;
  }

  digitalWrite(PIN_LED_OK, HIGH);
  digitalWrite(PIN_LED_ERR, limpMode ? HIGH : LOW);

}

void printStatus() {
  Serial.print("RPM:");
  Serial.print(rpm);
  Serial.print(" | BOOST_REQ:");
  Serial.print(boostReqMbar);
  Serial.print("mbar | BOOST_ACT:");
  Serial.print(boostActMbar);
  Serial.print("mbar | MODE:");
  Serial.print(limpMode ? "LIMP" : "NORMAL");
  Serial.print(" | DTC:");
  Serial.println(activeDtc);
}

void handleSerialCommands()
{
  if (!Serial.available()) 
  {
    return;
  }
  String cmd = Serial.readStringUntil('\n');
  
  cmd.trim();
  cmd.toUpperCase();

  if (cmd == "STATUS") 
  {
    printStatus();
  }
  else if (cmd == "OVERBOOST") 
  {
    forceOverboost = true;
    Serial.println("OK:OVERBOOST_INJECTED");
  }
  else if (cmd == "CLEAR") 
  {
    forceOverboost = false;
    strcpy(activeDtc, "NONE");
    limpMode = false;
    boostActMbar = boostReqMbar;
    Serial.println("OK:DTC_CLEARED");
  
  } 
  else if (cmd.length() > 0) 
  {
    Serial.print("ERR:UNKNOWN_CMD:");
    Serial.println(cmd);
  }
}


void loop() {
  
  handleSerialCommands();

  if (digitalRead(PIN_BTN_FAULT) == LOW) 
  {
    forceOverboost = true;
  }

  unsigned long now = millis();
  
  if (now - lastTickms >= TICK_INTERVAL_MS) {
  
    lastTickms = now;
    int pedalPct = readPedalPercent();
    updateEngineStep(pedalPct);
    printStatus();
  
  }
}
