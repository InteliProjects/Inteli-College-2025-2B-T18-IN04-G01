# Sistema de Acesso - Frontend Streamlit

Interface web administrativa para gerenciamento do sistema de controle de acesso físico.

## 📋 Índice

- [Visão Geral](#visão-geral)
- [Funcionalidades](#funcionalidades)
- [Pré-requisitos](#pré-requisitos)
- [Instalação](#instalação)
- [Configuração](#configuração)
- [Uso](#uso)
- [Estrutura do Projeto](#estrutura-do-projeto)
- [Troubleshooting](#troubleshooting)

## 🎯 Visão Geral

Este frontend é uma aplicação web desenvolvida em **Streamlit** que fornece uma interface administrativa completa para:

- Visualizar logs de acesso em tempo real
- Gerenciar usuários (adicionar/remover)
- Enviar comandos remotos aos dispositivos
- Monitorar status dos dispositivos
- Sincronizar dados com Supabase (opcional)

## ✨ Funcionalidades

### Dashboard

- ✅ **Logs em Tempo Real**: Visualização de eventos de acesso via MQTT
- ✅ **Status dos Dispositivos**: Monitoramento de heartbeat e conectividade
- ✅ **Filtros Avançados**: Por dispositivo, ação, usuário e período
- ✅ **Exportação**: Download de logs em CSV

### Gerenciamento de Usuários

- ✅ **Adicionar Usuários**: Via interface web com validação
- ✅ **Remover Usuários**: Remoção segura com confirmação
- ✅ **Edição**: Modificar dados de usuários existentes
- ✅ **Visualização**: Lista completa de usuários cadastrados

### Comandos Remotos

- ✅ **Abertura Remota**: Abrir portas remotamente com assinatura PQC
- ✅ **Comandos Administrativos**: Reset de banco, sincronização
- ✅ **Feedback Visual**: Status de envio e resposta dos comandos
- ✅ **Assinatura Digital**: Comandos assinados com Dilithium2

### Integração

- ✅ **MQTT**: Comunicação em tempo real com dispositivos
- ✅ **Supabase**: Armazenamento persistente de logs (opcional)
- ✅ **Criptografia PQC**: Geração e uso de chaves Dilithium

## 📦 Pré-requisitos

### Software

- **Python** 3.8 ou superior
- **pip** (gerenciador de pacotes Python)

### Contas e Serviços

- **Conta MQTT**: Broker MQTT público (HiveMQ) ou privado
- **Supabase** (opcional): Para armazenamento de logs em nuvem

## 🚀 Instalação

### 1. Navegar para o Diretório

```bash
cd src/sistema-de-acesso/frontend
```

### 2. Criar Ambiente Virtual (Recomendado)

```bash
# Windows
python -m venv venv
venv\Scripts\activate

# Linux/Mac
python3 -m venv venv
source venv/bin/activate
```

### 3. Instalar Dependências

```bash
pip install streamlit paho-mqtt supabase pandas pytz
```

**Ou instale via requirements.txt (se disponível):**

```bash
pip install -r requirements.txt
```

### 4. Gerar Chaves Criptográficas

Antes de usar o sistema, você precisa gerar o par de chaves Dilithium:

```bash
python keygen.py
```

Isso irá gerar:
- `dilithium_secret.key`: Chave secreta (mantenha segura!)
- `dilithium_public.c`: Chave pública em formato C (para o firmware)

**⚠️ Importante**: 
- Copie o conteúdo de `dilithium_public.c` para o firmware
- Mantenha `dilithium_secret.key` seguro e nunca o compartilhe

### 5. Verificar Arquivos Necessários

Certifique-se de que os seguintes arquivos estão presentes:

- ✅ `app.py` - Aplicação principal
- ✅ `keygen.py` - Gerador de chaves
- ✅ `dilithium.dll` - Biblioteca Dilithium (Windows) ou `.so` (Linux)
- ✅ `dilithium_secret.key` - Chave secreta (gerada)
- ✅ `logo.png` - Logo da aplicação (opcional)

## ⚙️ Configuração

### 1. Configuração Básica

As configurações principais estão no início de `app.py`:

```python
MQTT_BROKER = "broker.hivemq.com"
MQTT_PORT = 1883
KNOWN_DOORS = ["door_01", "door_02"]
```

### 2. Configuração do Supabase (Opcional)

Para usar Supabase, você precisa configurar as credenciais via Streamlit Secrets:

**Criar arquivo `.streamlit/secrets.toml`:**

```toml
[supabase]
url = "https://seu-projeto.supabase.co"
key = "sua-chave-api"
```

**Ou configurar via Streamlit Cloud:**
- Vá em Settings → Secrets
- Adicione as credenciais do Supabase

### 3. Configuração de Dispositivos

Edite a lista `KNOWN_DOORS` para incluir os IDs dos seus dispositivos:

```python
KNOWN_DOORS = ["door_01", "door_02", "door_03"]
```

## 🎮 Uso

### Iniciar a Aplicação

```bash
streamlit run app.py
```

A aplicação será aberta automaticamente no navegador em `http://localhost:8501`

### Interface Principal

#### 1. **Dashboard de Logs**

- Visualize logs em tempo real recebidos via MQTT
- Filtre por dispositivo, ação, usuário ou período
- Exporte logs para CSV

#### 2. **Gerenciamento de Usuários**

**Adicionar Usuário:**
1. Vá na seção "Gerenciar Usuários"
2. Preencha os campos:
   - Nome
   - UID RFID (em hexadecimal)
   - Senha fixa (opcional)
   - Secret TOTP (opcional, em hexadecimal)
   - Marque se é administrador
3. Selecione o dispositivo de destino
4. Clique em "Adicionar Usuário"

**Remover Usuário:**
1. Selecione o dispositivo
2. Selecione o usuário na lista
3. Clique em "Remover Usuário"
4. Confirme a ação

#### 3. **Comandos Remotos**

**Abrir Porta Remotamente:**
1. Vá na seção "Comandos Remotos"
2. Selecione o dispositivo de destino
3. Clique em "Abrir Porta"
4. Aguarde confirmação

**Outros Comandos:**
- **Reset DB**: Limpa o banco de dados do dispositivo
- **Ping**: Verifica conectividade

### Geração de Chaves

Para gerar um novo par de chaves:

```bash
python keygen.py
```

**Processo:**
1. Execute o script
2. Copie o conteúdo de `dilithium_public.c`
3. Cole no array `PQC_PUB_KEY` no firmware
4. Mantenha `dilithium_secret.key` seguro

## 📁 Estrutura do Projeto

```
frontend/
├── app.py                 # Aplicação principal Streamlit
├── keygen.py              # Gerador de chaves Dilithium
├── dilithium.dll          # Biblioteca Dilithium (Windows)
├── dilithium_public.c     # Chave pública (gerada)
├── dilithium_secret.key   # Chave secreta (gerada, NÃO commitar!)
├── logo.png               # Logo da aplicação
└── .streamlit/
    └── secrets.toml       # Configurações secretas (criar manualmente)
```

### Componentes Principais

#### 1. **Motor Criptográfico** (`DilithiumLib`)

- Carrega a biblioteca Dilithium via ctypes
- Gera assinaturas digitais para comandos
- Valida chaves e assinaturas

#### 2. **Estado e Dados**

- Cache de logs recebidos via MQTT
- Estado de heartbeat dos dispositivos
- Sessão do Streamlit para comandos

#### 3. **MQTT**

- Cliente MQTT para receber logs
- Subscrição aos tópicos dos dispositivos
- Publicação de comandos assinados

#### 4. **Interface Streamlit**

- Dashboard de logs
- Formulários de gerenciamento
- Visualização de status

## 🔐 Segurança

### Chaves Criptográficas

- ⚠️ **NUNCA** commite `dilithium_secret.key` no Git
- ⚠️ Mantenha a chave secreta em local seguro
- ⚠️ Use diferentes pares de chaves para cada ambiente (dev/prod)

### MQTT

- ⚠️ O broker público HiveMQ não é seguro para produção
- ⚠️ Use TLS/SSL em ambiente de produção
- ⚠️ Implemente autenticação MQTT

### Supabase

- ⚠️ Mantenha as credenciais do Supabase em secrets
- ⚠️ Use variáveis de ambiente ou Streamlit Secrets
- ⚠️ Não commite credenciais no código

## 🔍 Troubleshooting

### Problema: Streamlit não inicia

**Solução:**
- Verifique se todas as dependências estão instaladas
- Verifique a versão do Python (3.8+)
- Tente: `pip install --upgrade streamlit`

### Problema: MQTT não conecta

**Solução:**
- Verifique se o broker está acessível
- Verifique firewall/rede
- Teste: `ping broker.hivemq.com`

### Problema: Comandos não funcionam

**Solução:**
- Verifique se a chave pública está configurada no firmware
- Verifique se `dilithium_secret.key` existe
- Verifique logs no console do Streamlit

### Problema: Dilithium DLL não encontrada

**Solução:**
- Verifique se `dilithium.dll` está no diretório
- Para Linux, use `dilithium.so`
- Para Mac, use `dilithium.dylib`
- Recompile a biblioteca se necessário

### Problema: Supabase não conecta

**Solução:**
- Verifique se `.streamlit/secrets.toml` existe
- Verifique se as credenciais estão corretas
- Verifique conectividade com Supabase

### Problema: Usuários não aparecem

**Solução:**
- Verifique se o dispositivo está conectado ao MQTT
- Verifique se o heartbeat está sendo recebido
- Verifique logs no console

## 📝 Notas Importantes

### Performance

- A aplicação mantém até 500 logs em memória
- Logs antigos são automaticamente removidos
- Supabase sincroniza logs automaticamente

### Limitações

- Streamlit não suporta WebSockets nativamente (usa polling)
- MQTT pode ter latência dependendo do broker
- Número máximo de dispositivos limitado por memória

### Melhorias Futuras

- [ ] Autenticação de usuários no frontend
- [ ] Dashboard com gráficos e estatísticas
- [ ] Notificações em tempo real
- [ ] Suporte a múltiplos brokers MQTT
- [ ] Interface mobile responsiva

## 🚀 Deploy

### Streamlit Cloud

1. Faça push do código para GitHub
2. Acesse [Streamlit Cloud](https://streamlit.io/cloud)
3. Conecte seu repositório
4. Configure secrets via interface
5. Deploy automático!

### Servidor Próprio

```bash
# Instalar dependências
pip install -r requirements.txt

# Executar
streamlit run app.py --server.port 8501
```

## 📚 Referências

- [Streamlit Documentation](https://docs.streamlit.io/)
- [Paho MQTT Python](https://www.eclipse.org/paho/clients/python/)
- [Supabase Python Client](https://github.com/supabase/supabase-py)
- [Dilithium Specification](https://pq-crystals.org/dilithium/)

## 📄 Licença

Este projeto faz parte do TiConecta e está disponível para uso educacional e pessoal.

---

**Última atualização:** Dezembro 2024

