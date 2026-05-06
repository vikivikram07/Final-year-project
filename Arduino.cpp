//karthikeyansk1922@gmail.com.

//Your username is energy_meter1234
//Projectiot@2025

#include <ArduinoIoTCloud.h>
#include <Arduino_ConnectionHandler.h>
const char DEVICE_LOGIN_NAME[]  = "94ed36a8-ff9c-4aa5-afca-2a2875360a3f";
                    
const char SSID[]               = "projectiot";    
const char PASS[]               = "123456789";    
const char DEVICE_KEY[]  = "MT8m#dZWzmlM2n90cWp44oTab";    // Secret device password

void onCostChange();
void onUnitChange();
void onDueChange();
void onPowercutChange();
void onPowertheftChange();

int cost;
int unit;
bool due;
bool powercut;
bool powertheft;

unsigned long lastUpdateTime = 0;
const unsigned long updateInterval = 1000; // Update every 1 second

void initProperties(){

  ArduinoCloud.setBoardId(DEVICE_LOGIN_NAME);
  ArduinoCloud.setSecretDeviceKey(DEVICE_KEY);
  ArduinoCloud.addProperty(cost, READWRITE, ON_CHANGE, onCostChange);
  ArduinoCloud.addProperty(unit, READWRITE, ON_CHANGE, onUnitChange);
  ArduinoCloud.addProperty(due, READWRITE, ON_CHANGE, onDueChange);
  ArduinoCloud.addProperty(powercut, READWRITE, ON_CHANGE, onPowercutChange);
  ArduinoCloud.addProperty(powertheft, READWRITE, ON_CHANGE, onPowertheftChange);

}

WiFiConnectionHandler ArduinoIoTPreferredConnection(SSID, PASS);


void setup() {
  Serial.begin(9600);
  initProperties();
  ArduinoCloud.begin(ArduinoIoTPreferredConnection);
  setDebugMessageLevel(2);  // Enable debug messages
  ArduinoCloud.printDebugInfo();
 }

void loop() {
  unsigned long currentMillis = millis();

  // Update IoT Cloud every 1 second
  if (currentMillis - lastUpdateTime >= updateInterval) {
    ArduinoCloud.update();
    lastUpdateTime = currentMillis;
  }

  // Handle serial input and update variables based on identifiers
  if (Serial.available() > 0) {
    char identifier = Serial.read();
    delay(100); // Small delay to ensure the serial buffer is ready for next read
 
    switch (identifier) {
      case 'U': unit = Serial.parseInt();  // Update amount value                  
        break;
      
       case 'V': cost = Serial.parseInt(); 
        break;        

     
        
        case 'a': 
        due = true; 
        powercut = true;
        break;              
        
      case 'A': 
      due = false;
      powercut = false;
      break;

         case 'P': 
          powertheft = true;
      break;

           case 'p': 
          powertheft = false;
      break;
          
   }
  }
}
void onUnitChange()  {}
void onCostChange()  {}
void onPowertheftChange()  {}
void onDueChange()  {}
void onPowercutChange()  {}