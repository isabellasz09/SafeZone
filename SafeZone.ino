#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo barreira;

int ldrPin = A0;
int ledVerde = 8;
int ledVermelho = 9;
int buzzer = 10;
int botaoReset = 7;
int servoPin = 6;

// NOVOS LIMITES
int limiteEscuro = 700;  // acima disso = alerta
int limiteClaro  = 300;  // abaixo disso = seguro
bool alerta = false;

void setup() {
  Serial.begin(9600);

  pinMode(ldrPin, INPUT);
  pinMode(ledVerde, OUTPUT);
  pinMode(ledVermelho, OUTPUT);
  pinMode(buzzer, OUTPUT);
  pinMode(botaoReset, INPUT_PULLUP);

  barreira.attach(servoPin);
  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Sistema SAFEZONE");
  delay(2000);
  lcd.clear();
  lcd.print("Modo Seguro");

  digitalWrite(ledVerde, HIGH);
  barreira.write(0);
}

void loop() {
  int valorLuz = analogRead(ldrPin);
  int botao = digitalRead(botaoReset);

  Serial.print("Valor LDR: ");
  Serial.println(valorLuz);
  delay(150);

  // ==== ATIVAR ALERTA QUANDO ESTIVER ESCURO ====
  if (!alerta && valorLuz > limiteEscuro) {
    alerta = true;
    digitalWrite(ledVerde, LOW);
    digitalWrite(ledVermelho, HIGH);
    digitalWrite(buzzer, HIGH);
    barreira.write(90);
    lcd.clear();
    lcd.print("ALERTA!");
    lcd.setCursor(0, 1);
    lcd.print("Intrusao detectada");
  }

  // ==== RESETAR QUANDO APERTAR O BOTAO ====
  if (alerta && botao == LOW) {
    alerta = false;
    digitalWrite(ledVermelho, LOW);
    digitalWrite(buzzer, LOW);
    digitalWrite(ledVerde, HIGH);
    barreira.write(0);
    lcd.clear();
    lcd.print("Sistema Seguro");
  }
}
