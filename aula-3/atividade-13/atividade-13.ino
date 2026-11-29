const int ledVermelho = 10;
const int ledAmarelo = 9;
const int ledVerde = 8;
const int ledPedestre = 11;
const int botao = 2;

const int VERMELHO = 0;
const int AMARELO = 1;
const int VERDE = 2;
const int AMARELO_TRAVESSIA = 3;
const int TRAVESSIA = 4;

int estadoAtual = VERMELHO;

unsigned long tempoAnterior = 0;
unsigned long tempoDebounce = 0;

int ultimaLeitura = HIGH;
int estadoBotao = HIGH;

bool solicitacao = false;

void apagarLuzes() {
  digitalWrite(ledVermelho, LOW);
  digitalWrite(ledAmarelo, LOW);
  digitalWrite(ledVerde, LOW);
  digitalWrite(ledPedestre, LOW);
}

void mudarEstado(int novoEstado) {
  estadoAtual = novoEstado;
  tempoAnterior = millis();

  apagarLuzes();

  if (estadoAtual == VERMELHO) {
    digitalWrite(ledVermelho, HIGH);
  }

  if (estadoAtual == AMARELO ||
      estadoAtual == AMARELO_TRAVESSIA) {
    digitalWrite(ledAmarelo, HIGH);
  }

  if (estadoAtual == VERDE) {
    digitalWrite(ledVerde, HIGH);
  }

  if (estadoAtual == TRAVESSIA) {
    digitalWrite(ledVermelho, HIGH);
    digitalWrite(ledPedestre, HIGH);
  }
}

void verificarBotao() {
  int leitura = digitalRead(botao);

  if (leitura != ultimaLeitura) {
    tempoDebounce = millis();
  }

  if (millis() - tempoDebounce >= 50) {
    if (leitura != estadoBotao) {
      estadoBotao = leitura;

      if (estadoBotao == LOW &&
          estadoAtual != AMARELO_TRAVESSIA &&
          estadoAtual != TRAVESSIA) {
        solicitacao = true;
      }
    }
  }

  ultimaLeitura = leitura;
}

void atualizarSemaforo() {
  unsigned long agora = millis();

  if (estadoAtual == VERMELHO) {
    if (solicitacao) {
      solicitacao = false;
      mudarEstado(AMARELO_TRAVESSIA);
    } else if (agora - tempoAnterior >= 3000) {
      mudarEstado(AMARELO);
    }
  }

  else if (estadoAtual == AMARELO) {
    if (agora - tempoAnterior >= 1500) {
      mudarEstado(VERDE);
    }
  }

  else if (estadoAtual == VERDE) {
    if (solicitacao) {
      solicitacao = false;
      mudarEstado(AMARELO_TRAVESSIA);
    } else if (agora - tempoAnterior >= 3000) {
      mudarEstado(VERMELHO);
    }
  }

  else if (estadoAtual == AMARELO_TRAVESSIA) {
    if (agora - tempoAnterior >= 3000) {
      mudarEstado(TRAVESSIA);
    }
  }

  else if (estadoAtual == TRAVESSIA) {
    if (agora - tempoAnterior >= 5000) {
      mudarEstado(VERMELHO);
    }
  }
}

void setup() {
  pinMode(ledVermelho, OUTPUT);
  pinMode(ledAmarelo, OUTPUT);
  pinMode(ledVerde, OUTPUT);
  pinMode(ledPedestre, OUTPUT);
  pinMode(botao, INPUT_PULLUP);

  mudarEstado(VERMELHO);
}

void loop() {
  verificarBotao();
  atualizarSemaforo();
}
