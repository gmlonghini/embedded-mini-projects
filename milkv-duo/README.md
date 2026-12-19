# Compilar e enviar para a placa

### 1. Configurar o ambiente de desenvolvimento

Com o ambiente de desenvolvimento disponível, carregue o script:

```bash
source envsetup.sh
```

Obtido via duo examples em: [duo examples](https://github.com/milkv-duo/duo-examples/tree/main)


Na pasta deste projeto, compile o programa:

```bash
make
```

### 2. Enviar o executável para o Milk-V Duo

Copie o executável `my_program` para a placa:

```bash
scp -O my_program root@192.168.42.1:/root/
```

### 3. Conectar via SSH

```bash
ssh root@192.168.42.1
```

Senha: `milkv`

Depois de conectar, execute o programa:

```bash
/root/my_program
```