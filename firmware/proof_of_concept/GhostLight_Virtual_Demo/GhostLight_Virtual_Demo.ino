void setup() {
  // Start the terminal communication at 9600 baud rate
  Serial.begin(9600);
  
  // Print a clean, professional boot-up dashboard
  Serial.println(F("==============================================="));
  Serial.println(F("       STAGELINK: GHOST LIGHT EDITION          "));
  Serial.println(F("        Virtual Proof-of-Concept Demo          "));
  Serial.println(F("==============================================="));
  Serial.println(F("SHORTHAND CHEAT SHEET:"));
  Serial.println(F("  't' = THRU   |  'a' = AT   |  'f' = FULL  |  'c' = CLEAR"));
  Serial.println(F("  Fader control format: f[number]v[0-100] (e.g., 'f1v75')"));
  Serial.println(F("Type a command below and hit Enter..."));
  Serial.println(F("-----------------------------------------------"));
}

void loop() {
  // Check if you have typed something into the terminal input bar
  if (Serial.available() > 0) {
    String input = Serial.readStringUntil('\n'); // Read your input
    input.trim(); // Clean up accidental spaces
    
    if (input.length() == 0) return; // Ignore empty enters

    Serial.print(F("Handheld Input Received: \""));
    Serial.print(input);
    Serial.println(F("\""));

    // Handle a Clear command
    if (input.equalsIgnoreCase("c")) {
      Serial.println(F("  [OSC Packet] -> /eos/cmd = \"CLEAR\""));
      Serial.println(F("-----------------------------------------------"));
      return;
    }

    // Handle a Fader Movement Command (e.g., f1v75)
    if (input.startsWith("f") && input.indexOf("v") > 0) {
      int vIndex = input.indexOf("v");
      String faderNum = input.substring(1, vIndex);
      String faderVal = input.substring(vIndex + 1);
      
      // Convert 0-100% to a 0.0 - 1.0 decimal value for ETC Eos
      float oscPercent = faderVal.toInt() / 100.0;
      
      Serial.print(F("  [OSC Packet] -> /eos/fader/"));
      Serial.print(faderNum);
      Serial.print(F("/1 = "));
      Serial.println(oscPercent, 2);
      Serial.println(F("-----------------------------------------------"));
      return;
    }

    // Process a standard Channel Command String
    String eosCommand = "";
    for (unsigned int i = 0; i < input.length(); i++) {
      char c = input.charAt(i);
      
      if (c == 't' || c == 'T') eosCommand += " THRU ";
      else if (c == 'a' || c == 'A') eosCommand += " AT ";
      else if (c == 'f' || c == 'F') eosCommand += " FULL";
      else eosCommand += c; // Keep numbers exactly as they are
    }

    // Output the final formatted command that gets piped to the booth station
    Serial.print(F("  [LoRa Wireless Broadcast] -> Beaming packet over 915MHz...\n"));
    Serial.print(F("  [Booth Base Station Output] -> /eos/cmd = \""));
    Serial.print(eosCommand);
    Serial.println(F("\""));
    Serial.println(F("-----------------------------------------------"));
  }
}