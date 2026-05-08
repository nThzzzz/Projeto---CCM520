
#include <LiquidCrystal.h>

LiquidCrystal lcd_1(12, 11, 5, 4, 3, 2);

int Botao1 = 0;
int Botao2 = 0;
int senha_certa[] = {8, 1, 9, 2};
int senha_atual[] = {-1, -1, -1, -1};
int pos_atual = 0;
int lcd_limpo = 0;
int sistema_travado = 0;

void limpa_lcd() {
  lcd_1.setCursor(0, 0);
  lcd_1.print("Senha: _ _ _ _  ");
  lcd_1.setCursor(0, 1);
  lcd_1.print("Selecao: _      ");

  for (int i = 0; i < 4; i++) {
    senha_atual[i] = -1;
  }
  lcd_limpo = 1;
  sistema_travado = 0;
  pos_atual = 0;
}

void setup() {
  lcd_1.begin(16, 2); // Set up the number of columns and rows on the LCD.

  // Print a message to the LCD.
  limpa_lcd();
  Serial.begin(9600);

  pinMode(A0, INPUT); // potenciometro
  pinMode(A1, INPUT); // luz
  pinMode(7, OUTPUT); // Led verde
  pinMode(6, OUTPUT); // Led vermelho
  pinMode(10, INPUT); // Botao
  pinMode(9, INPUT);  // Botal
  pinMode(8, OUTPUT); // Som
}

void loop() {
  int luminosidade = analogRead(A1);
  luminosidade = map(luminosidade, 0, 1023, 0, 100);

  if (luminosidade < 50) {
    lcd_1.setCursor(0, 0);
    lcd_1.print("Luminosidade    ");
    lcd_1.setCursor(0, 1);
    lcd_1.print("muito baixa.    ");
    lcd_limpo = 0;
    digitalWrite(6, HIGH);
    return;
  }

  Botao1 = digitalRead(10);
  Botao2 = digitalRead(9);

  if (!lcd_limpo or Botao2 == LOW) {
    limpa_lcd();
    lcd_limpo = 1;
    delay(200);
  }

  if (sistema_travado) {
    return;
  }

  int pos = analogRead(A0);
  pos = map(pos, 0, 1023, 0, 9);

  digitalWrite(6, LOW);
  digitalWrite(7, LOW);
  lcd_1.setCursor(9, 1);
  lcd_1.print(pos);
  lcd_1.print(" ");
  if (Botao1 == LOW) {
    if (pos_atual < 4) {
      senha_atual[pos_atual] = pos;

      lcd_1.setCursor(7 + pos_atual * 2, 0);
      lcd_1.print(pos);

      pos_atual++;
    }

    delay(200);
  }

  if (pos_atual == 4) {
    int ok = 1;

    for (int i = 0; i < 4 and ok; i++) {
      ok &= (senha_atual[i] == senha_certa[i]);
    }

    sistema_travado = 1;
    if (ok) {
      digitalWrite(7, HIGH);
      lcd_1.setCursor(0, 0);
      lcd_1.print("Confre Liberado!");
      lcd_1.setCursor(0, 1);
      lcd_1.print("(Botao 2 volta) ");

      for (int i = 0; i < 3; i++) {
        tone(8, 392);
        delay(200);
        noTone(8);
        delay(100);
      }
    } else {
      digitalWrite(6, HIGH);
      lcd_1.setCursor(0, 0);
      lcd_1.print("Senha errada!   ");
      lcd_1.setCursor(0, 1);
      lcd_1.print("(Botao 2 volta) ");

      tone(8, 262);
      delay(1000);
      noTone(8);
    }
  }
}
