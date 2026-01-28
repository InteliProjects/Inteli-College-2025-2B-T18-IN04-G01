Proposta de Solução Completa — Controle de Acesso e Segurança TicTrens

## Visão Geral do Projeto

O projeto TiConecta propõe um sistema integrado de controle de acesso e segurança para a infraestrutura ferroviária da TicTrens, utilizando tecnologias IoT para garantir a segurança operacional e prevenir riscos em diferentes áreas críticas.

### Tecnologias Base
- **"O que eu sei"**: PIN via teclado matricial (Keypad)
- **"O que eu sou"**: Biometria digital (sensor AS608)
- **"O que eu sou"**: Identificação por imagem (OV5640 CAM)
- **"O que eu tenho"**: Cartão RFID autorizado (RC522)
- **"O que eu tento"**: QR Code via aplicativo móvel
- **Hardware Central**: ESP32-WROOM-32U como controlador principal

---

## Áreas de acesso e monitoramento crítico

- **1.** Salas de comando (Houses): Acesso aos sistemas do trem
- **2.** Salas Técnicas: Acesso aos sistemas da estação
- **3.** Subestações elétricas: Acesso à rede de alta tensão que alimenta o trem
- **4.** Canteiro de obras: Identificação de posição dos colaboradores
- **5.** Invasão da via: Monitoramento perimetral da via férrea



## 1. Salas de comando (Houses)

### Função
Controle ON/OFF dos sistemas do trem e operações críticas da estação e do trem.

### Risco Identificado
Desligamento ou ligamento indevido dos sistemas ferroviários, podendo causar interrupções operacionais ou acidentes.

### Solução Proposta para Camada de Resistência

#### Autenticação Multifator (3 Camadas)
1. **"O que eu sei"**: PIN via teclado matricial 3x3
2. **"O que eu sou"**: Biometria digital (sensor AS608)
3. **"O que eu tenho"**: Cartão RFID autorizado (RC522)

#### Hardware de Resistência
- **Controlador**: ESP32-WROOM-32U
- **Módulo de Comunicação**: RS232 para integração com sistemas legados
- **Leitor Biométrico**: AS608 (com limitação para ambientes de obras)
- **RFID**: RC522 para cartões de acesso
- **Keypad**: Teclado matricial 3x3 para entrada de PIN

#### Lógica de Acesso
1. **Solicitação de entrada** → Checagem de permissão via servidor central
2. **Validação multifator** → Verificação sequencial das 3 camadas
3. **Logs criptografados** → Envio ao centro de controle (Brás/SP)
4. **Integração com API** → Travamento remoto de sistemas
5. **Backup offline** → Cache de permissões para falhas de rede

### Recomendação para Camada de Monitoramento (Extra)

#### Sistema de Auditoria
- **Logs criptografados**: Registro de todos os acessos e tentativas
- **Monitoramento em tempo real**: Dashboard centralizado
- **Alertas automáticos**: Notificações de tentativas não autorizadas
- **Rastreabilidade completa**: Quem, quando, onde e por quanto tempo

#### Hardware de Monitoramento
- **Câmera de Segurança**: OV5640 para registro visual
- **Sensores de Presença**: Detecção de movimento na sala
- **Sistema de Backup**: Armazenamento local de logs

### Solução Proposta para Camada de Resposta

#### Ações Automáticas
- **Bloqueio imediato**: Em caso de tentativas não autorizadas
- **Notificação central**: Alerta ao centro de controle (Brás/SP)
- **Travamento remoto**: Capacidade de bloquear sistemas via API
- **Isolamento de rede**: Desconexão automática em caso de comprometimento

#### Funcionalidades de Resposta
- Integração com API da central de controle para travamento remoto
- Sistema de backup offline com cache de permissões
- Logs auditáveis com criptografia para investigações

---

## 2. Salas Técnicas

### Função
Controle de catracas, roteadores, servidores locais e equipamentos de TI.

### Risco Identificado
Acesso não autorizado ao sistema da estação, podendo comprometer operações técnicas e de comunicação da estação.

### Solução Proposta para Camada de Resistência

#### Controle RFID + Aplicativo Móvel
- **Crachá RFID**: Identificação rápida do colaborador/técnico
- **Autorização sincronizada**: Validação conforme escala de serviço
- **Validação dupla**: RFID + confirmação via aplicativo móvel

#### Hardware de Resistência
- **Controlador**: ESP32-WROOM-32U
- **RFID**: RC522 para leitura de crachás
- **Relé**: Controle de travamento da porta
- **Módulo WiFi**: Comunicação com servidor central

#### Fluxo de Acesso
1. **Aproximação** → Leitura automática do crachá RFID
2. **Validação** → Verificação de autorização no sistema central
3. **Confirmação móvel** → Validação adicional via aplicativo
4. **Acesso** → Abertura da porta via relé
5. **Registro** → Log automático de entrada/saída

### Recomendação para Camada de Monitoramento (Extra)

#### Sistema de Auditoria
- **Relatório automático**: Registro de "quem acessou / quando / quanto tempo permaneceu"
- **Monitoramento de tempo**: Controle de permanência na sala
- **Registro de atividades**: Log de ações realizadas nos equipamentos
- **Dashboard em tempo real**: Visualização de acessos ativos

#### Hardware de Monitoramento
- **Câmera**: OV5640 para registro de imagem (integração futura)
- **Sensores de Presença**: Detecção de movimento na sala
- **Sistema de Backup**: Armazenamento local de logs

### Solução Proposta para Camada de Resposta

#### Ações Automáticas
- **Bloqueio de acesso**: Em caso de tentativas não autorizadas
- **Notificação imediata**: Alerta aos supervisores técnicos
- **Registro de incidentes**: Log detalhado para investigações

#### Funcionalidades de Resposta Recomendadas  (Extra)
- **Sistema de Auditoria**
- **Relatório automático**: Registro de "quem acessou / quando / quanto tempo permaneceu"
- **Monitoramento de tempo**: Controle de permanência na sala
- **Registro de atividades**: Log de ações realizadas nos equipamentos
- **Dashboard em tempo real**: Visualização de acessos ativos
- **Isolamento de rede**: Desconexão de equipamentos comprometidos
- **Monitoramento contínuo**: Controle de tempo de permanência
- **Alertas de segurança**: Notificações de acesso suspeito
- **Backup de dados**: Proteção de informações críticas

---

## 3. Subestações Elétricas

### Função
Locais de alta tensão e risco elétrico para manutenção e operação.

### Risco Identificado
Descarga elétrica e entrada indevida durante manutenção, representando risco de vida.

### Solução Proposta para Camada de Resistência

#### Autenticação Reforçada com Verificação de Segurança
- **Biometria + RFID**: Dupla validação obrigatória
- **Autorização remota**: Confirmação do centro de controle
- **Alertas automáticos**: Notificação em caso de tentativa de acesso com energia ativa

#### Hardware Específico
- **Controlador**: ESP32-WROOM-32U
- **Sensor de Tensão**: INA219 para monitoramento elétrico
- **Relé de Bloqueio**: Controle de energia local
- **Biometria**: AS608 para identificação
- **RFID**: RC522 para cartão de acesso

#### Protocolo de Segurança
1. **Solicitação de acesso** → Validação biométrica + RFID
2. **Autorização remota** → Confirmação do centro de controle
3. **Verificação de energia** → Sensor confirma circuito desenergizado
4. **Acesso liberado** → Abertura controlada da porta
5. **Registro auditável** → Logs conforme normas NR95

### Solução Proposta para Camada de Monitoramento

#### Sistema de Monitoramento Elétrico
- **Alertas de energia**: Notificação quando circuito está energizado 
- **Registro de acesso**: Logs detalhados conforme normas NR95
- **Dashboard de segurança**: Visualização de status elétrico

#### Hardware de Monitoramento
- **Câmeras de Segurança**: OV5640 para registro visual
- **Sensores de Presença**: Detecção de movimento
- **Sistema de Backup**: Armazenamento local de dados críticos

### Solução Proposta para Camada de Resposta

#### Ações Automáticas de Segurança
- **Alertas imediatos**: Notificação ao centro de controle

#### Funcionalidades de Monitoramento e Resposta Recomendadas  (Extra)
- **Verificação de energia**: Sensor de tensão para garantir circuito desenergizado
- **Bloqueio automático em caso de energia ativa**
- **Isolamento de energia**: Circuito de potência com chave seccionadora
- **Alertas imediatos ao centro de controle**
- **Registro completo para auditoria NR95**
- **Sistema de emergência**: Botão de parada de emergência
- **Evacuação automática**: Sistema de alerta sonoro e visual

---

## 4. Canteiro de Obras

### Função
Manutenção e construção ao longo da via férrea.

### Risco Identificado
Visualização detalhada do colaborador e do estado da sua autorização na via.

### Solução Proposta para Camada de Monitoramento

#### Sistema de Geolocalização
- **Rastreamento GPS**: Monitoramento de posição dos colaboradores
- **Mapa de calor**: Visualização de áreas de maior atividade
- **Alertas de proximidade**: Notificação quando próximo à via
- **Dashboard central**: Pontos verdes (autorizado) e vermelhos (acesso negado)

### Solução Proposta para Camada de Resposta

#### Ações Automáticas de Segurança
- **Notificação para o colaborador**: Em caso de colaborador fora da área autorizada
- **Notificação para o líder de equipe**: Em caso do colaborador permanecer fora da área autorizada

#### Recomendações Extras de Medidas de Resposta

- **Alertas de proximidade**: Notificação quando trens em funcionamento estão muito próximo da via em manutenção
- **Evacuação automática**: Sistema de alerta visual e sonoro para evacuação da área

---

## 5. Invasão da Via

### Função
Controle do perímetro e prevenção de invasões na via férrea.

### Risco Identificado
Atropelamentos, choque elétrico e sabotagem da infraestrutura.

### Solução Proposta para Camada de Resistência: Prioritário as áreas próximas as estações

#### Barreiras Físicas e Sensores (A depender da disponibilidade)
- **Cerca perimetral**: Barreira física com sensores integrados
- **Sistema de iluminação**: Luzes automáticas para dissuasão
- **Sinalização de alerta**: Avisos sonoros e visuais

#### Hardware de Resistência
- **Controlador**: ESP32-CAM para processamento de imagem
- **Sensores IR**: Detecção de movimento
- **Sensores Ultrassônicos**: Medição de distância
- **Sensores de Vibração**: Detecção de tentativas de invasão
- **Sistema de Iluminação**: LEDs automáticos
- **Alto-falantes**: Sistema de alerta sonoro

### Solução Proposta para Camada de Monitoramento

#### Sensorização Perimetral Inteligente
- **Sensores IR + Ultrassônicos**: Detecção de presença
- **Câmeras com IA**: OV5640 com processamento embarcado (ESP32-CAM)
- **Distinção inteligente**: Separação entre humano/animal/objeto
- **Sistema de redundância**: Backup local em caso de falha de rede

#### Hardware de Monitoramento
- **Câmera**: OV5640 para captura de imagem
- **IA Embarcada**: Processamento local de detecção
- **Sensores de Presença**: Múltiplos pontos de detecção
- **Sistema de movimento axial da Câmera**: Maior amplitude de visualização
- **Sistema de Backup**: Armazenamento local de dados
- **GPS**: Localização precisa dos eventos

#### Sistema de Detecção
1. **Detecção de presença** → Ativação dos sensores IR/ultrassônicos
2. **Análise de imagem** → IA distingue tipo de objeto detectado
3. **Validação cruzada** → Confirmação por múltiplos sensores
4. **Classificação de ameaça** → Determinação do nível de risco
5. **Registro de evidências** → Captura e armazenamento de dados
6. **Emissão de alerta** → Notifica a House mais próxima

### Solução Proposta para Camada de Resposta

#### Ações Automáticas de Segurança
- **Alerta ao centro** → Notificação imediata para operadores
- **Registro de vídeo** → Captura e armazenamento de evidências
- **Coordenadas GPS** → Localização precisa do evento
- **Ativação de alarmes** → Sistema sonoro e visual de alerta

#### Sistema de Redundância
- **Backup local**: Registro local em caso de falha de rede
- **Upload posterior**: Sincronização quando conexão for restabelecida
- **Múltiplos sensores**: Redundância para evitar falsos positivos
- **Sistema de emergência**: Comunicação direta com centro de controle

---

## Camadas Transversais de Segurança

| Camada | Descrição | Tecnologia |
|--------|-----------|------------|
| **1. Identificação** | RFID, Biometria, PIN | RC522, AS608, Keypad matricial |
| **2. Autorização** | Validação via servidor central ou cache local | ESP32 com firmware de controle |
| **3. Auditoria** | Log criptografado de todos acessos | Banco SQL ou CSV |
| **4. Comunicação Segura** | MQTT com TLS / HTTPS | Broker |
| **5. Interface Web** | Painel de controle e mapa de acessos | Flask + dashboard (Python/React/HTML5) |
| **6. Integração** | API REST entre sistemas TicTrens e módulos IoT | FastAPI / Node.js |

---

## Arquitetura Geral do Sistema

### Componentes Principais
- **ESP32-WROOM-32U**: Controlador central para todas as áreas
- **Sensores Biométricos**: AS608 para identificação única
- **RFID RC522**: Leitura de cartões de acesso
- **Câmeras OV5640/OV5670**: Captura de imagem e monitoramento
- **Módulos de Comunicação**: RS232, LoRa, WiFi, GPS
- **Sensores de Segurança**: IR, ultrassônicos, tensão elétrica

### Comunicação e Integração
- **MQTT Broker**: Comunicação segura entre dispositivos
- **API REST**: Integração com sistemas legados da TicTrens
- **Dashboard Web**: Interface de monitoramento centralizada
- **Backup Offline**: Cache local para operação sem conectividade

### Benefícios da Solução
- **Segurança Multifator**: Múltiplas camadas de autenticação
- **Escalabilidade**: Arquitetura modular para expansão
- **Conformidade**: Atendimento as normas NR12 e NR95
- **Monitoramento**: Visibilidade completa das operações
- **Redundância**: Sistemas de backup para alta disponibilidade

---

## Considerações Técnicas

### Limitações Identificadas
- **Biometria em obras**: Sensores podem ter dificuldade com digitais desgastadas
- **RFID e NR12**: Necessidade de adequação para ambientes industriais
- **Conectividade**: Soluções LoRa para áreas sem internet
- **Monitoramento ao longo de toda via férrea**: A falta de linha de baixa tensão ao longo da via férrea pode inviabilizar o seu monitoramento completo
- **Sistemas à bateria**: Na falta de alimentação contínua, um sistema à bateria causa necessidade de manutenção periódica e o carregamento por painés solares fica limitado as áreas abertas
- **Poder Computacional e análise de imagens**: A capacidade computacional para captação e armazenamento de imagens há de ser aferida para viabilizar o tradeoff custo x benefício das soluções com câmera e IA
- **Velocidade de transmissão de dados, rede e arquitetura**: A velocidade de transferência de informações é feature crucial para este projeto. No entanto, em caso de unificação das soluções ou utilização em larga escala pode haver lentidão, tanto por conta da rede quanto por conta da arquitetura

---

*Documento elaborado com base nas anotações da equipe em quadro branco e requisitos identificados durante o onboarding do módulo no dia 20/10/2025 no ateliê 4 do Inteli.*
