#include <LiquidCrystal.h>
int rs = 2;
int enable = 3;
int d4 = 5;
int d5 = 6;
int d6 = 7;
int d7 = 9;
int button = 8;

LiquidCrystal lcd(rs, enable, d4, d5, d6, d7);
boolean GAMESTARTED = false;
boolean dinoAIR = false;
int score = 0;
int dinosec = 0;
int treesec = 0;
int treeloc[3] = {7, 11, 15};


void setup() {
  pinMode(button, INPUT_PULLUP);
  lcd.begin(16, 2);
  byte dino[8] = {
    B00000,
    B00111,
    B00101,
    B00111,
    B11100,
    B11110,
    B01100,
    B01100
  };

  byte tree[8] = {
    B11011,
    B11011,
    B11011,
    B00100,
    B00100,
    B00100,
    B00100,
    B00100
  };
  lcd.createChar(0, dino);
  lcd.createChar(1, tree);
  lcd.setCursor(0, 0);

  lcd.print("PRESS TO START");

  Serial.begin(9600);
}


void loop() {
  static int last_button = HIGH;
  int current_button = digitalRead(button);
  Serial.println(current_button);

  if (current_button == 0 && GAMESTARTED == false) {
    lcd.clear();
    lcd.setCursor(15, 0);
    lcd.print(score);
    GAMESTARTED = true;
    lcd.setCursor(3, 1);
    lcd.write(byte(0));

    for (int i = 7; i < 16; i = i + 4) {
      lcd.setCursor(i, 1);
      lcd.write(byte(1));
    }
  }

  if (GAMESTARTED == true) {
    lcd.setCursor(15, 0);
    lcd.print(score);

    int currentmillis = millis();

    if (currentmillis - dinosec > 800 && dinoAIR == true) {
      lcd.setCursor(3, 0);
      lcd.print(" ");
      lcd.setCursor(3, 1);
      lcd.write(byte(0));
      dinosec = currentmillis;
      dinoAIR = false;
    }

    if (current_button == 0 && dinoAIR == false && last_button == HIGH) {
      lcd.setCursor(3, 1);
      lcd.print(" ");
      lcd.setCursor(3, 0);
      lcd.write(byte(0));
      dinosec = currentmillis;
      dinoAIR = true;
    }

    last_button = current_button;

    if (currentmillis - treesec > 300) {
      treesec = currentmillis;
      for (int a = 0; a < 3; a++) {

        int oldpos = treeloc[a];
        lcd.setCursor(oldpos, 1);
        lcd.print(" ");

        treeloc[a]--;
        int newpos = treeloc[a];
        
        Serial.println(treeloc[a]);

        if (oldpos == 3 && dinoAIR == false) {
          lcd.clear();
          lcd.setCursor(15, 0);
          lcd.print(score);
          lcd.setCursor(1, 0);
          lcd.print("GAME OVER");
          lcd.setCursor(1, 1);
          lcd.print("SCORE: ");
          lcd.print(score);


          GAMESTARTED = false;
          score  = 0;
          return;
        } 
        if (oldpos == 3 && dinoAIR == true) {
          score = score + 1;
          lcd.setCursor(15, 0);
          lcd.print(score);
        } 
        else if (newpos < 0) {
          treeloc[a] = 15;
          newpos= 15;

        }
        lcd.setCursor(newpos, 1);
        lcd.write(byte(1));

      }
      treesec = currentmillis;
    }
      
  }
}

