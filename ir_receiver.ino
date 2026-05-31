#include <IRremoteESP8266.h>
#include <IRrecv.h>
#include <IRutils.h>

const uint16_t RECV_PIN = 4;

IRrecv irrecv(RECV_PIN);
decode_results results;

void setup() {
  Serial.begin(115200);
  irrecv.enableIRIn();
  Serial.println("IR Receiver Ready - Press remote buttons");
}

void loop() {
  if (irrecv.decode(&results)) {
    // Print hex value
    Serial.print("HEX: ");
    Serial.println(resultToHexidecimal(&results));
    
    // Print protocol
    Serial.print("Protocol: ");
    Serial.println(typeToString(results.decode_type));
    
    // Print bits
    Serial.print("Bits: ");
    Serial.println(results.bits);
    
    // Print address and command if available
    if (results.decode_type == NEC) {
      Serial.print("Address: 0x");
      Serial.println(results.address, HEX);
      Serial.print("Command: 0x");
      Serial.println(results.command, HEX);
    }
    
    // Print RAW timings
    Serial.print("RAW Timings (us): ");
    for (uint16_t i = 1; i < results.rawlen; i++) {
      Serial.print(results.rawbuf[i] * RAWTICK);
      if (i < results.rawlen - 1) Serial.print(", ");
    }
    Serial.println();
    Serial.println("---");
    
    irrecv.resume();
  }
}