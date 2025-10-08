#include <stdio.h>
#include "pico/stdlib.h"
#include "PortaSerial.h"
#include "BH1750.h"
#include "ServoMotor.h"

#define INTERFACE_UART uart1
#define TAXA_BPS_UART 115200u
#define PINO_UART_TX 8u
#define PINO_UART_RX 9u
#define INTERFACE_I2C_SENSOR i2c0
#define PINO_SENSOR_SDA 0u
#define PINO_SENSOR_SCL 1u
#define INTERVALO_LEITURA_MS 500
#define PINO_SERVO_PWM 4u
#define LUX_REFERENCIA_MIN 0.0f
#define LUX_REFERENCIA_MAX 600.0f

float limitarIntervalo(float valor, float minimo, float maximo)
{
    return (valor < minimo) ? minimo : (valor > maximo) ? maximo : valor;
}

float mapearIntervaloLinear(float valor_atual, float limite_inferior_origem, float limite_superior_origem,
                            float limite_inferior_destino, float limite_superior_destino)
{
    if (limite_superior_origem == limite_inferior_origem)
    {
        return limite_inferior_destino;
    }

    valor_atual = limitarIntervalo(valor_atual, limite_inferior_origem, limite_superior_origem);
    return limite_inferior_destino + ((valor_atual - limite_inferior_origem) / 
           (limite_superior_origem - limite_inferior_origem)) * 
           (limite_superior_destino - limite_inferior_destino);
}

int main()
{
    PortaSerial porta_serial(INTERFACE_UART, TAXA_BPS_UART, PINO_UART_TX, PINO_UART_RX);
    bool porta_serial_iniciada = porta_serial.iniciar();
    if (!porta_serial_iniciada)
        return -1;


    BH1750 sensor_bh1750(INTERFACE_I2C_SENSOR, PINO_SENSOR_SDA, PINO_SENSOR_SCL);
    bool sensor_inicializado = sensor_bh1750.inicializarSensor();

    if (!sensor_inicializado)
    {
        porta_serial.enviarTextoComNovaLinha("Falha ao inicializar o sensor BH1750.");
        return -1;
    }

    ServoMotor servo_motor(PINO_SERVO_PWM);
    bool servo_inicializado = servo_motor.inicializarServo();

    if (!servo_inicializado)
    {
        porta_serial.enviarTextoComNovaLinha("Falha ao inicializar o servo motor.");
        return -1;
    }

    porta_serial.enviarTextoComNovaLinha("Sistema iniciado. Monitoração de luminosidade em andamento.");

    while (true)
    {
        const float intensidade_lux = sensor_bh1750.lerIntensidadeLuminosaLux();

        const float lux_minimo = LUX_REFERENCIA_MIN;
        const float lux_maximo = LUX_REFERENCIA_MAX;
        const float angulo_minimo = static_cast<float>(ServoMotor::ANGULO_MINIMO_GRAUS);
        const float angulo_maximo = static_cast<float>(ServoMotor::ANGULO_MAXIMO_GRAUS);

        const float angulo_desejado = mapearIntervaloLinear(intensidade_lux, lux_minimo, lux_maximo, angulo_minimo, angulo_maximo);

        servo_motor.definirAngulo(angulo_desejado);

        char mensagem[110];
        snprintf(mensagem, sizeof(mensagem), "Intensidade luminosa: %.2f lux | Ângulo do servo: %.2f graus", intensidade_lux, angulo_desejado);
        porta_serial.enviarTextoComNovaLinha(mensagem);

        sleep_ms(INTERVALO_LEITURA_MS);
    }
}