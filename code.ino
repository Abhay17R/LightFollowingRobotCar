#define M1 2
#define M2 3
#define M3 4
#define M4 5
#define BZ 11
#define S1 A0
#define S2 A1
#define SW 9

int prevsw = LOW;   
int currstate = 0;

void setup() {
  pinMode(M1, OUTPUT);
  pinMode(M2, OUTPUT);
  pinMode(M3, OUTPUT);
  pinMode(M4, OUTPUT);
  pinMode(BZ, OUTPUT);
  pinMode(S1, INPUT_PULLUP);
  pinMode(S2, INPUT_PULLUP);
  pinMode(SW, INPUT);  

  Serial.begin(9600);
  Serial.println("Robot Initialized | Mode: 0 (Song 1)");
}

bool checkSwitch() {
  int sw = digitalRead(SW);
  bool changed = false;

  if (prevsw == LOW && sw == HIGH) {
    delay(50); 
    if (digitalRead(SW) == HIGH) {
      currstate = (currstate + 1) % 3;
      changed = true;
      Serial.print("Mode Changed: ");
      Serial.print(currstate);
      if (currstate == 0) Serial.println(" (Song 1)");
      else if (currstate == 1) Serial.println(" (Song 2)");
      else Serial.println(" (No Song)");
    }
  }
  prevsw = sw;
  return changed;
}

bool responsiveDelay(long ms) {
  long start = millis();
  while (millis() - start < ms) {
    if (checkSwitch()) return true;
    if (digitalRead(S1) == LOW || digitalRead(S2) == LOW) return true;
    delay(1);
  }
  return false;
}

void loop() {
  if (checkSwitch()) noTone(BZ);

  int s1 = digitalRead(S1);
  int s2 = digitalRead(S2);

  if (s1 == LOW && s2 == LOW) {
    digitalWrite(M1, LOW);
    digitalWrite(M2, HIGH);
    digitalWrite(M3, LOW);
    digitalWrite(M4, HIGH);
  } 
  else if (s1 == HIGH && s2 == LOW) {
    digitalWrite(M1, HIGH);
    digitalWrite(M2, LOW);
    digitalWrite(M3, LOW);
    digitalWrite(M4, HIGH);
  } 
  else if (s1 == LOW && s2 == HIGH) {
    digitalWrite(M1, LOW);
    digitalWrite(M2, HIGH);
    digitalWrite(M3, HIGH);
    digitalWrite(M4, LOW);
  } 
  else {
    digitalWrite(M1, LOW);
    digitalWrite(M2, LOW);
    digitalWrite(M3, LOW);
    digitalWrite(M4, LOW);

    switch (currstate) {
      case 0: song1(); break;
      case 1: song2(); break;
      case 2:
        while (digitalRead(S1) == HIGH && digitalRead(S2) == HIGH) {
          if (checkSwitch()) break;
        }
        break;
    }
  }
}

void song1() {
  int melody[] = {330, 330, 330, 494, 440, 494, 392, 440, 523, 494,
                  330, 330, 330, 494, 440, 494, 392, 440, 392, 370,
                  330, 330, 247, 220, 247, 392, 440, 392, 370};
  int noteDurations[] = {6,6,4,6,7,4,4,4,4,1,6,6,4,6,7,4,4,4,4,1,
                         6,6,4,6,7,4,4,4,1};
  int totalNotes = sizeof(melody) / sizeof(melody[0]);
  
  for (int i = 0; i < totalNotes; i++) {
    int noteDuration = 1000 / noteDurations[i];
    tone(BZ, melody[i], noteDuration);
    if (responsiveDelay(noteDuration * 1.65)) { noTone(BZ); return; }
    noTone(BZ);
  }
}

void song2() {
  int melody[] = {262, 262, 294, 262, 349, 330, 262, 262, 294, 262, 392, 349,
                  262, 262, 523, 440, 349, 330, 294, 466, 466, 440, 349, 392, 349};
  int noteDurations[] = {250,250,500,500,500,1000,250,250,500,500,500,1000,
                         250,250,500,500,500,500,1000,250,250,500,500,500,1000};
  int totalNotes = sizeof(melody) / sizeof(melody[0]);

  for (int i = 0; i < totalNotes; i++) {
    tone(BZ, melody[i], noteDurations[i]);
    if (responsiveDelay(noteDurations[i] * 1.3)) { noTone(BZ); return; }
    noTone(BZ);
  }
}