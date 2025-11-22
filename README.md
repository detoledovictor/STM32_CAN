🚀 STM32 CAN Controller
Sistema de Autolatch + Gerenciador de Canais com Timeout

MCU: STM32F042C4U6
Framework: Arduino Core STM32 + HAL (GPIO)

📘 Descrição Geral

Este projeto implementa dois blocos fundamentais em um sistema embarcado baseado em STM32F042:

🟩 1) SysManager – Controle de Auto-Latch de Energia

O SysManager gerencia o circuito de retenção de energia (“latch”), permitindo que o microcontrolador:

mantenha-se ligado após a remoção do sinal externo

detecte quando o acionamento externo é real ou acidental

desligue automaticamente o sistema (auto-kill)

trate interrupções de forma segura

valide o sinal externo durante um tempo determinado (debounce avançado)

O latch funciona combinando:

🔹 Sinal externo → PA8

LOW = usuário apertou botão / sinal válido

HIGH = sem sinal externo

possui pull-up externo, logo o MCU usa GPIO_NOPULL

🔹 Sinal de retenção → PB15

Mantém o sistema energizado quando ativo em nível HIGH.

🟦 2) ChannelManager – Controle de Saídas com Timeout

Gerencia até 6 canais independentes, cada um contendo:

um LED de status

uma saída de energia (PWRx)

mecanismo de timeout automático

lógica ON/OFF reversa

função única de controle (control())

versão leve usando HAL

O ChannelManager garante:

nunca ligar LED e PWR simultaneamente

possibilidade de usar timeout ou canal contínuo

desligamento automático quando o tempo expira