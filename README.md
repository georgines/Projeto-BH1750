# Sistema de Monitoração de Luminosidade com Controle Servo

Sistema embarcado para monitoração contínua de luminosidade ambiente e controle automático de servo motor baseado na intensidade luminosa detectada. Desenvolvido para Raspberry Pi Pico W utilizando o sensor de luminosidade BH1750.

## O que é o projeto

Este projeto implementa um sistema de automação que monitora a intensidade luminosa do ambiente através do sensor BH1750 e controla automaticamente um servo motor proporcional aos níveis de luminosidade detectados. O sistema realiza leituras contínuas, exibe os dados via comunicação serial e ajusta a posição do servo de acordo com um mapeamento linear configurável entre a faixa de luminosidade e os ângulos do servo.

A aplicação é ideal para sistemas de controle de iluminação automática, persianas inteligentes ou qualquer projeto que necessite de resposta automatizada baseada em condições de luminosidade ambiente.

## Funcionalidades

- **Monitoração contínua de luminosidade**: Leitura da intensidade luminosa em lux através do sensor BH1750
- **Controle proporcional de servo motor**: Posicionamento automático do servo baseado na luminosidade detectada
- **Comunicação serial para monitoração**: Transmissão de dados de luminosidade e ângulo do servo via UART
- **Mapeamento linear configurável**: Conversão da faixa de luminosidade (0-600 lux) para ângulos do servo (0°-180°)
- **Sistema de inicialização segura**: Verificação e validação de todos os periféricos antes do funcionamento

## Demonstração do sistema

O sistema fornece feedback contínuo através da comunicação serial, exibindo em tempo real os valores de luminosidade detectados pelo sensor BH1750 e o ângulo correspondente aplicado ao servo motor.

![Resultado da comunicação UART](img/resultado_uart.png)

## Estrutura de arquivos

```
Projeto BH1750/
├── CMakeLists.txt              # Configuração principal do build
├── main.cpp                    # Código principal da aplicação
├── pico_sdk_import.cmake       # Importação do Pico SDK
├── BH1750/                     # Biblioteca do sensor de luminosidade
│   └── src/
│       ├── BH1750.cpp
│       ├── BH1750.h
├── PortaSerial/                # Biblioteca de comunicação UART
│   └── src/
│       ├── PortaSerial.cpp
│       ├── PortaSerial.h
├── ServoMotor/                 # Biblioteca de controle do servo motor
│   └── src/
│       ├── ServoMotor.cpp
│       ├── ServoMotor.h
```

## Conexão com os periféricos

### UART (Comunicação Serial)
- **Controlador**: UART1
- **Taxa de transmissão**: 115200 bps
- **Pino TX**: GP8
- **Pino RX**: GP9
- **Finalidade**: Transmissão de dados de monitoração e logs do sistema

### I2C (Sensor de Luminosidade BH1750)
- **Interface**: i2c0
- **Pino SDA**: GP0
- **Pino SCL**: GP1
- **Endereço**: 0x23
- **Frequência**: 400 kHz
- **Finalidade**: Leitura da intensidade luminosa em lux

### PWM (Servo Motor)
- **Pino**: GP4
- **Frequência**: 50 Hz
- **Largura de pulso**: 1000-2000 µs
- **Faixa de movimento**: 0° - 180°
- **Finalidade**: Controle de posicionamento baseado na luminosidade

### Configurações do sistema

#### Parâmetros de operação
- **Intervalo de leitura**: 500 ms
- **Faixa de luminosidade de referência**: 0-600 lux
- **Mapeamento de ângulos**: Linear proporcional à intensidade luminosa
- **Modo de operação do sensor**: Contínuo de alta resolução (1 lux)

#### Requisitos de hardware
- Raspberry Pi Pico W (RP2040)
- Sensor BH1750 (luminosidade ambiente)
- Servo motor padrão (SG90 ou compatível)
- Fonte de alimentação externa para o servo (5V recomendado)
- Resistores pull-up para I2C (4.7kΩ recomendado)

#### Requisitos de software
- Pico SDK 2.2.0 ou superior
- CMake 3.13 ou superior
- Ninja build system
- Compilador ARM GCC

---

**Desenvolvido por: Georgines Bezerra Pereira © 2025**