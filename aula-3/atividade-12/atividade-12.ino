#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const int botaoIniciar = 2;
const int botaoEntregar = 3;
const int buzzer = 8;

enum Estado {
  PEDIDO_RECEBIDO,
  PREPARANDO,
  PRONTO,
  ENTREGUE
};

Estado estadoAtual = PEDIDO_RECEBIDO;

int tempoRestante = 10;

int ultimoIniciar = HIGH;
int ultimoEntregar = HIGH;

unsigned long tempoAnterior = 0;
unsigned long tempoFinalizacao = 0;
unsigned long tempoNota = 0;

int notaAtual = 0;

bool buzzerAtivo = false;

const int notas[] = {
  523, 659, 784, 1047, 784, 1047
};

const int duracoes[] = {
  250, 250, 350, 500, 250, 600
};

const int totalNotas = 6;

void apresentarPedido() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Pedido recebido");
  lcd.setCursor(0, 1);
  lcd.print("Iniciar: botao 1");
}

void iniciarPreparo() {
  estadoAtual = PREPARANDO;
  tempoRestante = 10;
  tempoAnterior = millis();

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Preparando...");
  lcd.setCursor(0, 1);
  lcd.print("Tempo: 10 seg");
}

void iniciarMelodia() {
  notaAtual = 0;
  buzzerAtivo = true;
  tempoNota = millis();

  tone(buzzer, notas[notaAtual]);
}

void atualizarMelodia() {
  if (!buzzerAtivo) return;

  unsigned long agora = millis();

  if (agora - tempoNota >= duracoes[notaAtual]) {
    notaAtual++;
    tempoNota = agora;

    if (notaAtual >= totalNotas) {
      noTone(buzzer);
      buzzerAtivo = false;
    } else {
      tone(buzzer, notas[notaAtual]);
    }
  }
}

void atualizarPreparo() {
  unsigned long agora = millis();

  if (agora - tempoAnterior >= 1000) {
    tempoAnterior += 1000;
    tempoRestante--;

    lcd.setCursor(0, 1);
    lcd.print("Tempo: ");
    lcd.print(tempoRestante);
    lcd.print(" seg   ");

    if (tempoRestante <= 0) {
      estadoAtual = PRONTO;

      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Pedido pronto!");
      lcd.setCursor(0, 1);
      lcd.print("Botao 2 entregar");

      iniciarMelodia();
    }
  }
}

void confirmarEntrega() {
  estadoAtual = ENTREGUE;
  tempoFinalizacao = millis();

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Pedido entregue!");
  lcd.setCursor(0, 1);
  lcd.print("Obrigado!");

  noTone(buzzer);
  buzzerAtivo = false;
}

void reiniciarSistema() {
  estadoAtual = PEDIDO_RECEBIDO;
  apresentarPedido();
}

void setup() {
  pinMode(botaoIniciar, INPUT_PULLUP);
  pinMode(botaoEntregar, INPUT_PULLUP);
  pinMode(buzzer, OUTPUT);

  lcd.init();
  lcd.backlight();

  apresentarPedido();
}

void loop() {
  unsigned long agora = millis();

  int leituraIniciar = digitalRead(botaoIniciar);
  int leituraEntregar = digitalRead(botaoEntregar);

  bool iniciarPressionado =
    leituraIniciar == LOW && ultimoIniciar == HIGH;

  bool entregarPressionado =
    leituraEntregar == LOW && ultimoEntregar == HIGH;

  if (estadoAtual == PEDIDO_RECEBIDO) {
    if (iniciarPressionado) {
      iniciarPreparo();
    }
  }

  else if (estadoAtual == PREPARANDO) {
    atualizarPreparo();
  }

  else if (estadoAtual == PRONTO) {
    atualizarMelodia();

    if (entregarPressionado) {
      confirmarEntrega();
    }
  }

  else if (estadoAtual == ENTREGUE) {
    if (agora - tempoFinalizacao >= 2000) {
      reiniciarSistema();
    }
  }

  ultimoIniciar = leituraIniciar;
  ultimoEntregar = leituraEntregar;
}
