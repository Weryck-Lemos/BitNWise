# 🧠 Bit'N Wise

O **Bit'N Wise** é um projeto interativo desenvolvido com o **ESP32**, que transforma o aprendizado de **números binários** em um desafio divertido e educativo.  
O jogador precisa representar corretamente um número decimal, exibido aleatoriamente, através de **5 botões** que controlam **5 LEDs**, onde cada LED corresponde a um bit e **1 botão** para confirmar.

---

## 🎯 Objetivo

O objetivo do jogo é **converter números decimais para binário** dentro de um **tempo limitado**.  
Cada botão acende (1) ou apaga (0) um LED, representando um bit da sequência binária.  
No final de cada rodada, o sistema verifica se a combinação formada pelo jogador corresponde ao número gerado e exibe a **pontuação**.

---

## ⚙️ Funcionamento

1. O ESP32 gera um **número aleatório** entre 0 e 31.  
2. Esse número é exibido ao jogador (por display ou via Serial).  
3. O jogador aciona os **6 botões** correspondentes aos bits do número binário.  
4. O jogador terá 30 segundos para acertar a maior quantidade de represetanções binárias
5. Ao final será exibida a pontuação

---

## 💡 Exemplo

Se o número exibido for **19**,

os LEDs 1, 2 e 5 devem estar **acesos**, enquanto os demais permanecem **apagados**.

---

## 🔌 Componentes Utilizados

| Componente | Quantidade | Descrição |
|-------------|-------------|-----------|
| ESP32 | 1 | Microcontrolador principal do projeto |
| LEDs | 5 | Representam os bits de 0 a 4 |
| Botões (push-buttons) | 6 | Controlam o estado de cada bit |
| Resistores | 5 | Limitam a corrente e estabilizam o circuito |
| Display | 1 | Mostra o número e a pontuação final |
| Buzzer Ativo | 1 | Alarmes sonoros 
| Protoboard e fios | — | Conexão e montagem do circuito |

---

## 🧾 Conclusão

O projeto **Bit'N Wise** foi desenvolvido com o objetivo de unir aprendizado e diversão, explorando conceitos de eletrônica digital e representação binária de forma interativa.  
Criado especialmente para a **ExpoSE 2025** — Exposição de Sistemas Embarcados da **Universidade Federal do Ceará (UFC)**, o projeto demonstra o potencial do **ESP32** em aplicações educacionais e lúdicas.

**Membros do projeto:**  
- 🧑‍💻 Weryck Lemos  
- 👩‍💻 Kemilly Holanda  

Universidade Federal do Ceará – Campus Quixadá  
ExpoSE 2025 – Exposição de Sistemas Embarcados