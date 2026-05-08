# Projeto de Cofre Eletrónico (CCM520)

<img width="650" height="506" alt="Captura de Tela 2026-05-08 às 15 57 05" src="https://github.com/user-attachments/assets/47b34519-0342-4656-8eeb-f8f9aa42e88d" />

Este projeto consiste num sistema de segurança para um cofre eletrónico utilizando a plataforma Arduino. O sistema valida uma senha de 4 dígitos inserida pelo utilizador através de um potenciómetro e botões de controlo, possuindo também um sensor de luminosidade como condição de funcionamento.

## Funcionalidades

* **Validação de Senha**: O sistema possui uma senha predefinida (`8, 1, 9, 2`) que deve ser correspondida para libertar o acesso.
* **Interface LCD**: Exibição em tempo real do estado do cofre, da seleção de números e da senha inserida.
* **Controlo por Potenciómetro**: A seleção dos números (0-9) é feita através de um potenciómetro ligado à porta analógica A0.
* **Sensor de Luminosidade (LDR)**: O sistema apenas funciona se houver luz suficiente no ambiente (luminosidade > 50%). Caso contrário, o sistema bloqueia e acende um LED vermelho.
* **Feedback Sonoro e Visual**:
    * **Sucesso**: LED verde acende e um sinal sonoro triplo é emitido.
    * **Erro**: LED vermelho acende e um sinal sonoro longo é emitido.

## Esquema de Pinos (Pinout)

| Componente | Pino Arduino | Tipo |
| :--- | :--- | :--- |
| **LCD RS** | 12 | Digital |
| **LCD Enable** | 11 | Digital |
| **LCD D4** | 5 | Digital |
| **LCD D5** | 4 | Digital |
| **LCD D6** | 3 | Digital |
| **LCD D7** | 2 | Digital |
| **Potenciómetro (Seleção)** | A0 | Analógico |
| **LDR (Luminosidade)** | A1 | Analógico |
| **Botão 1 (Confirmar)** | 10 | Digital (INPUT) |
| **Botão 2 (Reset)** | 9 | Digital (INPUT) |
| **Buzzer** | 8 | Digital (OUTPUT) |
| **LED Verde (Sucesso)** | 7 | Digital (OUTPUT) |
| **LED Vermelho (Erro/Bloqueio)** | 6 | Digital (OUTPUT) |

## Instruções de Utilização

1.  **Luminosidade**: O sistema monitoriza a luz ambiente. Se a luminosidade for inferior a 50%, o LCD exibirá "Luminosidade muito baixa" e o LED vermelho acenderá, bloqueando o input.
2.  **Seleção de Números**: Rode o potenciómetro para escolher um dígito entre 0 e 9. O valor atual é mostrado na linha inferior do LCD.
3.  **Introduzir Senha**: Prima o **Botão 1** para confirmar o dígito selecionado. Repita o processo para os 4 dígitos.
4.  **Verificação**: 
    * Se a senha estiver correta, o LCD exibe "Confre Liberado!", o LED verde acende e soam 3 bipes.
    * Se a senha estiver incorreta, o LCD exibe "Senha errada!", o LED vermelho acende e soa um bipe longo.
5.  **Reiniciar**: Prima o **Botão 2** a qualquer momento para limpar a senha em curso ou para voltar ao estado inicial após uma tentativa.

## Lógica do Código

* **Senha Mestra**: Definida no código como `{8, 1, 9, 2}`.
* **Mapeamento**: O valor analógico do potenciómetro (0-1023) é mapeado para um intervalo de 0 a 9 para facilitar a escolha.
* **Controlo de Estado**: Utiliza variáveis como `pos_atual` para rastrear o progresso da senha e `sistema_travado` para impedir entradas após a verificação até que o sistema seja reiniciado.

## Alunos

* **Nome**: Arthur Barbosa Zanvetor **R.A.**: 24.124.063-9
* **Nome**: Bernardo Norberto Castaldelli **R.A.**: 24.124.007-6
