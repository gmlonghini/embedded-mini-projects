# Demo LCD 16x2 I2C

[Português](#português) | [English](#english)

## Português

Demonstração de animações e caracteres personalizados em um LCD 16x2 I2C usando
o microcontrolador CH32V003F4P6.

### Hardware

- kit CH32V003F4P6-EVT-R0;
- LCD 16x2 com interface I2C (PCF8574, endereço `0x27`);
- programador WCH-Link para gravar a aplicação;
- fonte regulada de 5 V.

| LCD | CH32V003F4P6 |
| --- | ------------ |
| VCC | 5V           |
| GND | GND          |
| SDA | PC1          |
| SCL | PC2          |

![Diagrama de ligação](docs/wiring-diagram.png)

#### Gravação com WCH-Link

Para gravar a aplicação, é necessário conectar um WCH-Link à placa:

| WCH-Link | CH32V003F4P6-EVT-R0 |
| -------- | -------------------- |
| GND      | GND                  |
| SWDIO    | PD1                  |

### Software

Projeto PlatformIO com framework Arduino e biblioteca `LiquidCrystal_I2C`.
Com o WCH-Link conectado conforme indicado acima, compile e grave a aplicação:

```sh
pio run
pio run --target upload
```

## English

Demonstration of animations and custom characters on a 16x2 I2C LCD using the
CH32V003F4P6 microcontroller.

### Hardware

- CH32V003F4P6-EVT-R0 development kit;
- 16x2 LCD with an I2C interface (PCF8574, address `0x27`);
- WCH-Link programmer to flash the application;
- regulated 5 V power supply.

| LCD | CH32V003F4P6 |
| --- | ------------ |
| VCC | 5V           |
| GND | GND          |
| SDA | PC1          |
| SCL | PC2          |

![Wiring diagram](docs/wiring-diagram.png)

#### Flashing with WCH-Link

A WCH-Link must be connected to the board to flash the application:

| WCH-Link | CH32V003F4P6-EVT-R0 |
| -------- | -------------------- |
| GND      | GND                  |
| SWDIO    | PD1                  |

### Software

PlatformIO project using the Arduino framework and the `LiquidCrystal_I2C`
library. With the WCH-Link connected as shown above, build and flash the
application:

```sh
pio run
pio run --target upload
```
