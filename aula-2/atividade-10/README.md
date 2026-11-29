# Atividade 10 — Menu de mensagens

## Plataforma e link

- **Plataforma:** Tinkercad
- **Link:** https://www.tinkercad.com/things/lbLRkXpI6AB/editel?returnTo=%2Fclassrooms%2F7OjAnbHLZRm%2Factivities%2F4iyOzX8sN5v%3Fview%3Dwork%26type%3Dall

## Imagem do protótipo

<img width="413" height="341" alt="image" src="https://github.com/user-attachments/assets/139c964c-2461-46d0-a31d-860b76b3bfd4" />

## Componentes utilizados

- Arduino Uno
- Display LCD I2C 16x2
- 2 botões
- Protoboard
- Jumpers

## Como funciona

O sistema utiliza um menu interativo com quatro mensagens armazenadas em um array.

Ao iniciar, o LCD apresenta a primeira mensagem do menu. O botão de avançar permite navegar entre as mensagens, enquanto o botão de selecionar confirma a mensagem que está sendo exibida.

Após a confirmação, o sistema apresenta a mensagem escolhida durante dois segundos. Em seguida, retorna automaticamente ao início do menu, permitindo realizar uma nova seleção.

O programa utiliza as funções `apresentarItem()` para exibir a mensagem atual e `confirmarSelecao()` para confirmar a escolha. Também utiliza botões configurados com `INPUT_PULLUP` para controlar a navegação e a seleção das mensagens.

## Testes realizados

| Teste | Resultado esperado | Resultado observado |
|---|---|---|
| Iniciar o sistema | Exibir a primeira mensagem no LCD | Aprovado |
| Pressionar o botão avançar | Exibir a próxima mensagem | Aprovado |
| Avançar após a última mensagem | Retornar à primeira mensagem | Aprovado |
| Pressionar o botão selecionar | Confirmar a mensagem escolhida | Aprovado |
| Aguardar após a confirmação | Retornar ao início do menu | Aprovado |
| Navegar entre as mensagens | Exibir corretamente as quatro mensagens | Aprovado |
