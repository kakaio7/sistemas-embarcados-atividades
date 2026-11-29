#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const int botao = 2;
const int buzzer = 8;

enum Estado {
  AGUARDANDO,
  CONTANDO,
  PRONTO
};

Estado estadoAtual = AGUARDANDO;

unsigned long tempoAnterior = 0;
unsigned long tempoBuzzer = 0;

int tempoRestante = 10;
int ultimoEstadoBotao = HIGH;

bool buzzerAtivo = false;

void apresentarInicio() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Temporizador");
  lcd.setCursor(0, 1);
  lcd.print("Pressione iniciar");
}

void iniciarContagem() {
  tempoRestante = 10;
  tempoAnterior = millis();
  estadoAtual = CONTANDO;

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Tempo restante:");
  lcd.setCursor(0, 1);
  lcd.print(tempoRestante);
  lcd.print(" segundos");
}

void atualizarContagem() {
  unsigned long agora = millis();

  if (agora - tempoAnterior >= 1000) {
    tempoAnterior = agora;
    tempoRestante--;

    lcd.setCursor(0, 1);
    lcd.print("                ");
    lcd.setCursor(0, 1);

    lcd.print(tempoRestante);
    lcd.print(" segundos");

    if (tempoRestante <= 0) {
      estadoAtual = PRONTO;
      tempoBuzzer = agora;
      buzzerAtivo = true;

      tone(buzzer, 1000);
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Tempo encerrado!");
      lcd.setCursor(0, 1);
      lcd.print("Confirme botao");
    }
  }
}

void confirmarFinalizacao() {
  noTone(buzzer);
  buzzerAtivo = false;

  estadoAtual = AGUARDANDO;
  apresentarInicio();
}

void setup() {
  pinMode(botao, INPUT_PULLUP);
  pinMode(buzzer, OUTPUT);

  lcd.init();
  lcd.backlight();

  apresentarInicio();
}

void loop() {
  int leituraBotao = digitalRead(botao);

  if (estadoAtual == AGUARDANDO) {
    if (leituraBotao == LOW && ultimoEstadoBotao == HIGH) {
      iniciarContagem();
    }
  }

  else if (estadoAtual == CONTANDO) {
    atualizarContagem();
  }

  else if (estadoAtual == PRONTO) {
    if (leituraBotao == LOW && ultimoEstadoBotao == HIGH) {
      confirmarFinalizacao();
    }
  }

  ultimoEstadoBotao = leituraBotao;
}
