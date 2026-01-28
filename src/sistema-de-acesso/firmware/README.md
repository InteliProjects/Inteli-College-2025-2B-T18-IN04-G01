# Sistema de Acesso - Firmware ESP32

Firmware embarcado para controle de acesso físico utilizando ESP32 com autenticação multi-fator e criptografia pós-quântica (PQC).

## 📋 Índice

- [Visão Geral](#visão-geral)
- [Funcionalidades](#funcionalidades)
- [Hardware Necessário](#hardware-necessário)
- [Pré-requisitos](#pré-requisitos)
- [Instalação](#instalação)
- [Configuração](#configuração)
- [Estrutura do Código](#estrutura-do-código)
- [Protocolo MQTT](#protocolo-mqtt)
- [Autenticação](#autenticação)
- [Troubleshooting](#troubleshooting)

## 🎯 Visão Geral

Este firmware implementa um sistema completo de controle de acesso físico com as seguintes características:

- **Autenticação Multi-Fator**: RFID, senha fixa e TOTP (Time-based One-Time Password)
- **Criptografia Pós-Quântica**: Utiliza Dilithium2 para assinatura digital de comandos remotos
- **Armazenamento Local**: Sistema de arquivos LittleFS para persistência de dados
- **Comunicação MQTT**: Integração com broker MQTT para logs e comandos remotos
- **Interface Visual**: Display LCD 16x2 e LEDs indicadores

## ✨ Funcionalidades

### Autenticação

- ✅ **RFID**: Leitura de tags RFID (MFRC522)
- ✅ **Senha Fixa**: Autenticação via teclado matricial
- ✅ **TOTP**: Códigos de acesso temporários (Google Authenticator, Authy, etc.)
- ✅ **Abertura Remota**: Comandos assinados via MQTT com criptografia PQC

### Controle de Acesso

- ✅ Gerenciamento de usuários (adicionar/remover)
- ✅ Níveis de acesso (usuário/admin)
- ✅ Logs de acesso em tempo real
- ✅ Sincronização offline/online
- ✅ Heartbeat para monitoramento

### Interface

- ✅ Display LCD 16x2 com feedback visual
- ✅ LEDs indicadores (verde/vermelho)
- ✅ Relé para controle de fechadura
- ✅ Mensagens de status no display

## 🔧 Hardware Necessário

### Componentes Principais

- **ESP32** (qualquer variante com Wi-Fi)
- **MFRC522** - Módulo leitor RFID
- **Display LCD 16x2 com I2C** (endereço 0x27)
- **Teclado Matricial 4x4**
- **Relé** (para controle de fechadura)
- **LEDs** (verde e vermelho)
- **Resistores** (conforme necessário)

### Pinagem

```cpp
// LEDs e Relé
#define LED_GREEN 27
#define LED_RED   26
#define RELAY_PIN 25

// RFID (MFRC522)
#define SS_PIN    21
#define RST_PIN   22

// Teclado Matricial 4x4
byte rowPins[ROWS] = {4, 5, 13, 14};
byte colPins[COLS] = {12, 15, 16, 17};
```

## 📦 Pré-requisitos

### Software

- **Arduino IDE** 1.8+ ou **PlatformIO**
- **Bibliotecas ESP32** instaladas
- **Biblioteca MQTT** (PubSubClient)
- **Biblioteca TOTP**

### Bibliotecas Necessárias

Instale via Library Manager do Arduino IDE:

```
- ESP32 Board Support (via Board Manager)
- MFRC522 by GithubCommunity
- LiquidCrystal_I2C by Frank de Brabander
- Keypad by Mark Stanley, Alexander Brevig
- TOTP by Luca Dentella
- ArduinoJson by Benoit Blanchon
- PubSubClient by Nick O'Leary
```

### Criptografia PQC

O firmware utiliza a implementação de referência do **Dilithium2** (PQCrystals). Os arquivos de criptografia estão incluídos no diretório:

- `api.h`, `sign.h`, `sign.c` - API de assinatura
- `fips202.c`, `fips202.h` - SHAKE/SHA-3
- `poly.c`, `poly.h` - Operações polinomiais
- Outros arquivos de suporte

## 🚀 Instalação

### 1. Clonar o Repositório

```bash
cd src/sistema-de-acesso/firmware
```

### 2. Configurar Arduino IDE

1. Abra o Arduino IDE
2. Vá em **File → Preferences**
3. Adicione a URL do Board Manager ESP32:
   ```
   https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
   ```
4. Vá em **Tools → Board → Boards Manager**
5. Instale "esp32" pelo Espressif Systems

### 3. Instalar Bibliotecas

No Arduino IDE, vá em **Sketch → Include Library → Manage Libraries** e instale:

- MFRC522
- LiquidCrystal_I2C
- Keypad
- TOTP
- ArduinoJson
- PubSubClient

### 4. Compilar e Fazer Upload

1. Selecione a placa: **ESP32 Dev Module** (ou similar)
2. Selecione a porta COM correta
3. Compile e faça upload do código

## ⚙️ Configuração

### 1. Configurar Wi-Fi

Edite as constantes no início do arquivo `firmware.ino`:

```cpp
const char* WIFI_SSID = "SeuWiFi";
const char* WIFI_PASS = "SuaSenha";
```

### 2. Configurar MQTT

```cpp
const char* MQTT_SERVER = "broker.hivemq.com";
const int   MQTT_PORT = 1883;
```

**⚠️ Nota de Segurança**: O broker público HiveMQ não é seguro para produção. Em ambiente real, use um broker com TLS/SSL.

### 3. Configurar Device ID

```cpp
const char* DEVICE_ID = "door_01";
```

Cada dispositivo deve ter um ID único (ex: `door_01`, `door_02`, etc.).

### 4. Configurar Chave Pública PQC

A chave pública Dilithium deve ser configurada no array `PQC_PUB_KEY`:

```cpp
const uint8_t PQC_PUB_KEY[1312] = { /* ... */ };
```

**Para gerar as chaves:**
1. Use o script `keygen.py` no diretório `frontend`
2. Execute: `python keygen.py`
3. Copie o conteúdo de `dilithium_public.c`
4. Cole no array `PQC_PUB_KEY` no firmware

## 📁 Estrutura do Código

```
firmware/
├── firmware.ino          # Arquivo principal
├── config.h              # Configurações do Dilithium
├── api.h                 # API de criptografia
├── sign.h, sign.c        # Funções de assinatura
├── fips202.c, fips202.h  # SHAKE/SHA-3
├── poly.c, poly.h        # Operações polinomiais
├── polyvec.c, polyvec.h  # Vetores polinomiais
├── ntt.c, ntt.h          # Transformada NTT
├── packing.c, packing.h  # Empacotamento
├── reduce.c, reduce.h    # Redução modular
├── rounding.c, rounding.h # Arredondamento
├── symmetric-shake.c     # SHAKE simétrico
├── symmetric.h           # Funções simétricas
├── params.h              # Parâmetros do algoritmo
└── randombytes.cpp       # Geração de números aleatórios
```

### Seções Principais do Código

1. **Configurações**: Wi-Fi, MQTT, pinagem
2. **Hardware**: Inicialização de sensores e atuadores
3. **Criptografia & Time**: Funções PQC e sincronização de tempo
4. **Logs & Sync & Heartbeat**: Sistema de logging e sincronização
5. **Armazenamento**: Gerenciamento de usuários em LittleFS
6. **Controle de Acesso**: Lógica de autenticação e autorização
7. **Comandos & Tasks**: Processamento de comandos MQTT
8. **Setup & Loop**: Inicialização e loop principal

## 📡 Protocolo MQTT

### Tópicos

O firmware utiliza os seguintes tópicos MQTT:

- **Comandos**: `sistema/{DEVICE_ID}/cmd`
- **Logs**: `sistema/{DEVICE_ID}/log`

### Formato de Mensagens

#### Logs (Publicação)

```json
{
  "dev": "door_01",
  "ts": 1234567890,
  "m": "RFID_PASS",
  "u": "USER_UID",
  "s": "OK",
  "r": "Detalhes adicionais"
}
```

**Campos:**
- `dev`: ID do dispositivo
- `ts`: Timestamp Unix
- `m`: Método de autenticação (`RFID_PASS`, `TOTP`, `MQTT_PQC`, `ERR`)
- `u`: UID do usuário
- `s`: Status (`OK`, `DENIED`, `INFO`)
- `r`: Detalhes adicionais (opcional)

#### Comandos (Subscrição)

```json
{
  "cmd": "OPEN_REMOTE",
  "ts": 1234567890,
  "sig": "base64_signature"
}
```

**Comandos disponíveis:**
- `OPEN_REMOTE`: Abrir porta remotamente (requer assinatura PQC)
- `ADD`: Adicionar usuário (requer assinatura PQC)
- `DEL`: Remover usuário (requer assinatura PQC)
- `DB_RESET`: Resetar banco de dados (requer assinatura PQC)
- `PING`: Verificar conectividade

### Assinatura Digital PQC

Comandos remotos devem ser assinados com a chave secreta Dilithium correspondente à chave pública configurada no firmware.

## 🔐 Autenticação

### Métodos de Autenticação

1. **RFID**: Aproxime a tag RFID do leitor
2. **Senha Fixa**: Digite a senha no teclado matricial após aproximar a tag
3. **TOTP**: Digite o código TOTP atual no teclado (sem necessidade de tag)
4. **Remoto**: Comando assinado via MQTT com criptografia PQC

### Fluxo de Autenticação

```
1. Usuário aproxima tag RFID
   ↓
2. Sistema verifica se a tag está cadastrada
   ↓
3. Se encontrada:
   - Solicita senha fixa (se configurada)
   - OU permite acesso direto
   ↓
4. Se autenticado:
   - Ativa relé (abre porta)
   - Acende LED verde
   - Registra log
   ↓
5. Retorna ao estado IDLE após timeout
```

### Adicionar Usuário

**Via MQTT (Recomendado):**
```json
{
  "cmd": "ADD",
  "ts": 1234567890,
  "data": {
    "n": "Nome do Usuário",
    "u": "UID_RFID",
    "p": "senha123",
    "t": "TOTP_SECRET_HEX",
    "a": false
  },
  "sig": "base64_signature"
}
```

**Via Interface Web:**
Use o frontend Streamlit para gerenciar usuários de forma visual.

## 🗄️ Armazenamento

### Sistema de Arquivos

O firmware utiliza **LittleFS** para armazenamento persistente:

- `/users.json`: Banco de dados de usuários
- `/offline_log.txt`: Logs offline (quando MQTT desconectado)

### Estrutura do Banco de Dados

```json
[
  {
    "n": "Nome",
    "u": "UID_RFID",
    "p": "senha",
    "t": "TOTP_SECRET_HEX",
    "a": false
  }
]
```

**Campos:**
- `n`: Nome do usuário
- `u`: UID da tag RFID
- `p`: Senha fixa (opcional)
- `t`: Secret TOTP em hexadecimal (opcional)
- `a`: É administrador? (true/false)

## 🔍 Troubleshooting

### Problema: Wi-Fi não conecta

**Solução:**
- Verifique SSID e senha
- Verifique se o Wi-Fi está no modo 2.4GHz (ESP32 não suporta 5GHz)
- Verifique a distância do roteador

### Problema: MQTT não conecta

**Solução:**
- Verifique se o broker MQTT está acessível
- Verifique firewall/rede
- Teste conectividade: `ping broker.hivemq.com`

### Problema: RFID não lê tags

**Solução:**
- Verifique conexões (SS_PIN, RST_PIN)
- Verifique alimentação do MFRC522
- Teste com tags conhecidas

### Problema: Display LCD não funciona

**Solução:**
- Verifique conexões I2C (SDA, SCL)
- Verifique endereço I2C (padrão: 0x27)
- Use scanner I2C para detectar endereço

### Problema: Comandos remotos não funcionam

**Solução:**
- Verifique se a chave pública está correta
- Verifique se a assinatura está sendo gerada corretamente
- Verifique logs no Serial Monitor (115200 baud)

### Problema: TOTP não funciona

**Solução:**
- Verifique se o secret TOTP está em hexadecimal
- Verifique sincronização de tempo (NTP)
- Verifique se o código está sendo digitado corretamente

## 📝 Notas Importantes

### Segurança

- ⚠️ **Broker MQTT Público**: O HiveMQ público não é seguro. Use TLS/SSL em produção.
- ⚠️ **Chaves**: Mantenha a chave secreta Dilithium segura. Nunca a compartilhe.
- ⚠️ **Senhas**: Implemente políticas de senha forte em produção.

### Performance

- A verificação PQC leva aproximadamente 15-30ms
- O sistema suporta até ~50 usuários (limitado por memória)
- Logs offline são sincronizados quando MQTT reconecta

### Limitações

- LittleFS tem limite de espaço (~1.5MB em ESP32)
- Número máximo de usuários limitado por memória RAM
- TOTP requer sincronização de tempo precisa (NTP)

## 📚 Referências

- [Documentação ESP32](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/)
- [Dilithium Specification](https://pq-crystals.org/dilithium/)
- [MQTT Protocol](https://mqtt.org/)
- [TOTP RFC 6238](https://tools.ietf.org/html/rfc6238)

## 📄 Licença

Este projeto faz parte do TiConecta e está disponível para uso educacional e pessoal.

---

**Última atualização:** Dezembro 2024

