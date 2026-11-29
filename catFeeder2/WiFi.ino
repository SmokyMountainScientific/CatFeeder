/*  WiFi tab, copied from Thermostat25 sketch
*/

const int NTP_PACKET_SIZE = 48; // NTP time is in the first 48 bytes of message
byte packetBuffer[NTP_PACKET_SIZE]; //buffer to hold incoming & outgoing packets

bool getWifiTime(){
   WiFi.begin(ssid, pass);
  Serial.print("connecting with ssid: ");
  Serial.print(ssid);
  Serial.print(", password: ");
  Serial.println(pass);
    if (WiFi.status() != WL_CONNECTED) {
      for(int a = 0; a<10; a++){
    delay(500);
    Serial.print(".");
      } 
  } // end of if wifi not connected

  /*********************************************
   * if WiFi not connected after 10 attempts, exit
   ********************************************/
  if(WiFi.status() != WL_CONNECTED) {
 //   WiFiConnected = false;
    return false;
  }
  
else {
  Serial.print("IP:");
  Serial.println(WiFi.localIP());
  Serial.println("Starting UDP");
  Udp.begin(localPort);
  Serial.print("Local port: ");
  Serial.println(Udp.localPort());
//  Serial.println("waiting for sync");
 // WiFiConnected = true;
  
IPAddress ntpServerIP; // NTP server's ip address
    while (Udp.parsePacket() > 0) ; // discard any previously received packets
  Serial.println("Transmit NTP Request");
  // get a random server from the pool
  WiFi.hostByName(ntpServerName, ntpServerIP);
  Serial.print(ntpServerName);
  Serial.print(": ");
  Serial.println(ntpServerIP);
  sendNTPpacket(ntpServerIP);
  uint32_t beginWait = millis();
  while (millis() - beginWait < 1500) {
    int size = Udp.parsePacket();
    if (size >= NTP_PACKET_SIZE) {
      Serial.println("Received NTP Response");
      Udp.read(packetBuffer, NTP_PACKET_SIZE);  // read packet into the buffer
 //     unsigned long secsSince1900;
      // convert four bytes starting at location 40 to a long integer
      secsSince1900 =  (unsigned long)packetBuffer[40] << 24;
      secsSince1900 |= (unsigned long)packetBuffer[41] << 16;
      secsSince1900 |= (unsigned long)packetBuffer[42] << 8;
      secsSince1900 |= (unsigned long)packetBuffer[43];
      unsigned long offset = 2208988800;
      secsSince1900 -= offset; //2208988800UL;                                                                                                                                                                  secsSince1900 -= 2208988800UL;    // convert ntp time to epoch time (vs 1970)
      secsSince1900 += (timeZone*SECS_PER_HOUR);
      bTimeSet = true;
      setTime(secsSince1900);
      /******************************************************************
       * set period and temperature
       *****************************************************************/
       delay(100);

      h = hour();
      m = minute();
      dow = weekday()-1;
      timeNow = 60*h+m;
    }  // end of packet size test
  }  // end of 1.5 second delay
   if(!bTimeSet){
 Serial.println("No NTP Response :-(");
}
}
WiFi.end();
Serial.println("WiFi ended");
  //     serialPrintTime();
return bTimeSet;
}

void sendNTPpacket(IPAddress &address)
{
  // set all bytes in the buffer to 0
  memset(packetBuffer, 0, NTP_PACKET_SIZE);
  // Initialize values needed to form NTP request
  // (see URL above for details on the packets)
  packetBuffer[0] = 0b11100011;   // LI, Version, Mode
  packetBuffer[1] = 0;     // Stratum, or type of clock
  packetBuffer[2] = 6;     // Polling Interval
  packetBuffer[3] = 0xEC;  // Peer Clock Precision
  // 8 bytes of zero for Root Delay & Root Dispersion
  packetBuffer[12] = 49;
  packetBuffer[13] = 0x4E;
  packetBuffer[14] = 49;
  packetBuffer[15] = 52;
  // all NTP fields have been given values, now
  // you can send a packet requesting a timestamp:
  Udp.beginPacket(address, 123); //NTP requests are to port 123
  Udp.write(packetBuffer, NTP_PACKET_SIZE);
  Udp.endPacket();
}
