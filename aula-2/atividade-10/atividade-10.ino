#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const int botaoAvancar = 2;
const int botaoSelecionar = 3;

String mensagens[] = {
  "Ola, usuario!",
  "Bem-vindo!",
  "Arduino e legal!",
  "Projeto finalizado!"
};

const int totalMensagens = 4;

int mensagemAtual = 0;

int ultimoAvancar = HIGH;
int ultimoSelecionar = HIGH;

void apresentarItem() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Menu mensagens");

  lcd.setCursor(0, 1);
  lcd.print(mensagens[mensagemAtual]);
}

void confirmarSelecao() {
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Mensagem escolhida");

  lcd.setCursor(0, 1);
  lcd.print(mensagens[mensagemAtual]);

  delay(2000);

  mensagemAtual = 0;
  apresentarItem();
}

void setup() {
  pinMode(botaoAvancar, INPUT_PULLUP);
  pinMode(botaoSelecionar, INPUT_PULLUP);

  lcd.init();
  lcd.backlight();

  apresentarItem();
}

void loop() {
  int estadoAvancar = digitalRead(botaoAvancar);
  int estadoSelecionar = digitalRead(botaoSelecionar);

  if (estadoAvancar == LOW && ultimoAvancar == HIGH) {
    mensagemAtual++;

    if (mensagemAtual >= totalMensagens) {
      mensagemAtual = 0;
    }

    apresentarItem();
    delay(200);
  }

  if (estadoSelecionar == LOW && ultimoSelecionar == HIGH) {
    confirmarSelecao();
    delay(200);
  }

  ultimoAvancar = estadoAvancar;
  ultimoSelecionar = estadoSelecionar;
}
