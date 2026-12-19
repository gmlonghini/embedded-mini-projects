# Milk-V Duo SHT30

Exemplo em C para o Milk-V Duo que lê temperatura e umidade do SHT30 via I²C
a cada 2 segundos e imprime os valores no terminal.

## Ligações

![Diagrama de conexões do Milk-V Duo com o módulo SHT30](docs/sht30-wiring.png)

O projeto usa o barramento `/dev/i2c-1`

| Milk-V Duo | SHT30 |
| --- | --- |
| GP10 / pino 14 (I2C1_SDA) |  D2 (SDA) |
| GP11 / pino 15 (I2C1_SCL) |  D1 (SCL) |
| 3.3 V / pino 36 | 3v3 |
| GND / pino 38 | G |

O código está configurado para o endereço `0x45`, isto é, ADDR do SHT30 em
nível alto. Para módulos com ADDR em nível baixo, troque
`SHT30_ADDRESS_1` por `SHT30_ADDRESS_0` em `main.c`.


Saída esperada:

```text
SHT30 initialized on /dev/i2c-1 at address 0x45
Temperature: 25.93 C | Humidity: 58.51 %
```
