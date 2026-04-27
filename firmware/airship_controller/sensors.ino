float temp1(){
/* Read pin 14 thermistor
 *  Code based on:
 *  https://learn.adafruit.com/thermistor/using-a-thermistor
 */
  digitalWrite(THERM1SUPPLY, HIGH);
  //delay(1000);  // See if it takes a while for the read
  // take N samples in a row, with a slight delay
  int NUMSAMPLES = 5;
  int i;
  int average;
  int samples[NUMSAMPLES];
  int SERIESRESISTOR = 10004;
  for (i=0; i< NUMSAMPLES; i++) {
   samples[i] = analogRead(THERM1READ);
   delay(10);  // Replace with millis counting
  }
  // average all the samples out
  average = 0;
  for (i=0; i< NUMSAMPLES; i++) {
     average += samples[i];
  }
  average /= NUMSAMPLES;

  Serial.print("Average analog reading: "); 
  Serial.println(average);
  // convert the value to resistance
  average = (1023 / average) - 1;  // (1023/ADC - 1)
  average = SERIESRESISTOR / average;  // 10K / (1023/ADC - 1)
 
  Serial.print("Thermistor resistance: "); 
  Serial.println(average);
  
  digitalWrite(THERM1SUPPLY, LOW);
  return average;
}

float temp2(){
/* Read pin 14 thermistor
 *  Code based on:
 *  https://web.cecs.pdx.edu/~eas199/B/howto/thermistorArduino/thermistorArduino.pdf
 */
  digitalWrite(THERM1SUPPLY, HIGH);
  delay(1000);  // See if it takes a while for the read
  // take N samples in a row, with a slight delay
  int NUMSAMPLES = 5;
  int i;
  int average;
  int samples[NUMSAMPLES];
  float SERIESRESISTOR = 10007.0;
  float logRt,Rt,T;
  float c1 = 1.009249522e-03, c2 = 2.378405444e-04, c3 = 2.019202697e-07;
  for (i=0; i< NUMSAMPLES; i++) {
   samples[i] = analogRead(THERM1READ);
   delay(10);  // Replace with millis counting
  }
  // average all the samples out
  average = 0;
  for (i=0; i< NUMSAMPLES; i++) {
     average += samples[i];
  }
  average /= NUMSAMPLES;

  Serial.print("Average analog reading: "); 
  Serial.println(average);
  // convert the value to resistance
  Rt = SERIESRESISTOR * (1023.0 / 5.0 - 1.0);
  Serial.print("Thermistor resistance: "); 
  Serial.println(Rt);
  logRt = log(Rt);
  T = ( 1.0 / (c1 + c2*logRt + c3*logRt*logRt*logRt ) ) - 273.15;
  Serial.print("Thermistor temperature: "); 
  Serial.println(T);
  
  digitalWrite(THERM1SUPPLY, LOW);
  return T;
}
