# Joystick com LED RGB — CH32V003

Projeto simples para demonstrar a leitura de um joystick analógico com o microcontrolador **CH32V003F4P6**.

O eixo horizontal do joystick seleciona a cor do LED RGB e o eixo vertical controla o brilho. As leituras também são exibidas pela porta serial.

## Hardware

- Kit de desenvolvimento CH32V003F4P6
- Módulo joystick analógico
- Módulo LED RGB de cátodo comum
- Fonte de 5 V
- Jumpers

### Ligações

| Módulo | Sinal | CH32V003 |
|---|---|---|
| Joystick | VCC | 5 V |
| Joystick | GND | GND |
| Joystick | VX | PC4 / A2 |
| Joystick | VY | PD2 / A3 |
| LED RGB | R | PD4 |
| LED RGB | G | PD3 |
| LED RGB | B | PC0 |
| LED RGB | Cátodo (-) | GND |

Todos os módulos e a fonte devem compartilhar o mesmo GND.

![Esquema de ligação do joystick e LED RGB](docs/wiring-diagram.png)

## Software

O projeto utiliza:

- [PlatformIO](https://platformio.org/)
- Framework Arduino
- Plataforma `ch32v`

O firmware lê os dois canais do joystick com o ADC de 10 bits:

- **VX (0–1023):** convertido em uma matiz de 0° a 359°;
- **VY (0–1023):** convertido em brilho de 0% a 100%;
- **LED RGB:** controlado por PWM de 8 bits a 5 kHz;
- **Serial:** mostra VX, VY, cor e brilho a 115200 baud.

## Compilar e gravar

Com o PlatformIO instalado, execute:

```bash
pio run
pio run --target upload
```

Para acompanhar as leituras pela serial:

```bash
pio device monitor
```

O monitor serial está configurado para **115200 baud**.
