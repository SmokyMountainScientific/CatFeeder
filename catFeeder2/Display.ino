byte dispContrast = 1;  // lowest non-zero value still has good contrast

void setupDisplay(){
   display.cp437(true);
    display.setTextColor(SSD1306_WHITE);
     display.ssd1306_command(0x81);
     display.ssd1306_command(dispContrast); 
       display.setTextSize(8);
}

String textToDisplay = "display text";

 void showDisplay(){ 

  h = hour();
  m = minute();
   String minString;
   if(m<10) minString = ":0"+String(m);
  else minString = ":"+String(m);
 /* if(h >12){
    h-=12;
  //  textToDisplay += String(h)+minString;
     textToDisplay = String(h)+minString;
  } else */
  textToDisplay = String(h)+minString;

   display.clearDisplay();
   

    display.setTextSize(4);
    display.setCursor(0,0);
    display.println(textToDisplay);
    delay(100);
    display.display();
 }

 void serialPrintTime(){
      Serial.print("The time is ");
    Serial.print(hour());
    Serial.print(":");
    Serial.print(minute());
    Serial.print(":");
    Serial.print(second());
    Serial.print(", The day is ");
    Serial.print(dow);
    Serial.print(", ");
    Serial.print(month());
    Serial.print(":");
    Serial.print(day());
     Serial.print(":");
    Serial.println(year());
  /*  Serial.print("Profile ");
    //Serial.print(profile);
    
     Serial.print(", Period: ");
      Serial.print(periodNow);
      Serial.print(", set temperature: ");
      Serial.println(setTemp);
*/
 }