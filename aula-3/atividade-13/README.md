# Atividade 13 — Travessia de pedestres

## Plataforma e link

**Plataforma:** Tinkercad

**Link:** https://www.tinkercad.com/things/3gg6gS1CzpL/editel?returnTo=%2Fclassrooms%2F7OjAnbHLZRm%2Factivities%2F4iyOzX8sN5v%3Fview%3Dwork%26type%3Dall

## Imagem do protótipo

<img width="539" height="312" alt="image" src="https://github.com/user-attachments/assets/db698f48-3748-44fa-9483-263bde09c233" />

## Componentes utilizados

- 1 Arduino Uno
- 1 LED vermelho
- 1 LED amarelo
- 1 LED verde
- 1 LED verde para pedestres
- 4 resistores de 220 Ω
- 1 botão
- 1 protoboard
- Jumpers

## Como funciona

O projeto simula um semáforo com solicitação de travessia para pedestres.

No funcionamento normal, o semáforo segue uma sequência automática: vermelho, amarelo e verde. Cada luz acende individualmente, apagando a anterior antes de acender a próxima.

Quando o botão é pressionado, o sistema registra a solicitação de travessia. O semáforo executa a sequência de amarelo, vermelho e libera a passagem dos pedestres por meio do LED verde.

Após o tempo de travessia, o LED dos pedestres apaga e o semáforo retorna automaticamente ao funcionamento normal.

O controle dos intervalos é realizado utilizando `millis()`, sem interromper o funcionamento do programa com esperas longas. O sistema também impede que duas sequências de travessia sejam iniciadas simultaneamente.

## Testes realizados

| Teste | Resultado esperado | Resultado observado |
|---|---|---|
| Funcionamento normal | Alternar entre vermelho, amarelo e verde | Aprovado |
| Acionamento do botão | Registrar a solicitação de travessia | Aprovado |
| Mudança para amarelo | Acender o amarelo antes da travessia | Aprovado |
| Liberação da travessia | Acender vermelho dos carros e verde dos pedestres | Aprovado |
| Finalização da travessia | Apagar o verde dos pedestres | Aprovado |
| Retorno automático | Retomar a sequência normal | Aprovado |
| Controle de tempo | Utilizar `millis()` nos intervalos | Aprovado |
| Solicitações durante a sequência | Não iniciar duas travessias simultaneamente | Aprovado |
