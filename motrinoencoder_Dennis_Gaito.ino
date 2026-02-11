const int buttonPin = 1;
const int ledPin = 4;
const int motorPin = 9;
const int PotPin = A5;
const int encoderPin = A2;   // <<< encoder lasciato su A2

const int impulsiPerGiro = 20;   // METTI IL VALORE REALE DEL TUO ENCODER

long impulsi = 0;

bool ledState = false;
bool lastButtonState = HIGH;

bool lastEncoderState = LOW;

unsigned long lastTime = 0;
float rpm = 0;

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(ledPin, OUTPUT);
  pinMode(motorPin, OUTPUT);
  pinMode(PotPin, INPUT);
  pinMode(encoderPin, INPUT_PULLUP);

  Serial.begin(115200);
}

void loop() {

  // ----------- LETTURA ENCODER (senza interrupt) -----------
  bool currentEncoderState = digitalRead(encoderPin);

  if (lastEncoderState == LOW && currentEncoderState == HIGH) {
    impulsi++;   // conta fronte di salita
  }

  lastEncoderState = currentEncoderState;


  // ----------- BOTTONE -----------
  bool buttonState = digitalRead(buttonPin);

  if (lastButtonState == HIGH && buttonState == LOW) {
    ledState = !ledState;
    digitalWrite(ledPin, ledState);
    delay(200);
  }

  lastButtonState = buttonState;


  // ----------- CONTROLLO MOTORE -----------
  if (ledState) {
    int PWM = analogRead(PotPin);
    int motstate = map(PWM, 0, 1023, 0, 255);
    analogWrite(motorPin, motstate);
  } else {
    analogWrite(motorPin, 0);
  }


  // ----------- CALCOLO RPM OGNI 1 SECONDO -----------
  if (millis() - lastTime >= 1000) {

    rpm = (impulsi / (float)impulsiPerGiro) * 60.0;

    Serial.print("Impulsi: ");
    Serial.print(impulsi);
    Serial.print("          |          RPM: ");
    Serial.println(rpm);

    impulsi = 0;
    lastTime = millis();
  }
}