/*************************************************
 * figure out effective time zone based on day of year
 *   daylight savings time from 2nd Sunday in March
 *   ends on first sunday in November
 *   On change, update time
 ********************************************************/

void daylightSavings(){  // triggered at midnight in main loop
  // get month, day, dow
 byte mo = month();
 byte d = day();
 if((mo == 11) && (dow == 0) && (d<8)){  // first sun in nov
  timeZone = -5;  // Eastern Std Time
  getWifiTime();
 }
 else if((mo == 3) && (dow == 0) && (d>8) && (d<15)){  // 2nd sun in Mar
  timeZone = -4;  // Eastern daylight savings Time
  getWifiTime();
 }
}

void checkDST(){  // check for daylight savings time
  bool stdTime = false;   // daylight savings time
  byte mo = month();
  byte d = day();
  dow = weekday()-1;
  if((mo == 12) || (mo < 3)){
    stdTime = true; // standard time during these months
    Serial.println("std time true based on month");
  }
  else if((mo == 11) && (d > dow)){
    stdTime = true;
    Serial.println("std time true Nov");
  }
  else if((mo == 3) && (d < (dow+7))){
    stdTime = true;
    Serial.println("std time true March");
  }
  if(stdTime){ 
    secsSince1900 = now();
  secsSince1900 -= SECS_PER_HOUR;
  setTime(secsSince1900);
  Serial.println("Eastern standard time");
  }

  else Serial.println("daylight savings time");
  Serial.print("month: ");
Serial.print(mo);
Serial.print(", day: ");
Serial.print(d);
Serial.print(", day of week: ");
Serial.println(dow);
serialPrintTime();
showDisplay();

}
