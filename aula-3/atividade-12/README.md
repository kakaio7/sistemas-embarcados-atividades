# Atividade 12 — Preparo de pedido

## Plataforma e link

- **Plataforma:** Tinkercad
- **Link:** https://www.tinkercad.com/things/h4oWG5FGCkH/editel?returnTo=%2Fclassrooms%2F7OjAnbHLZRm%2Factivities%2F4iyOzX8sN5v%3Fview%3Dwork%26type%3Dall

## Imagem do protótipo

<img width="562" height="419" alt="image" src="https://github.com/user-attachments/assets/4ffbbfbd-a8e1-4a82-870f-39bb8036a4c4" />

## Componentes utilizados

- Arduino Uno
- Display LCD 16x2 com I2C
- 2 botões
- 1 buzzer
- Protoboard
- Jumpers

## Como funciona

O sistema utiliza quatro estados: PEDIDO_RECEBIDO, PREPARANDO, PRONTO e ENTREGUE.

Ao iniciar, o sistema permanece no estado PEDIDO_RECEBIDO, apresentando uma mensagem no LCD informando que o pedido foi recebido e aguardando o usuário pressionar o primeiro botão.

Quando o primeiro botão é pressionado, o sistema muda para o estado PREPARANDO, iniciando uma contagem regressiva de 10 segundos, que é apresentada no LCD e atualizada a cada segundo.

Quando a contagem termina, o sistema muda para o estado PRONTO, apresentando uma mensagem no LCD e acionando o buzzer com uma sequência de notas musicais para avisar que o pedido está pronto.

O segundo botão permite confirmar a entrega, fazendo o sistema mudar para o estado ENTREGUE. Nesse momento, o LCD apresenta uma mensagem de agradecimento e o buzzer permanece desligado.

Após dois segundos, o sistema retorna automaticamente ao estado PEDIDO_RECEBIDO, permitindo iniciar um novo atendimento.

O programa utiliza a função millis() para controlar a contagem regressiva e a duração das notas do buzzer sem depender de longos delay(). Também utiliza funções para organizar o início do preparo, a atualização da contagem, a melodia, a confirmação da entrega e o retorno ao início.

## Testes realizados

| Teste | Resultado esperado | Resultado observado |
|---|---|---|
| Iniciar o sistema | Exibir a mensagem de pedido recebido | Aprovado |
| Pressionar o primeiro botão | Iniciar o preparo e a contagem regressiva | Aprovado |
| Durante a contagem | Atualizar o tempo no LCD a cada segundo | Aprovado |
| Finalizar a contagem | Exibir pedido pronto e tocar a melodia no buzzer | Aprovado |
| Pressionar o segundo botão | Confirmar a entrega e apresentar mensagem de agradecimento | Aprovado |
| Após a entrega | Retornar ao estado inicial depois de dois segundos | Aprovado |
