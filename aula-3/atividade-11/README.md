# Atividade 11 — Temporizador de cozinha

## Plataforma e link

- **Plataforma:** Tinkercad
- **Link:** https://www.tinkercad.com/things/c0pLT0MjK21-kaua-11/editel?returnTo=%2Fclassrooms%2F7OjAnbHLZRm%2Factivities%2F4iyOzX8sN5v%3Fview%3Dwork%26type%3Dall

## Imagem do protótipo

<img width="560" height="429" alt="image" src="https://github.com/user-attachments/assets/3191c9b2-57ed-4e90-aca0-1a35789a05f3" />

## Componentes utilizados

- Arduino Uno
- Display LCD 16x2 com I2C
- 1 botão
- 1 buzzer
- Protoboard
- Jumpers

## Como funciona

O sistema utiliza três estados: AGUARDANDO, CONTANDO e PRONTO.

Ao iniciar, o sistema permanece no estado AGUARDANDO, apresentando uma mensagem no LCD e esperando o usuário pressionar o botão.

Quando o botão é pressionado, o sistema muda para o estado CONTANDO, iniciando uma contagem regressiva de 10 segundos. Durante esse período, o LCD atualiza o tempo restante a cada segundo.

Quando a contagem chega a zero, o sistema muda para o estado PRONTO, acionando o buzzer e apresentando uma mensagem informando que o tempo terminou.

Após pressionar o botão novamente, o buzzer é desligado e o sistema retorna ao estado AGUARDANDO.

O programa utiliza a função millis() para controlar os intervalos de tempo sem depender de longos delay(), além de organizar o funcionamento por meio de funções para iniciar a contagem, atualizar o tempo e confirmar a finalização.

## Testes realizados

| Teste | Resultado esperado | Resultado observado |
|---|---|---|
| Iniciar o sistema | Exibir a mensagem inicial no LCD | Aprovado |
| Pressionar o botão | Iniciar a contagem de 10 segundos | Aprovado |
| Durante a contagem | Atualizar o tempo no LCD a cada segundo | Aprovado |
| Finalizar a contagem | Acionar o buzzer e apresentar mensagem de conclusão | Aprovado |
| Pressionar o botão após finalizar | Desligar o buzzer e retornar ao início | Aprovado |
