#include <IRremote.h> //including infrared remote header file
// Some parts from
// https://mousa-simple-projects.blogspot.com/2017/08/arduino-220v-ac-dimmer-with-remote.html

//-----( Declare Constants )-----
int RECV_PIN = 3;  // the pin where you connect the output pin of IR sensor
//-----( Declare objects )-----
IRrecv irrecv(RECV_PIN);  // create instance of 'irrecv'
decode_results results;  // create instance of 'decode_results'

void setup()
{
Serial.begin(9600);
irrecv.enableIRIn();  // Start the IR receiver (classic remote)
}
void loop() {

if (irrecv.decode(&results))  // Returns 0 if no data ready, 1 if data ready.
{
  int readResults = results.value;  // Results of decoding are stored in result.value
  Serial.println(" ");
  Serial.print("Code: ");
  Serial.println(results.value);  //prints the value a a button press
  Serial.println(" ");
  irrecv.resume();  // Restart the ISR state machine and Receive the next value
}
}
