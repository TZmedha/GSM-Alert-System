
const char simPIN[]   = "";

#define SMS_TARGET  "**********"

// Configure TinyGSM library
#define TINY_GSM_MODEM_SIM800      // Modem is SIM800
#define TINY_GSM_RX_BUFFER   1024  // Set RX buffer to 1Kb

// #include <Wire.h>
#include <TinyGsmClient.h>

// TTGO T-Call pins
#define MODEM_RST            5
#define MODEM_PWKEY          4
#define MODEM_POWER_ON       23
#define MODEM_TX             27
#define MODEM_RX             26

#define TRIGGER_PIN     13 

// Set serial for debug console (to Serial Monitor, default speed 115200)
#define SerialMon Serial
// Set serial for AT commands (to SIM800 module)
#define SerialAT  Serial1

// Define the serial console for debug prints, if needed
//#define DUMP_AT_COMMANDS

#ifdef DUMP_AT_COMMANDS
  #include <StreamDebugger.h>
  StreamDebugger debugger(SerialAT, SerialMon);
  TinyGsm modem(debugger);
#else
  TinyGsm modem(SerialAT);
#endif

bool messageSent = false;

String smsMessage = " Alert! ";

void setup() 
{
  // Set console baud rate
  SerialMon.begin(115200);

  pinMode(TRIGGER_PIN, INPUT);

  // Set modem reset, enable, power pins
  pinMode(MODEM_PWKEY, OUTPUT);
  pinMode(MODEM_RST, OUTPUT);
  pinMode(MODEM_POWER_ON, OUTPUT);
  digitalWrite(MODEM_PWKEY, LOW);
  digitalWrite(MODEM_RST, HIGH);
  digitalWrite(MODEM_POWER_ON, HIGH);

  // Set GSM module baud rate and UART pins
  SerialAT.begin(115200, SERIAL_8N1, MODEM_RX, MODEM_TX);
  delay(3000);

  SerialMon.println("Initializing modem...");
  modem.restart();
  // use modem.init() if don't need the complete restart
}

void loop() 
{
  int pinState = digitalRead(TRIGGER_PIN);

    
  if (pinState == HIGH && !messageSent) 
  {
    SerialMon.println("Trigger detected! Sending SMS...");
    modem.sendSMS(SMS_TARGET, smsMessage);
    SerialMon.println(smsMessage);
    messageSent = true;
  }

  if (pinState == LOW) 
  {
    messageSent = false;
    SerialMon.println("SMS failed to send");
  }

  delay(200); // Debounce
}