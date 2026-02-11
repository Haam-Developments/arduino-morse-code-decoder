#define BUTTON_PIN 2
#define LED_PIN 13
#define buzz_pin 8

unsigned long pressStart = 0;
unsigned long releaseTime = 0;

String morseBuffer = "";

void setup() {
  pinMode(BUTTON_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(buzz_pin, OUTPUT);
  digitalWrite(buzz_pin, HIGH);

  Serial.begin(9600);
  Serial.println("Morse Code Decoder Ready");
}

void loop() {
  int buttonState = digitalRead(BUTTON_PIN);

  // Button pressed
  if (buttonState == HIGH && pressStart == 0) {
    pressStart = millis();
    digitalWrite(LED_PIN, HIGH);
    digitalWrite(buzz_pin, LOW);
  }

  // Button released
  if (buttonState == LOW && pressStart != 0) {
    unsigned long pressDuration = millis() - pressStart;
    pressStart = 0;
    digitalWrite(LED_PIN, LOW);
    digitalWrite(buzz_pin, HIGH);

    if (pressDuration < 300) {
      morseBuffer += ".";
      Serial.print(".");
    } else {
      morseBuffer += "-";
      Serial.print("-");
    }

    releaseTime = millis();
  }

  // Detect end of letter
  if (morseBuffer.length() > 0 && millis() - releaseTime > 1000) {
    char letter = decodeMorse(morseBuffer);
    Serial.print(" -> ");
    Serial.println(letter);
    morseBuffer = "";
  }
}

char decodeMorse(String code) {
  if (code == ".-") return 'A';
  if (code == "-...") return 'B';
  if (code == "-.-.") return 'C';
  if (code == "-..") return 'D';
  if (code == ".") return 'E';
  if (code == "..-.") return 'F';
  if (code == "--.") return 'G';
  if (code == "....") return 'H';
  if (code == "..") return 'I';
  if (code == ".---") return 'J';
  if (code == "-.-") return 'K';
  if (code == ".-..") return 'L';
  if (code == "--") return 'M';
  if (code == "-.") return 'N';
  if (code == "---") return 'O';
  if (code == ".--.") return 'P';
  if (code == "--.-") return 'Q';
  if (code == ".-.") return 'R';
  if (code == "...") return 'S';
  if (code == "-") return 'T';
  if (code == "..-") return 'U';
  if (code == "...-") return 'V';
  if (code == ".--") return 'W';
  if (code == "-..-") return 'X';
  if (code == "-.--") return 'Y';
  if (code == "--..") return 'Z';

  return '?';
}
