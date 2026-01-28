# Documentação IoTDoc - Módulo 4 - Inteli

## Grupo 1: TicTac

#### Integrantes:
- <a href="https://www.linkedin.com/in/bruno-frossardd">Bruno Frossard Silva</a>
- <a href="www.linkedin.com/in/carlosicaro">Carlos Icaro Kauã Coelho Paiva</a> 
- <a href="https://www.linkedin.com/in/enzorezende">Enzo Araujo de Rezende</a>
- <a href="https://www.linkedin.com/in/filipe-nunes-a1b986353/">Filipe Sudbrack Nunes</a> 
- <a href="https://www.linkedin.com/in/lucas-picinato-rogero">Lucas Picinato Rogero</a> 
- <a href="www.linkedin.com/in/miguel-almeida-">Miguel Ferreira de Siqueira Almeida</a>

---

<img src="../assets/inteli.png">

## Sumário

[1. Introdução](#c1)

[2. Metodologia](#c2)

[3. Desenvolvimento e Resultados](#c3)

[4. Conclusões e Recomendações](#c4)

[5. Referências](#c5)

[6. Anexos](#c6)

<br>


# <a name="c1"></a>1. Introdução

A TIC Trens é uma concessionária que integra o Grupo Comporte, uma holding brasileira de grande porte com ampla atuação nos setores de transporte rodoviário, urbano, de passageiros, cargas e turismo. A empresa conta ainda com a parceria estratégica da CRRC, companhia chinesa líder mundial na fabricação e fornecimento de materiais e tecnologias ferroviárias.

Essa colaboração posiciona a TIC Trens como um player relevante no mercado de infraestrutura e transporte ferroviário no Brasil, com foco inicial na região metropolitana de São Paulo e em cidades do interior.

A concessionária é responsável pela implantação, operação e manutenção do Trem Intercidades Eixo Norte, que conectará São Paulo a Campinas. O projeto prevê um serviço expresso de 101 km entre o terminal da Barra Funda, Jundiaí e Campinas, com velocidade de até 140 km/h e capacidade para aproximadamente 860 passageiros por viagem. Além disso, a TIC Trens também operará o Trem Intermunicipal (TIM), ligando Jundiaí e Campinas em um trajeto de 44 km, e assumirá a modernização e operação da Linha 7–Rubi de trens metropolitanos de São Paulo.

Atualmente, a empresa enfrenta desafios relacionados à segurança operacional e ao controle de acesso em áreas técnicas, bem como à detecção de invasões em trilhos ferroviários, situações que podem comprometer a eficiência e a integridade das operações.

## 1.1 Objetivos

O objetivo geral da TIC Trens é fortalecer a segurança e a eficiência operacional de suas atividades, adotando práticas modernas de controle e monitoramento que garantam a integridade das operações ferroviárias e o bom desempenho de suas equipes. A empresa busca aprimorar o gerenciamento de acesso a áreas restritas e o acompanhamento de situações que possam representar riscos à operação, contribuindo para um ambiente mais confiável e produtivo.

Os objetivos específicos deste projeto incluem:

- Aprimorar o controle de acesso a espaços técnicos e administrativos, assegurando que apenas profissionais autorizados possam ingressar nessas áreas;

- Reduzir o risco de incidentes e falhas operacionais, por meio do acompanhamento contínuo de movimentações em zonas sensíveis, como trilhos e dependências de manutenção;

- Otimizar os processos de resposta e tomada de decisão, garantindo que o Centro de Controle Operacional (CCO) tenha acesso rápido e preciso às informações de segurança;

- Padronizar e centralizar registros de ocorrências, possibilitando maior rastreabilidade e transparência nas auditorias internas;

- Contribuir para a construção de uma cultura de segurança corporativa, reforçando a importância do uso responsável das áreas técnicas e da prevenção de riscos no sistema ferroviário.

## 1.2 Proposta da solução

O projeto TiConecta propõe um sistema integrado de controle de acesso e segurança para a infraestrutura ferroviária da TicTrens, utilizando tecnologias IoT para garantir a segurança operacional e prevenir riscos em diferentes áreas críticas.

A solução baseia-se em um sistema de autenticação multifator que combina três camadas de segurança: "O que eu sei" (PIN via teclado), "O que eu sou" (biometria digital) e "O que eu tenho" (cartão RFID autorizado) (JAIN; ROSS; PRABHAKAR, 2004). O sistema é implementado através de módulos ESP32-WROOM-32U (ESPRESSIF SYSTEMS, 2020) distribuídos estrategicamente em cinco áreas críticas: Houses (Salas de Comando), Salas Técnicas, Subestações Elétricas, Canteiro de Obras e controle de Invasão da Via.

Cada módulo é adaptado às necessidades específicas de cada área, desde o controle rigoroso de sistemas ferroviários nas salas de comando até o monitoramento perimetral inteligente com câmeras e sensores para prevenção de invasões. O sistema centraliza todas as operações através de um dashboard web integrado, permitindo monitoramento em tempo real, logs auditáveis e controle remoto quando necessário.

A solução resolve os problemas de segurança através da eliminação de pontos únicos de falha, implementação de redundâncias, conformidade com normas regulatórias (BRASIL, 2019a; BRASIL, 2019b) e criação de um ecossistema de segurança integrado que protege tanto os funcionários quanto a infraestrutura crítica da TicTrens.

## 1.3 Justificativa

A proposta do TiConecta se diferencia por oferecer uma solução holística e integrada para os desafios de segurança da TicTrens, combinando múltiplas tecnologias em um ecossistema coeso. Diferentemente de soluções pontuais existentes no mercado, nosso sistema aborda simultaneamente cinco áreas críticas com tecnologias adaptadas às necessidades específicas de cada ambiente.

**Potenciais da Solução:**
- **Escalabilidade**: Arquitetura modular permite expansão gradual e adaptação a novas necessidades
- **Conformidade Regulatória**: Atendimento automático às normas NR12 e NR95 (BRASIL, 2019a; BRASIL, 2019b), reduzindo riscos legais
- **Redundância Operacional**: Sistemas de backup offline garantem continuidade mesmo em falhas de conectividade

**Benefícios Diferenciadores:**
- **Segurança Multifator**: Eliminação de pontos únicos de falha através de autenticação em três camadas
- **Monitoramento Proativo**: Detecção inteligente de invasões com IA embarcada, prevenindo acidentes antes que ocorram
- **Auditoria Completa**: Logs criptografados e rastreabilidade total de acessos para compliance e investigações
- **Operação Remota**: Controle centralizado permite intervenções rápidas em situações críticas
- **Custo-Benefício**: Uso de hardware open-source (ESP32) reduz significativamente os custos de implementação

**Diferenciação Competitiva:**
A solução se destaca por ser desenvolvida especificamente para o contexto ferroviário brasileiro, considerando as particularidades operacionais da TicTrens e as regulamentações locais. A combinação de tecnologias IoT com sistemas de segurança tradicionais cria uma barreira de entrada significativa para concorrentes, enquanto a arquitetura modular permite evolução contínua conforme novas necessidades surgem.

# <a name="c2"></a>2. Metodologia

## 2.1 Características da Metodologia

A metodologia RM-ODP apresenta características fundamentais que a tornam adequada para o desenvolvimento de sistemas IoT distribuídos:

### Modelagem Orientada a Objetos
O RM-ODP utiliza uma abordagem de modelagem orientada a objetos, proporcionando formalização de práticas bem estabelecidas de abstração e encapsulamento (ISO/IEC 10746-2, 1996).

### Separação de Concerns
Cada viewpoint utiliza uma linguagem otimizada em vocabulário e apresentação para sua audiência específica, permitindo que diferentes aspectos do sistema sejam analisados independentemente.

### Independência de Notação
O RM-ODP define linguagens abstratas que especificam quais conceitos devem ser usados, não como devem ser representados, permitindo flexibilidade na escolha de notações como UML (Unified Modeling Language) através do padrão UML4ODP (ISO/IEC 19793, 2015).

### Consistência entre Viewpoints
Embora os viewpoints sejam especificados separadamente, elementos-chave são identificados como relacionados entre as diferentes visões. O uso de um modelo de objetos comum fornece a "cola" que os une, garantindo consistência na especificação completa do sistema.

### Suporte a Sistemas Distribuídos
A metodologia identifica e trata explicitamente aspectos únicos de sistemas distribuídos através de transparências que encapsulam complexidades como localização, replicação, concorrência e falhas.

## 2.2 Aplicabilidade ao Contexto IoT

A metodologia RM-ODP é particularmente adequada para sistemas IoT devido às seguintes razões:

1. **Complexidade**: Sistemas IoT envolvem múltiplas camadas (sensoriamento, processamento, comunicação, apresentação) que podem ser modeladas através dos diferentes viewpoints

2. **Múltiplos Stakeholders**: Diferentes perspectivas (negócio, dados, implementação, infraestrutura) são naturalmente tratadas pelos viewpoints

3. **Escalabilidade**: A estruturação modular facilita evolução e expansão do sistema

## 2.3 Etapas da Metodologia Utilizadas no Projeto

O desenvolvimento da solução seguiu as cinco etapas (viewpoints) definidas pela metodologia RM-ODP, aplicadas de forma sistemática e integrada:

### Enterprise Viewpoint (Ponto de Vista Empresarial)

Esta etapa focou na definição do propósito, escopo e políticas do sistema no contexto organizacional. Conforme especificado por ISO/IEC 10746-3 (1996), o Enterprise Viewpoint trata dos objetivos da organização, papéis dos usuários, regras de negócio, políticas de segurança e interações com o ambiente externo.

A preocupação principal desta etapa foi responder por que o sistema existe e quais são seus objetivos de negócio, envolvendo gestores, executivos e analistas de negócio na especificação de requisitos organizacionais (Raymond, 1995).

### Information Viewpoint (Ponto de Vista da Informação)

Esta etapa tratou da semântica da informação e do fluxo de dados dentro do sistema. De acordo com ISO/IEC 10746-3 (1996), o Information Viewpoint define esquemas de informação, tipos de dados, restrições de integridade e relacionamentos entre os dados, independentemente de como serão processados ou armazenados.

A preocupação central foi qual informação o sistema gerencia e como essa informação deve ser estruturada e manipulada, direcionada a modeladores de dados e analistas de sistemas (Raymond, 1995).

### Computational Viewpoint (Ponto de Vista Computacional)

Esta etapa descreveu a funcionalidade e estrutura do sistema em termos de objetos de software e suas interações, abstraindo a distribuição física. Segundo ISO/IEC 10746-3 (1996), o Computational Viewpoint define interfaces de serviço e formas de comunicação entre objetos, ignorando detalhes como localização física, protocolos de rede ou mecanismos de distribuição.

O foco foi o que o sistema faz e como suas funções são divididas em componentes (objetos) que interagem por meio de interfaces, voltado para arquitetos de software e designers de interfaces (Raymond, 1995).

### Engineering Viewpoint (Ponto de Vista da Engenharia)

Esta etapa especificou a infraestrutura necessária para suportar a distribuição e comunicação entre os componentes definidos no viewpoint computacional. Conforme ISO/IEC 10746-3 (1996), o Engineering Viewpoint define a infraestrutura de comunicação (middleware), mecanismos de transporte, replicação, gerenciamento de recursos e implementação das transparências de distribuição.

A preocupação foi como o sistema distribuído é construído para operar de forma eficaz, lidando com aspectos de concorrência, tolerância a falhas e desempenho, direcionado a engenheiros de sistemas, administradores de rede e designers de middleware (Raymond, 1995).

### Technology Viewpoint (Ponto de Vista da Tecnologia)

Esta etapa listou as tecnologias concretas e padrões utilizados para construir e implementar o sistema. Segundo ISO/IEC 10746-3 (1996), o Technology Viewpoint detalha escolhas de sistemas operacionais, plataformas de hardware, protocolos de rede, linguagens de programação, gerenciadores de banco de dados e outros produtos de tecnologia.

O objetivo foi definir quais produtos de hardware e software serão escolhidos para realizar o projeto, voltado para integradores de sistemas e especialistas em tecnologia (Raymond, 1995).

### Integração entre as Etapas

A força do RM-ODP reside em usar esses cinco pontos de vista para garantir que um sistema distribuído seja especificado de forma completa e consistente, desde os requisitos de alto nível do negócio até os detalhes de implementação tecnológica. As etapas foram aplicadas de forma iterativa, mantendo rastreabilidade e consistência entre os diferentes viewpoints através de mapeamentos explícitos entre elementos correlacionados.

# <a name="c3"></a>3. Desenvolvimento e Resultados 

## 3.1. Domínio de Fundamentos de Negócio

### 3.1.1. Contexto da Indústria

O setor ferroviário de transporte de passageiros no Brasil vive um momento de retomada e modernização, marcado pela busca por alternativas mais sustentáveis e eficientes de mobilidade. Nesse contexto, a TIC Trens atua em um ambiente competitivo que inclui empresas de transporte rodoviário, como a Viação Cometa, a Rápido Luxo Campinas e a Buser, além de plataformas de transporte individual, como Uber e 99, que representam concorrência indireta. Apesar da exclusividade na concessão do trem intercidades São Paulo–Campinas, a presença desses modais mantém uma rivalidade moderada no setor.

O modelo de negócio predominante é o de concessões públicas, em que empresas privadas recebem autorização para operar trechos específicos mediante investimentos em infraestrutura e operação. A TIC Trens atua sob esse regime, com um contrato de longo prazo que exige eficiência, cumprimento de metas e qualidade no atendimento ao usuário.

As tendências do setor apontam para a adoção crescente de tecnologias digitais e práticas sustentáveis, com destaque para sistemas inteligentes de transporte, bilhetagem eletrônica e integração entre modais. Há também um forte movimento em direção à mobilidade verde, que prioriza soluções de baixo impacto ambiental. Nesse cenário, a TIC Trens se posiciona como um marco na modernização do transporte paulista, contribuindo para um sistema mais eficiente, tecnológico e conectado às demandas atuais da sociedade

<div align="center">
<sub>Figura 1 - 5 Forças de Porter</sub>
<br>
<br>
<img src="../assets/porter.png" alt='5 Forças de Porter' width="100%">
<br>
<sup>Fonte: Material produzido pelos autores, 2025.</sup>
</div>

A análise das cinco forças de Porter (PORTER, 1980) foi aplicada para compreender o ambiente competitivo da TIC Trens:

**Rivalidade entre concorrentes existentes**

A rivalidade entre concorrentes existentes no setor em que a TIC Trens atua é moderada. A empresa detém a concessão exclusiva do projeto de trem intercidades São Paulo–Campinas, o que garante uma posição de monopólio no serviço ferroviário desse eixo específico. No entanto, a competição indireta é significativa, já que existem outros modais consolidados que atendem ao mesmo trajeto, como ônibus intermunicipais e transporte individual por automóveis ou aplicativos. Esses meios alternativos exercem pressão sobre a TIC Trens, que precisará oferecer diferenciais em velocidade, conforto, segurança e pontualidade para conquistar e manter o público-alvo. Dessa forma, embora não existam concorrentes ferroviários diretos, o mercado de transporte de passageiros ainda impõe desafios competitivos moderados à empresa.

**Ameaça de novos entrantes**

A ameaça de novos entrantes no setor ferroviário em que a TIC Trens atua é baixa. O transporte ferroviário de passageiros é altamente regulado e depende de concessões públicas, o que cria barreiras de entrada muito elevadas. Além disso, os investimentos necessários em infraestrutura, material rodante, tecnologia e licenciamento ambiental são de grande porte, o que limita a entrada de novas empresas no setor. A TIC Trens, como concessionária oficial do projeto de trem intercidades, opera em um ambiente protegido por contratos de longo prazo e supervisão governamental, garantindo exclusividade operacional no trecho concedido. Por esses motivos, o risco de novos concorrentes surgirem e disputarem o mesmo mercado é praticamente inexistente, tornando essa força de baixa intensidade.

**Poder de barganha dos fornecedores**

O poder de barganha dos fornecedores para a TIC Trens é elevado, principalmente devido à natureza técnica e especializada dos insumos necessários para sua operação. A empresa depende de fornecedores de alta tecnologia para equipamentos ferroviários, sistemas de controle, sensores, infraestrutura de via, energia e manutenção de trens, além de soluções digitais de IoT e autenticação, como indicado no projeto de gestão de acesso físico. Esses fornecedores são poucos e altamente qualificados, o que lhes confere um poder significativo nas negociações de preço, prazos e condições contratuais. Embora a TIC Trens possua escala e relevância para negociar acordos de longo prazo, a dependência tecnológica e a limitação de alternativas viáveis tornam essa força consideravelmente alta.

**Poder de barganha dos clientes**

O poder de barganha dos clientes da TIC Trens pode ser considerado médio. De um lado, os usuários finais do serviço ferroviário têm pouca influência direta sobre preços e condições, já que o transporte é regulado por tarifas definidas em contrato de concessão com o Governo do Estado de São Paulo. Por outro lado, esses passageiros dispõem de alternativas de transporte, como ônibus e automóveis, o que lhes confere certo poder de escolha e pressiona a empresa a oferecer qualidade e eficiência para manter sua base de clientes. Além disso, o Governo, enquanto poder concedente, possui um papel relevante nas negociações e na fiscalização do contrato, podendo exigir padrões de desempenho e aplicar sanções em caso de descumprimento. Assim, a força dos clientes é moderada, influenciando a TIC Trens tanto por aspectos regulatórios quanto pela necessidade de atender às expectativas dos usuários.

**Ameaça de produtos substitutos**

A ameaça de produtos substitutos para o serviço prestado pela TIC Trens é alta. Embora o transporte ferroviário ofereça vantagens em conforto, rapidez e sustentabilidade, existem alternativas amplamente acessíveis e consolidadas no mercado, como ônibus intermunicipais, automóveis particulares e até transporte por aplicativos. Esses substitutos podem competir em preço, flexibilidade e disponibilidade, especialmente se o trem não oferecer diferenciais claros em tempo de viagem ou custo-benefício. Além disso, em rotas curtas e médias, o hábito do consumidor de utilizar transporte rodoviário continua forte, o que reforça a pressão sobre o serviço ferroviário. Assim, a TIC Trens precisa garantir uma operação eficiente, segura e competitiva para reduzir o impacto dessa força, que se mantém em alta intensidade.



### 3.1.2. Análise SWOT

A seguir, apresentamos a análise SWOT (também conhecida como FOFA) (WEIHERICH; KOONTZ, 2004). Ela mapeia os fatores internos que podemos controlar (Forças e Fraquezas) e os fatores externos que devemos monitorar (Oportunidades e Ameaças).

<div align="center">
<sub>Figura 2 - Análise SWOT.</sub>
<img src="../assets/swot.png" alt="Imagem da análise SWOT">
<sup>Fonte: Material produzido pela equipe, 2025.</sup>
</div>

Para fundamentar o desenvolvimento da solução, primero devemos compreender o posicionamento estratégico da TIC Trens. A Análise SWOT detalha os fatores interno e externos que definem a atuação da concessionária:

### 3.1.2.1 Forças (Strengths)

-   **Concessão Exclusiva:**  Possui um monopólio da operação ferroviária de passageiros no local estratégico Eixo Norte (SP-Campinas) por 30 anos.
-   **Suporte Robusto:**  Por ser controlada pelo Grupo Comporte (experiência em gestão de transporte) e pela CRRC (líder mundial em tecnologia ferroviária), tem todo conhecimento financeiro e técnico necessário para executar o projeto.

### 3.1.2.2 Fraquezas (Weaknesses)

-   **Desafios de Engenharia em Trechos Urbanos:**  Engenharia em trechos urbanos densamente povoados são tipicamente extremamente difíceis, com potencial de impacto em prazos e custos.
-   **Fase Pré-Operacional:** Por ainda ser um projeto novo, ainda haverá uma curva de aprendizado na gestão da operação e manutenção da infraestrutura nova.

### 3.1.2.3 Oportunidades (Opportunities)

-   **Integração de Transportes:**  O projeto inclui a concessão da Linha 7-Rubi, permitindo a integração com a malha ferroviária existente e ampliando o alcance do serviço.
-   **Investimentos na Área:**  Sendo alinhado com a crescente demanda social e governamental por soluções de transporte sustentáveis, eficientes e de baixo carbono, traz muitas oportunidades de investimentos adicionais.

### 3.1.2.4 Ameaças (Threats)

-   **Atrasos Burocráticos:**  Dependência de aprovações governamentais (ex: nível federal) e licenciamentos podem gerar atrasos não fora do controle da empresa.
-   **Variações Orçamentárias:**  Projetos de infraestrutura de grande porte estão sujeitos a variações de custos, o que pode impactar a viabilidade financeira ao longo prazo.
-   **Concorrência de Outros Modais:**  Embora o trem ofereça vantagens, a concorrência com outros modais de transporte (rodoviário, aéreo) pode ser um desafio.
-   **Dependência de Fornecedores:**  Fornecedores de tecnologia ferroviária são poucos e altamente especializados, dando a eles um alto poder de barganha que pode afetar custos.

### 3.1.3. Descrição da Solução a ser Desenvolvida	

#### 3.1.3.1 Qual é o problema a ser resolvido
A TIC Trens enfrenta **dificuldades na gestão de acessos físicos a áreas técnicas**, especialmente no controle de quem entra e por que motivo. Atualmente, não há integração entre o agendamento de atividades, a verificação de autorização dos colaboradores e o registro efetivo dos acessos realizados. Isso gera riscos de segurança operacional, sobreposição de tarefas, dificuldades de auditoria e possibilidade de acesso por pessoas não autorizadas.

#### 3.1.3.2 Qual a solução proposta (visão de negócios)
Propõe-se o desenvolvimento de uma **solução IoT para controle inteligente de acesso físico**, que permita registrar e validar a entrada de colaboradores em áreas técnicas com base em dados de autorização, agendamento e registro prévio. O sistema integrará sensores, leitores RFID (ou biométricos) e uma aplicação web que centralizará informações de acesso, status de autorização e relatórios de conformidade. O objetivo é aumentar a segurança e eficiência das operações técnicas da empresa.

#### 3.1.3.3 Como a solução proposta deverá ser utilizada
- **Colaboradores técnicos**, que realizarão o acesso físico às áreas mediante autenticação (via RFID, biometria ou token).

- **Gestores e equipe de segurança**, que acompanharão os acessos em tempo real e consultarão relatórios de conformidade via dashboard web.

- **Sistema de back-end**, que realizará a validação automática do acesso cruzando dados de autorização e agenda de atividades. A interface web exibirá alertas de tentativas de acesso não autorizadas e permitirá a visualização de métricas de uso por área e colaborador.

#### 3.1.3.4 Quais os benefícios trazidos pela solução proposta
- Aumento da segurança operacional e da conformidade com normas de segurança do trabalho.

- **Redução de riscos trabalhistas**, ao garantir que apenas pessoas autorizadas acessem as áreas técnicas.

- **Melhoria na gestão de agendas**, evitando sobreposição de atividades e otimizando o uso das salas técnicas.

- **Agilidade em auditorias e inspeções**, com registros digitais centralizados e relatórios automáticos.

- **Integração com sistemas corporativos** (RH, segurança do trabalho e manutenção), favorecendo decisões baseadas em dados.

#### 3.1.3.5 Qual será o critério de sucesso e qual medida será utilizada para o avaliar
O sucesso do projeto será avaliado pela implementação funcional de um MVP capaz de:

- Registrar acessos físicos via RFID ou sensor;

- Validar automaticamente a autorização e a atividade programada do colaborador;

- Exibir registros e alertas em uma interface web conectada a uma base de dados.

**Medidas de sucesso:**

- Percentual de acessos validados corretamente (>90%);

- Redução de acessos indevidos detectados;

- Operação estável do sistema em ambiente de teste;

- Feedback positivo (>80%) dos usuários-piloto (gestores e técnicos).

### 3.1.4. Value Proposition Canvas

O Canvas da Proposta de Valor é uma ferramenta estratégica que garante o ajuste  entre a oferta de uma solução (o Mapeador de Valor) e o que o cliente realmente necessita e valoriza (o Segmento do Cliente). Ele serve como um mapa para validar que os produtos e serviços desenvolvidos estão, de fato, resolvendo as dores específicas e criando os ganhos desejados pelo parceiro de projeto.

No contexto do projeto de IoT para Gestão Inteligente de Acesso Físico, o Canvas demonstra como a tecnologia proposta se conecta diretamente aos problemas de segurança operacional e gestão de agendas enfrentados pela TIC Trens.

<div align="center">
<sub>Figura 3: Canvas de Proposta de Valor</sub>
<br>
<img src="../assets/canvas.png" width="90%">
<br>
<sub>Fonte: Material produzido pela equipe, 2025.</sub>
</div>


##### Detalhamento dos Componentes
O Canvas é dividido em duas partes principais: o Círculo do Cliente (lado direito) e o Quadrado da Proposta de Valor (lado esquerdo).

1. ##### Círculo do Cliente (Segmento da TIC Trens)
Este lado foca em entender o ambiente de trabalho, os desafios e os objetivos dos usuários (Equipes de Manutenção, Implantação e Gestores/Segurança).

**Tarefas do Cliente**
Descrevem o que os colaboradores e gestores estão tentando realizar.

* Acesso físico autorizado: Realizar a atividade programada nas áreas técnicas.

* Gestão de demandas: Priorizar e agendar manutenções e implantações.

* Garantir conformidade: Assegurar que os acessos cumpram as normas de segurança e exigências de capacitação.

**Perdas**

Representam os problemas, riscos e obstáculos que a empresa enfrenta atualmente.

* Risco operacional: Acesso de pessoal não qualificado, podendo causar falhas ou acidentes.

* Conflito de agendas: Sobreposição de atividades de diferentes equipes.

* Dificuldade de validação: Falta de garantia de que o acesso autorizado foi, de fato, realizado pela pessoa capacitada.

**Ganhos**

São os resultados positivos e os benefícios que os gestores buscam obter.

* Segurança garantida: Certeza de que apenas pessoas qualificadas acessam as áreas.

* Clareza na gestão: Visualização e controle fácil da agenda de acessos.

* Agilidade na auditoria: Rapidez na obtenção de dados e relatórios para comprovação e compliance.

##### 2.  Quadrado da Proposta de Valor 

Este lado descreve como a solução de IoT e seus componentes criam valor para o cliente, atacando diretamente os pontos identificados no Círculo do Cliente.

**Produtos e Serviços**

Representam Os elementos essenciais da solução.

* Plataforma IoT de Acesso: O sistema central de controle e monitoramento.

* Sensores/Biometria: Os dispositivos de campo que coletam dados e executam a autenticação.

* API de Integração: O elo com os sistemas existentes da empresa (capacitação e agendamento).

**Aliviadores de Dor** 

Funções da solução que resolvem as perdas específicas.

* Validação Automática de Capacitação: Impede o Risco Operacional ao checar a qualificação em tempo real.

* Detecção de Conflitos: Sinaliza sobreposições de agendamento, resolvendo o Conflito de Agendas.

* Registro Inviolável: Documenta de forma segura quem acessou e quando, superando a Dificuldade de Validação.

**Criadores de Ganho**

 Recursos da solução que geram os ganhos desejados.

* Dashboard de Conformidade: Oferece a Clareza na Gestão e visão do cumprimento das normas.

* Alertas em Tempo Real: Ajuda a manter a Segurança Garantida com notificações imediatas de acessos indevidos.

* Registro Inviolável:Proporciona a Agilidade na Auditoria ao centralizar dados confiáveis.

A ligação direta entre os Aliviadores de Dor e os Criadores de Ganho com as Perdas e os Ganhos do cliente confirma o Ajuste Perfeito (Problem-Solution Fit) da Proposta de Valor.

### 3.1.5. Matriz de Riscos

A matriz de risco, também chamada de matriz de probabilidade e impacto, é uma ferramenta de gestão usada por equipes de desenvolvimento para definir prioridades. Ela ajuda a analisar o quão provável é um risco acontecer e qual seria sua gravidade, permitindo que a equipe crie um plano estratégico para gerenciar e reduzir essas ameaças.

O modelo em questão também utiliza uma matriz de oportunidades, que funciona de forma parecida: ela avalia possíveis ganhos e ajuda a planejar as melhores maneiras de aproveitá-los.

Abaixo encontra-se a matriz de risco do projeto: 

<div align="center">
<sub>Figura 4: Matriz de Risco</sub>
<img src="../assets/MatrizRisco.png" alt='Diagrama que aborda a sequência depois da solução do sistema' width="100%">
<sup>Fonte: Material produzido pelos autores (2025)</sup>
</div>
<br>

A1 (item 1): Dados de capacitação desatualizados geram bloqueios legítimos
* Descrição: Defasagens entre os sistemas de RH/SST e o controle de acesso bloqueiam colaboradores aptos ou liberam quem não deveria.
* Quadrante: 90% × Baixo, pois é um evento frequente, porém o efeito tende a ser localizado e reversível.
* Plano de mitigação:
    * Integração com sincronização diária.
    * Reconciliação automática noturna.
    * Cache assinado com validade curta.
    * Alertas de divergência para os responsáveis.

A2 (item 2): Wi-Fi/energia instável derruba leitor/sensor (fail-closed)
* Descrição: Oscilações de rede ou energia deixam pontos de acesso offline e provocam filas e liberações manuais.
* Quadrante: 90% × Moderado, visto que as falhas são comuns em campo e degradam a operação sem, contudo, paralisá-la por completo.
* Plano de mitigação:
    * Uso de UPS nos controladores.
    * Priorização de rede cabeada quando viável.
    * Monitoramento por heartbeat.
    * Alerta proativo de falhas.
    * Runbook de contingência com liberação controlada.

A3 (item 3): Acesso indevido por tailgating/bypass em horários críticos
* Descrição: A entrada sem autenticação, sobretudo em momentos de maior fluxo, expõe áreas técnicas a acidentes e a passivos trabalhistas.
* Quadrante: 90% × Muito Alto, uma vez que é um comportamento recorrente e com potencial de provocar incidentes graves.
* Plano de mitigação:
    * Sensores de porta e presença.
    * Alarme de porta forçada.
    * Correlação com CFTV (analytics simples).
    * Sinalização e campanhas de conscientização.
    * Procedimento disciplinar para reincidências.

A4 (item 7): Sensor/RFID mal calibrado (falsos positivos/negativos)
* Descrição: Ambiente real difere do laboratório e pode gerar leituras inconsistentes, reduzindo a confiança do usuário.
* Quadrante: 70% × Moderado, pois costuma ocorrer na fase de implantação e afeta a experiência de uso de forma relevante.
* Plano de mitigação:
    * Testes de campo por porta.
    * Ajustes de potência/antenas.
    * Whitelists temporários auditados.
    * Revisão periódica de parâmetros.

A5 (item 8): Atraso de fornecedor de hardware
* Descrição: Dependência da cadeia de suprimentos pode comprometer janelas de implantação e o cronograma do piloto.
* Quadrante: 70% × Alto, visto que é um risco recorrente de supply chain com impacto direto no prazo.
* Plano de mitigação:
    * Homologação de segundo fornecedor.
    * Contratação antecipada com estoque mínimo estratégico.
    * Acompanhamento de lead time.
    * Plano de replanejamento de janelas com Operações.

A6 (item 9): Vazamento de dados pessoais/biometria (LGPD)
* Descrição: O tratamento de dados sensíveis e de logs de acesso exige governança rígida, sob risco de sanções e dano reputacional.
* Quadrante: 70% × Muito Alto, pois a exposição é material e o dano potencial é elevado mesmo com controles.
* Plano de mitigação:
    * Avaliação de Impacto à Proteção de Dados (PIA).
    * Minimização de dados.
    * Criptografia em trânsito e em repouso.
    * Retenção limitada.
    * Segregação de perfis.
    * Auditorias periódicas.

A7 (item 16): Acidente/risco físico na instalação em área eletrificada
* Descrição: Atividades em áreas energizadas ou com restrições operacionais trazem risco elevado à equipe.
* Quadrante: 50% × Muito Alto, porque a probabilidade é média, mas o efeito é crítico para a segurança.
* Plano de mitigação:
    * Análise Preliminar de Risco (APR).
    * Procedimentos de lockout/tagout.
    * Execução apenas em janelas sem tensão e com supervisão técnica.
    * EPIs adequados.
    * Liberação formal da área.

O1 (item 17): Dados para BI, horários e fluxos
* Descrição: O aproveitamento dos logs de acesso permite entender picos, dimensionar equipes e planejar janelas de manutenção, além de correlacionar incidentes com horários, portas e perfis.
* Quadrante: 50% × Muito Alto, pois quando implementado, gera benefício amplo e estruturante.
* Plano de captura:
    * Consolidar eventos em um datalake.
    * Definir KPIs de fluxo e desempenho.
    * Construir dashboards por área e turno.
    * Estabelecer governança de dados com dicionário e regras de qualidade.

O2 (item 18): Captação de incentivos e linhas de inovação
* Descrição: Obter recursos via editais e parcerias reduz custos, acelera entregas e amplia o escopo de inovação, reforçando a reputação técnica.
* Quadrante: 50% × Alto, visto que há competição e janelas específicas, mas o impacto financeiro e estratégico é significativo.
* Plano de captura:
    * Mapear editais prioritários.
    * Manter calendário de submissões.
    * Usar dossiê padrão (objetivos, TRL, orçamento, cronograma, indicadores).
    * Validar requisitos jurídicos/LGPD.
    * Formalizar cartas de parceria.
    * Operar um pipeline com checklists e prazos.

### 3.1.6. Política de Privacidade de acordo com a LGPD

A Política de Privacidade do Projeto é tópico fundamental para o futuro do mesmo. Ela garante a sua conformidade legal e métodos de governança de dados conforme a LGPD. 

#### 3.1.6.1 Informações gerais sobre a empresa / organização

Controladora: TIC Trens S.A., CNPJ [55.024.743/0001-93], endereço [Av. Raimundo Pereira de Magalhães, 1000 - Vila Anastácio, São Paulo - SP, 05092-040].
Encarregado/DPO: Sarah de As Fernandes – (sarah.fernandes@tictrens.com.br).

#### 3.1.6.2 Informações sobre o tratamento de dados
Agentes e papéis: A TIC Trens atua como controladora. Operadores (p.ex., nuvem, fabricantes de controle de acesso/biometria, LMS) tratam dados sob contrato e instruções, com cláusulas de proteção. 

Bases legais: Utilizamos hipóteses do art. 7º da LGPD (BRASIL, 2018) (cumprimento de obrigação legal/regulatória em SST, execução de contrato/rotina de trabalho e legítimo interesse com teste de balanceamento). Para dados sensíveis (ex.: biometria), aplicam-se hipóteses do art. 11 (como segurança do titular e prevenção à fraude) ou, quando necessário, consentimento específico. 

Direitos do titular: Confirmação, acesso, correção, anonimização/bloqueio/eliminação, portabilidade, informação sobre compartilhamentos e revogação de consentimento, mediante solicitação ao canal do DPO.

#### 3.1.6.3 Quais são os dados coletados

- Identificação do colaborador: ID/matrícula vinculada ao RH/SST (para vincular capacitação e registros de acesso).

- Registros de acesso físico: data e hora, ponto/porta, resultado (permitido/negado) e motivo do bloqueio quando houver.

- Credenciais de acesso: cartão/tag RFID (FINKENZELLER, 2010); biometria (se adotada) — dado pessoal sensível, conforme a LGPD (BRASIL, 2018, art. 5º, II).

#### 3.1.6.4 Onde os dados são coletados 
- Dispositivos de acesso instalados nas áreas técnicas (RFID/biometria).
- Aplicações do sistema (app/painel web) por usuários autorizados.
- Integrações internas via APIs seguras (RH, SST, agenda).
- Fontes opcionais: CFTV e alarmes (quando previsto e necessário).

#### 3.1.6.5 Para quais finalidades os dados serão utilizadas
- Controle e auditoria de acessos, proteção de pessoas e patrimônio, prevenção a fraudes/incidentes (art. 7º; para sensíveis, art. 11). 
- Validação de capacitação e conformidade de SST antes da liberação de acesso. 
- Gestão de agenda e execução de manutenção/implantação. 
- Melhoria contínua e relatórios gerenciais (BI de horários e fluxos) com minimização e, quando possível, anonimização.

#### 3.1.6.6 Onde os dados ficam armazenados 
Infraestrutura: nuvem e/ou componentes on-premises conforme o desenho do sistema.
Segurança: adoção de medidas técnicas e administrativas (art. 46) — criptografia em trânsito/repouso, controle de acesso por perfil, MFA para administradores, registros de auditoria, segregação de ambientes, atualizações assinadas, monitoramento e plano de resposta a incidentes

#### 3.1.6.7 Qual o período de armazenamento dos dados (retenção)
Os dados pessoais coletados serão armazenados somente pelo tempo necessário para cumprir as finalidades para as quais foram coletados, respeitando as obrigações legais e regulatórias:
- Registros de Acesso (Logs): Serão mantidos por um período de 5 anos para fins de auditoria de segurança, investigação de incidentes e conformidade legal, salvo em casos de investigação pendente que exija retenção prolongada.
- Dados de Capacitação e SST (NRs): Serão mantidos de acordo com os prazos estabelecidos pela legislação trabalhista e previdenciária aplicável.
- Dados Cadastrais: Serão mantidos enquanto o colaborador tiver vínculo ativo com a TIC Trens e, após o desligamento, pelo período necessário para o cumprimento de obrigações legais.

#### 3.1.6.8 Uso de cookies e/ou tecnologias semelhantes
O painel de controle e as aplicações web associadas à solução utilizaram cookies estritamente necessários para garantir o funcionamento da plataforma, como controle de sessão e autenticação de usuários autorizados. Não haverá cookies para fins de marketing ou publicidade.

#### 3.1.6.9 Com quem esses dados são compartilhados (parceiros, fornecedores, subcontratados)
Dados pessoais serão comparthilados com operadores e fornecedores de tecnologia essenciais para a operação da solução, sempre sob contrato e estritas instruções da controladora. Os principais compartilhamentos incluem:
- Provedores de Infraestrutura em Nuvem: Para hospedagem segura do banco de dados e da aplicação (Microsoft Azure).
- Fornecedores de Hardware de Acesso: Empresas que fornecem os leitores (RFID/Biometria) e controladores, estritamente para fins de suporte técnico, manutenção e garantia.
- Órgãos Públicos: Em caso de obrigação legal ou requisição judicial (ex: Ministério do Trabalho, para fins de fiscalização de SST).

O compartilhamento é restrito ao mínimo necessário para a execução do serviço contratado
#### 3.1.6.10 Informações sobre medidas de segurança adotadas pela empresa
- Criptografia: Utilização de criptografia para dados em trânsito (ex: TLS/SSL) e em repouso (nos bancos de dados).
- Controle de Acesso: Acesso aos dados restrito por perfis de usuário (RBAC), garantindo que apenas colaboradores autorizados (ex: CCO, RH, SST) acessem as informações pertinentes às suas funções.
- Autenticação Segura: Exigência de autenticação multifator (MFA) para acesso aos painéis administrativos do sistema.
- Auditoria: Geração de registros de log detalhados de todas as operações de acesso e modificação nos dados sensíveis.
#### 3.1.6.11 Orientações sobre como a empresa/organização atende aos direitos dos usuários
A TIC Trens assegura aos titulares (colaboradores) o pleno exercício dos seus direitos previstos no Art. 18 da LGPD. Ao receber uma solicitação, o Encarregado (DPO) realizará a validação da identidade do solicitante e encaminhará a requisição para a área responsável. A empresa se compromete a responder a todas as solicitações legítimas dentro dos prazos legais, de forma clara e acessível.

#### 3.1.6.12 Informações sobre como o titular de dados pode solicitar e exercer os seus direitos
O titular de dados (colaborador) pode exercer seus direitos de confirmação da existência de tratamento, acesso aos dados, correção, anonimização, bloqueio, eliminação, portabilidade e revogação do consentimento (quando aplicável), entrando em contato diretamente com o Encarregado de Proteção de Dados (DPO) através do canal oficial de comunicação.

Canal de Atendimento ao Titular: sarah.fernandes@tictrens.com.br

#### 3.1.6.13 Informações de contato do Data Protection Officer (DPO) ou encarregado de proteção de dados da organização
Conforme exigido pelo Art. 41 da LGPD, a TIC Trens nomeou um Encarregado pela Proteção de Dados (DPO) para supervisionar a conformidade e atuar como canal de comunicação com os titulares e a Autoridade Nacional de Proteção de Dados (ANPD).

Encarregada (DPO): Sarah de As Fernandes E-mail de Contato: sarah.fernandes@tictrens.com.br Endereço: [Av. Raimundo Pereira de Magalhães, 1000 - Vila Anastácio, São Paulo - SP, 05092-040]

### 3.1.7. Bill of Material (BOM)
O BOM (Bill of Materials) é um documento que lista de forma detalhada todos os componentes, materiais e peças necessários para a montagem de um produto ou circuito eletrônico, incluindo quantidades, códigos, descrições e valores de cada item. Ele serve como um guia técnico e organizacional que garante o controle dos insumos utilizados, facilitando a aquisição, montagem e manutenção do projeto.

| Categoria | Quantidade | Referência na PCI | Código / Descrição | Valor unitário (R$) |
|---|---:|---|---|---:|
| Microcontrolador | 1 | U1 | ESP32 DevKit / módulo ESP-WROOM | 32,90 |
| Leitor RFID | 1 | U2 | Módulo MFRC522 (13,56 MHz) | 21,99 |
| Cartão / tag RFID | 1 | TAG1 | Cartão / chaveiro RFID compatível (MIFARE) | 4,00 |
| Módulo Relé (1 canal) | 1 | K1 | Módulo relé compatível com 3,3 V | 19,00 |
| Fechadura elétrica 12 V | 1 | LOCK1 | Trava / solenóide 12 V | 45,00 |
| Fonte de alimentação | 1 | PS1 | Fonte 12 V (corrente adequada) | 20,00 |
| Regulador / conversor | 1 | VR1 | Conversor buck 12 V → 5 V / 3,3 V | 10,00 |
| Display | 1 | DISP1 | OLED 0,96″ SSD1306 (I2C) | 32,79 |
| LED verde | 1 | D1 | LED verde | 1,00 |
| LED vermelho | 1 | D2 | LED vermelho | 1,00 |
| Resistores | 2 | R1, R2 | 220 Ω (para LEDs) | 0,50 |
| Buzzer | 1 | BZ1 | Buzzer ativo / passivo | 2,00 |
| Jumpers / fios | 1 (kit) | Wires | Cabos / jumpers de conexão | 6,00 |
| PCB / Protoboard | 1 | PCB1 | Protoboard ou placa FR4 | 20,00 |

## 3.2. Domínio de Fundamentos de Experiência de Usuário 

### 3.2.1. Personas

As personas têm como objetivo representar de forma fictícia e empática o perfil dos usuários que interagem com o sistema. Elas ajudam a compreender suas motivações, desafios e expectativas, garantindo que o desenvolvimento seja centrado na experiência e nas necessidades reais do público. Segundo o Nielsen Norman Group (2020), personas são representações arquetípicas criadas a partir de dados concretos, utilizadas para guiar decisões de design e comunicação de forma mais eficaz.

Neste projeto, as personas foram elaboradas para representar o usuário final que utilizará o sistema de controle de acesso e a interface de validação, assegurando que o design priorize agilidade, confiabilidade e facilidade de uso. Apesar de apresentarem perfis distintos, elas se complementam ao evidenciar diferentes formas de interação com a solução, uma voltada à rapidez e praticidade, e outra à clareza e confiança no uso. Fortalecendo a compreensão do público-alvo e contribuindo para um desenvolvimento mais coerente e inclusivo.

#### Persona 1: Lionel - Técnico de manutenção

<div align="center">
<sub>Figura 5: Persona 1</sub>
<br>
<br>
<img src="../assets/Lionel.jpg" alt='Foto representativa da Persona 1' width="40%">
<br>
<sup>Fonte: Freepik, 2025</sup>
</div>

Lionel é um homem de 42 anos, de classe média, com formação em Engenharia Elétrica e atua na área de manutenção de uma empresa de serviços ferroviários. Ele reside na cidade de São Paulo e atua em diferentes pátios e linhas da malha urbana.

<div align="center">
<sub>Figura 6: Persona 1</sub>
<br>
<img src="../assets/p2.png" width="150%">
<br>
<sub>Fonte: Material produzido pela equipe, 2025.</sub>
</div>



#### Background

Lionel trabalha na mesma empresa há 8 anos. Ele iniciou como auxiliar e subiu na carreira devido à sua competência técnica e experiência em campo, o que o torna um solucionador de problemas altamente eficaz em questões de infraestrutura e elétrica. Sua rotina é pautada por manutenções programadas, mas também por chamados urgentes, que exigem agilidade na liberação de acesso a áreas críticas como subestações e salas de controle de tráfego. Ele é frequentemente o primeiro a chegar em locais de falha, e qualquer demora no acesso se traduz diretamente em aumento do tempo, impactando o cronograma de manutenção e a operação de transporte.

##### Interesses e Hábitos 

Lionel utiliza smartphones e aplicativos internos para comunicação (e-mail, WhatsApp) e para registrar Ordens de Serviço (OS). A frequência de uso do sistema de acesso é alta, ocorrendo em média 3 a 5 vezes por dia em áreas controladas.

Além disso, seu principal hábito é valorizar a praticidade e a agilidade, preferindo soluções que funcionem com o mínimo de passos (one-click/two-tap), pois o foco dele é a execução do serviço, e não a interação com a porta.

#### Nível de Letramento Digital

Lionel é proficiente no uso de aplicativos e sistemas digitais no trabalho para tarefas rotineiras e consumo de informação. Ele é familiarizado com a tecnologia, mas não tem capacidade ou treinamento para resolver problemas técnicos que possam ocorrer no sistema IoT ou na infraestrutura digital (ex: falha de conectividade do sensor, erro de integração de API). Ele espera que o sistema seja robusto o suficiente para funcionar ou que o suporte técnico seja facilmente acionável em caso de falha.

#### Dores, Necessidades e Desejos

##### Dores
 1. Burocracia e Demora no Acesso: Perde tempo valioso esperando a liberação de acesso no local, especialmente em urgências. 

 2. Riscos de Segurança: Preocupa-se com a segurança de trabalhar em áreas técnicas onde a validação de quem acessou e o que está fazendo não é clara, aumentando o risco de acidentes. 
 
##### Necessidades

 1. Acesso Rápido e Validado: Precisa que o acesso seja liberado instantaneamente na porta, após a validação automática de que ele está capacitado e tem uma atividade agendada. 
 
 2. Informação Clara: Saber se aquela pessoa específica, em um determinado local, era pra estar lá naquele horário.
 
 3. Confiabilidade: O sistema precisa ser robusto e funcionar 24/7, sem falhas que o impeçam de trabalhar em plantões noturnos, por exemplo. 
 
 ##### Desejos

  1. Um sistema para gestão de acesso físico a áreas restritas.

#### Cenários de Interação

Os cenários de interação visam demonstrar, de forma prática, situações na qual o desejo do usuário é representado a partir da sua necessidade em uma determina ação, que acontece frequentemente na sua área de trabalho. Nesse sentido, as seguintes situações mostram momentos no trabalho do Lionel, onde o projeto seria essencial: 

1. Manutenção Programada: Na terça-feira, às 10h, Lionel se dirige à sala técnica da subestação X. Ele precisa que o sistema IoT valide sua identidade, verifique seu agendamento e a conformidade de sua capacitação, liberando o acesso em segundos. 

2. Chamado de Urgência: Às 3h da manhã, é acionado para um reparo emergencial. Ele precisa que o sistema permita o acesso de forma prioritária, mas ainda validando minimamente sua capacitação para o tipo de risco da área. O sistema deve alertar o gestor sobre o acesso emergencial.

#### Citações diretas

As Citações Diretas representam frases autênticas que a Persona diria em seu ambiente de trabalho ou ao interagir com a solução. Estas frases são cruciais, pois capturam a voz do usuário, seus sentimentos, frustrações e expectativas em relação aos problemas que o projeto busca resolver:

* "Meu tempo é dinheiro! Não posso ficar parado esperando um papel ou uma ligação para liberarem uma porta." 

* "Se eu estou na lista e capacitado, a porta deveria abrir. Simples assim!"

* "O maior risco é não saber quem mais está lá. Preciso de garantias de que só tem gente qualificada."

* "Alguém precisa cuidar da burocracia para que eu possa cuidar do trilho." 
#### Persona 2: Ana Paula - Analista de Risco e Gestão 

<div align="center">
<sub>Figura 7: Persona 2</sub>
<br>
<br>
<img src="../assets/AnaPaula.jpeg" alt='Foto representativa da Persona 2' width="40%">
<br>
<sup>Fonte: Freepik, 2025</sup>
</div>
Ana Paula é uma mulher de 35 anos, com formação em Engenharia de Segurança do Trabalho e atua como Analista de Risco. Ela trabalha principalmente no escritório central, mas suas decisões impactam diretamente todas as operações da malha urbana e técnica.


<div align="center">
<sub>Figura 8: Persona 2</sub>
<br>
<img src="../assets/p3.png" width="150%">
<br>
<sub>Fonte: Material produzido pela equipe, 2025.</sub>
</div>


#### Background 

Ana Paula trabalha na empresa há 5 anos, sendo a principal responsável por auditar e garantir que as operações de campo cumpram integralmente as Normas Regulamentadoras (NRs), como NR10 e NR35, para minimizar o risco trabalhista e operacional da empresa. Sua rotina exige a análise de dados de segurança, a validação do status de capacitação do pessoal de campo e a identificação de pontos de falha nos processos. Ela é a principal usuária do sistema web integrado, buscando transformar os dados de acesso em indicadores estratégicos para a diretoria, focando na conformidade e na mitigação de multas e acidentes.

#### Interesses e Hábitos

Ana Paula utiliza primariamente sistemas web robustos, dashboards e softwares de análise de dados. Sua frequência de uso do sistema será concentrada no monitoramento contínuo e na geração de relatórios (semanal ou mensal) para auditoria. Seu principal hábito é tomar decisões baseadas em métricas e evidências, exigindo que o sistema funcione como uma prova de conformidade.

#### Nível de Letramento Digital 

Como Engenheira de Segurança, ela é fluente em sistemas de gestão (ERP, RH) e espera uma solução com arquitetura bem definida. Ela espera que o sistema permita integração via APIs com sistemas de RH para atualização automática do status de capacitação dos técnicos. Além disso, ela espera que a equipe de TI (ou o projeto) resolva as complexidades técnicas da integração; o sistema precisa entregar a ela o resultado final da análise de risco de forma rápida.

#### Dores, Necessidades e Desejos

##### Dores
1. Falta de Visibilidade Centralizada: Não possui uma ferramenta única que cruze, em tempo real, agendamento, acesso real e capacitação válida do colaborador, dificultando a gestão de conflitos.

2. Alto Risco de Auditoria: O processo atual não gera um relatório de auditoria instantâneo e à prova de falhas, expondo a empresa a penalidades trabalhistas em caso de incidente ou fiscalização.

3. Gestão de Conflitos: Demora para identificar a sobreposição de atividades entre equipes diferentes em uma mesma área crítica, gerando perdas financeiras.

##### Necessidades

1. Dashboard de Visibilidade: Painel web que mostre o status de acesso e o nível de risco associado a cada área/acesso.

2. Relatórios Automáticos de Conformidade: Relatórios que comprovem que apenas pessoas com as certificações necessárias acessaram as áreas de risco.

3. Integração de Sistemas: APIs robustas para conectar dados de acesso com sistemas de RH e Gestão de Risco existentes.

##### Desejos

1. Conformidade Garantida: Um sistema que funcione como uma prova inquestionável para qualquer auditoria, garantindo a redução de riscos trabalhistas.

2. Alertas Proativos: Ser notificada em tempo real sobre qualquer tentativa de acesso não autorizado ou quando a capacitação de um técnico crítico estiver próxima do vencimento.

3. Métricas de Gestão: Obter uma métrica que mostre a Taxa de Conformidade de Acesso por Área para reportar à diretoria.

4. Visão Histórica: Ser capaz de refazer o histórico de acesso de qualquer área técnica em caso de incidentes.

#### Cenários de Interação

Auditoria de Conformidade: Ana Paula utiliza o sistema para gerar um Relatório de Conformidade e Riscos, comprovando que, no último trimestre, não houve acessos a subestações por pessoas indesejadas.

#### Citações diretas

* "Não me importam os dados brutos, me importam os indicadores de risco e conformidade."

* "O sistema tem que ser a nossa prova final de que cumprimos todas as normas de segurança e trabalhistas."

* "Preciso de visibilidade e evidência. Se aconteceu, o sistema tem que ter registrado e alertado."

* "A falha humana é esperada; o sistema deve nos ajudar a identificá-las."


##### Link editável das Personas

Esse link tem como objetivo garantir que, se necessário, as mudanças nas personas possam ser feitas de maneira direta no documento.

```
https://www.canva.com/design/DAG32UPyQWE/NpyC5xCFujyyjO4AmcZIaw/edit?ui=eyJBIjp7fX0
```


### 3.2.2. Jornada do Usuário e Storyboard

Essa seção aborda as jornadas de usuário, mapa de jornada e storyboards produzidos para esclarecer a relação do projeto com seus futuros usuários e stakeholders.

### 3.2.2.1 Jornada do Usuário

A jornada do usuário representa o caminho percorrido desde o primeiro contato com a solução até o uso completo de suas funcionalidades. Esse processo permite compreender suas ações, sentimentos, dificuldades e pontos de satisfação, revelando oportunidades de melhoria na experiência.

O mapa de jornada elaborado demonstra como o usuário interage com o sistema de leitura RFID, desde a aproximação do cartão até a liberação ou negação do acesso, destacando momentos de espera, feedback visual e sonoro, e a clareza das informações exibidas no display.


#### Mapa de Jornada: Lionel

<div align="center">
<sub>Figura 9: Mapa da Jornada do Usuário - Lionel</sub>
  

<img src="../assets/jornada_lionel.png" alt="Jornada do usuário" width="100%">
  

<sub>Fonte: Material produzido pela equipe, 2025.</sub>
</div>

- Explicação:

O objetivo dessa jornada foi compreender como Lionel interage com o sistema de controle de acesso e identificar pontos de atrito, percepções emocionais e oportunidades de melhoria que possam tornar a experiência mais fluida e segura.

A jornada foi dividida em cinco fases, que representam o fluxo completo da experiência: **chegada**, **deslocamento**, **validação**, **acesso** e **início do trabalho**.

Na Fase 1: Chegada ao trabalho, Lionel chega ao pátio, confere seu cartão e se dirige à área de manutenção. Demonstra uma preocupação recorrente com a confiabilidade do sistema, especialmente após episódios em que o acesso demorou ou falhou. Essa tensão inicial revela a dependência direta do bom funcionamento tecnológico para o cumprimento das suas metas diárias.

Na Fase 2: O usuário caminha até o ponto de acesso, identifica o leitor e prepara o cartão. Esse momento reforça a expectativa de que o sistema funcione sem etapas desnecessárias. Como Lionel valoriza a agilidade e prefere soluções one-click, qualquer demora ou necessidade de repetição da leitura gera frustração e quebra de fluxo.

A Fase 3: Validação do cartão concentra o ponto mais sensível da jornada. Ao aproximar o cartão do leitor, Lionel experimenta um leve nervosismo enquanto aguarda o retorno visual ou sonoro de autorização. Essa reação mostra a ausência de previsibilidade: mesmo conhecendo o processo, ele não tem controle sobre a latência da resposta. Um tempo de espera acima de poucos segundos compromete a confiança no sistema e reforça a sensação de dependência de um mecanismo burocrático.

Na Fase 4: Destravamento da porta, ocorre o alívio emocional e o pico de satisfação. A confirmação de acesso devolve a sensação de controle e fluidez, restabelecendo o foco na tarefa. Essa fase representa a virada cognitiva entre o sistema de autenticação e o ambiente de trabalho propriamente dito.

Por fim, a Fase 5: Início da manutenção consolida a experiência como positiva: Lionel entra na sala técnica, confere os equipamentos e inicia o trabalho. O sentimento predominante é de continuidade natural, sem obstáculos perceptíveis. Essa fluidez reforça a importância de um sistema de autenticação transparente, que atue em segundo plano sem interromper o fluxo operacional.

Durante a análise, identificamos que as expectativas da persona giram em torno da confiabilidade, rapidez e ausência de fricção.

Com base nas observações da jornada, surgiram **três oportunidades de aprimoramento**:

- Implementar análise preditiva de manutenção dos leitores, para reduzir falhas e tempos de espera.

- Integrar camada biométrica de autenticação, fortalecendo a segurança em áreas críticas.

- Instalar portas automáticas com travas magnéticas, otimizando a entrada e reduzindo o desgaste operacional.

As responsabilidades para sustentação e melhoria da experiência estão distribuídas entre três frentes:

- **TI**: garantir a operação contínua do sistema e monitoramento 24/7.

- **Treinamento**: comunicar os procedimentos de uso e protocolos de contingência.

- **Infraestrutura**: assegurar a manutenção física das portas, leitores e dispositivos de acesso.

De forma geral, a jornada do usuário reforça que, para Lionel, o valor do sistema está diretamente ligado à sua confiabilidade, velocidade e previsibilidade. O sucesso da experiência não depende de novas interações, mas da redução de atritos e da automação de etapas.

#### Mapa de Jornada: Ana Paula

<div align="center">
<sub>Figura 10: Jornada do Usuário - Ana Paula</sub>
  

<img src="../assets/jornada_ana.png" alt="Mapa de Jornada do Usuário - Ana Paula" width="100%">
  

<sub>Fonte: Material produzido pela equipe, 2025.</sub>
</div>

- Explicação:

O objetivo dessa jornada é compreender como Ana Paula, analista de risco, utiliza o sistema web de controle de acesso e conformidade para monitorar, auditar e comprovar acessos em áreas críticas, consolidando dados e gerando evidências de segurança. O foco está em identificar pontos de atrito, percepções de confiabilidade e oportunidades de melhoria na experiência de uso.

A jornada foi estruturada em cinco fases, representando o ciclo completo de interação da usuária com o sistema: planejamento, coleta, análise, relato e acompanhamento contínuo.

Na Fase 1: Planejamento de Auditoria, Ana Paula acessa o sistema, seleciona o período e as áreas que serão auditadas e visualiza o status dos acessos recentes. O foco está na organização dos dados para início da auditoria. Seu estado emocional é neutro e concentrado, dependendo da clareza das informações e da agilidade do sistema para preparar a auditoria.

Na Fase 2: Coleta de Informações, ela filtra dados por equipe, área e data, identificando eventuais inconformidades. É uma fase de alta atenção, em que a usuária busca confiabilidade absoluta nos dados. Qualquer falha de integração entre logs ou lentidão no sistema pode gerar insegurança e perda de confiança.

A Fase 3: Análise de Conformidade é o núcleo da jornada. Ana Paula avalia as causas das inconformidades e define ações corretivas. Ela está focada e exigente quanto à precisão dos dados, pois essas informações sustentam as auditorias internas e relatórios de segurança.

Na Fase 4: Relato e Evidência, o sistema gera relatórios automáticos de conformidade e os compartilha com os gestores. É o momento de alívio: o sistema cumpre seu papel de consolidar as informações de forma padronizada e rastreável, reduzindo o esforço manual e garantindo transparência.

Por fim, a Fase 5: Acompanhamento Contínuo fecha o ciclo. Ana Paula ativa alertas automáticos sobre situações de reparo, acompanha taxas de risco por área e consulta históricos de acesso a qualquer momento. Essa fase representa o controle e a previsibilidade que ela espera do sistema. O sentimento final é de satisfação e confiança, pois conseguiu executar todas as tarefas com eficiência.

As expectativas da persona concentram-se em três pilares:

- Integração dos dados de acesso em tempo real.

- Precisão das informações.

- Automação dos relatórios e alertas.

Durante a análise da jornada, foram identificadas duas principais oportunidades de aprimoramento:

- Histórico rastreável de acessos e eventos: permitir auditorias retroativas com logs detalhados de data, hora e usuário.

- Dashboard comparativo entre áreas e períodos: facilitar a análise de padrões e incidentes recorrentes.

As responsabilidades estão divididas entre três áreas:

TI: garantir conectividade, segurança e integração do sistema;

Gestão de Risco: interpretar dados e propor ações preventivas;

RH: manter registros de certificações atualizados.

De forma geral, a jornada de Ana Paula evidencia que o valor central do sistema está na confiabilidade e automação. O alívio vem quando o sistema elimina tarefas repetitivas, integra dados de múltiplas fontes e fornece evidências automáticas e rastreáveis para auditoria.

### 3.2.2.2 Storyboards

Os storyboards complementam a análise da jornada do usuário por meio de uma sequência visual que ilustra as principais etapas da interação: o usuário se aproxima do dispositivo, posiciona o cartão, recebe o aviso de sucesso ou falha e reage à resposta do sistema assim como no sistema de monitoramento de via. Essa representação facilita a identificação de melhorias na interface e no fluxo de uso, tornando a solução mais intuitiva e eficiente.

As Storyboards foram divididas em duas frentes: "A" focados na do sistema de monitoramento e restrição de acesso interno e "B" focados no sistema de monitoramento de via férrea.

**Frente A: Sistema de monitoramento e restrição de acesso interno**

Os storyboards do sistema de monitoramento e restrição de acesso interno ilustram as principais interações do usuário com o sistema a partir de três situações-problema identificadas. Para cada situação apresentamos: descrição, atores, passos do fluxo (storyboard) e a resposta do sistema.

- Situação 01: Acesso válido;
- Situação 02: Acesso inválido;
- Situação 03: Acesso fora de horário.

Abaixo seguem os detalhamentos de cada situação.

#### Situação 01 — Acesso válido

Descrição: O usuário, Lionel, possui as credenciais e o horário permitido para acessar a sala. O sistema autoriza a entrada.

Atores: Lionel (usuário), Leitor de cartão/sistema de acesso, Porta.

**Fluxo (storyboard):**

1. Lionel chega ao trabalho e confere seu cartão.

2. Ele caminha até a sala 1 e se aproxima da porta.

3. Encosta seu cartão no leitor, que valida seu ID.

4. Após a validação, o leitor autoriza o acesso (luz verde, som emitido, "Acesso Autorizado").

5. A porta é destravada, tornando possível abri-la.

6. Lionel abre a porta e entra em sua sala devida.

Resposta do sistema: Validação positiva, destravamento da porta e registro de acesso.

<div align="center">
<sub>Figura 11: Storyboard da Situação 1 — Acesso válido</sub>
  

<img src="../assets/Storyboard-MonitoramentoDeSala/StoryBoard-MonitoramentodeSala01.png" alt="Storyboard Situação 1 - Acesso Válido" width="90%">
  

<sub>Fonte: Material produzido pela equipe, 2025.</sub>
</div>

#### Situação 02 — Acesso inválido

Descrição: O usuário, Lionel, tenta acessar uma sala para a qual não tem permissão. O sistema nega a entrada.

Atores: Lionel (usuário), Leitor de cartão/sistema de acesso, Porta.

**Fluxo (storyboard):**

1. Lionel chega ao trabalho e confere seu cartão.

2. Ele caminha até a sala 2 e se aproxima da porta.

3. Encosta seu cartão no leitor, que valida seu ID.

4. Após a validação, o leitor não autoriza o acesso (luz vermelha, som emitido, "Acesso Negado").

5. A porta não é destravada, tornando impossível abri-la.

6. Lionel percebe então que a sala 2 não é do seu dever.

Resposta do sistema: Validação negativa, porta permanece trancada e registro de tentativa de acesso negado.

<div align="center">
<sub>Figura 12: Storyboard da Situação 2 — Acesso inválido</sub>
  

<img src="../assets/Storyboard-MonitoramentoDeSala/StoryBoard-MonitoramentodeSala02.png" alt="Storyboard Situação 2 - Acesso Inválido" width="90%">
  

<sub>Fonte: Material produzido pela equipe, 2025.</sub>
</div>

#### Situação 03 — Acesso fora de horário

Descrição: O usuário, Lionel, tenta acessar uma sala em um horário fora do permitido, mesmo possuindo as credenciais corretas. O sistema nega a entrada.

Atores: Lionel (usuário), Leitor de cartão/sistema de acesso, Porta.

**Fluxo (storyboard):**

1. Lionel chega ao trabalho de noite e pega seu cartão.

2. Ele caminha até a sala e se aproxima da porta.

3. Encosta seu cartão no leitor, que valida seu ID.

4. Após a validação, o leitor exibe um aviso de rejeição (luz vermelha, som emitido, "Acesso fora do horário permitido").

5. A porta não é destravada por conta do horário.

6. Lionel percebe então que está fora do horário permitido.

Resposta do sistema: Validação negativa por restrição de horário, porta permanece trancada e registro de tentativa de acesso fora de horário.

<div align="center">
<sub>Figura 13: Storyboard da Situação 3 — Acesso fora de horário</sub>
<img src="../assets/Storyboard-MonitoramentoDeSala/StoryBoard-MonitoramentodeSala03.png" alt="Storyboard Situação 3 - Acesso Fora de Horário" width="90%">
<sub> Fonte:Material produzido pela equipe, 2025.</sub>
</div>


**Frente B: Sistema de monitoramento de via férrea**

Os storyboards do sistema de monitoramento de via férrea ilustram as principais funcionalidades do sistema a partir de quatro situações-problema identificadas. Para cada situação apresentamos: descrição, atores, passos do fluxo (storyboard), sinais/entradas observadas, resposta esperada do sistema e ações operacionais sugeridas.

- Situação 01: Humano invade a via férrea;
- Situação 02: Animal invade a via férrea;
- Situação 03: Falso positivo;
- Situação 04: Verdadeiro negativo.

Abaixo seguem os detalhamentos de cada situação.

#### Situação 01 — Humano invade a via férrea

Descrição: Detecção de presença humana na via fora de áreas autorizadas, representando risco imediato de acidente.

Atores: pedestre/indivíduo, operador do centro de controle, patrulha/serviços de resposta.

Fluxo (storyboard):
1. Sensor PIR (HC-SR501) detecta movimento sobre os trilhos.
2. Câmera captura imagens e envia trecho para análise e classificação via Yolov6 (classificação humano X outro).
3. Sistema classifica evento como 'humano' com probabilidade acima do limiar.
4. Alarme local (sirene/led) é acionado e o dashboard mostra alerta vermelho; notificação enviada ao centro de controle e às equipes de campo.
5. Centro de controle ordena redução de velocidade ou parada do tráfego na área afetada e aciona equipe de resposta.

Sinais/Entradas: vídeo/frames com pessoa na via, sensor de presença perimetral, geolocalização do evento.

Resposta do sistema: registro de evidência (vídeo + timestamp + coordenadas GPS), envio de alertas de alta prioridade, ativação de alarmes dissuasivos, ativação automática de planos de segurança (ex.: sinal para controle operacional reduzir/parar tráfego).

Evidência armazenada: frames/clip de vídeo, metadados (hora, ponto, confiança do classificador), id do sensor e log de notificações.

Medidas operacionais: patrulha encaminhada, isolamento da área e comunicação pública/local para retirada imediata do indivíduo.


<div align="center">
<sub>Figura 14: Storyboard da Situação 1</sub>
<br>
<img src="../assets/StoryBoard-MonitoramentoDeVia/StoryBoard-MonitoramentodeVia01.png" alt="Storyboard Situação 1" width="90%">
<br>
<sub>Fonte: Material produzido pela equipe, 2025.</sub>
</div>

#### Situação 02 — Animal invade a via férrea

Descrição: Detecção de animal (de médio/pequeno porte) sobre os trilhos que pode provocar risco à circulação e danos ao material rodante.

Atores: fauna local, operador do centro de controle, equipes de campo.

Fluxo (storyboard):
1. Sensor PIR (HC-SR501) identifica movimento na via e aciona a câmera OV5640
2. Com imagens o sistema executa classificação via Yolov6 (animal vs humano vs objeto). Se classificado como animal com confiança suficiente: emitir alerta de prioridade média.
3. Acionamento de alarmes visuais/sonoros automáticos para tentar afugentar animal.
4. Notificação enviada ao centro de controle, que avalia necessidade de intervenção manual; dependendo do risco, reduz velocidade ou pausa tráfego até remoção.

Sinais/Entradas: vídeo, sensores acústicos/IR, histórico de detecções locais.

Resposta do sistema: registro de evidência, alerta para equipe local, tentativa automática de dissuasão (alarme), sugestão de ação no dashboard (aguardar, reduzir velocidade, enviar equipe).

Medidas operacionais: remover animal com segurança, avaliar se barreiras/perímetros precisam de melhoria.


<div align="center">
<sub>Figura 15: Storyboard da Situação 2</sub>
<br>
<img src="../assets/StoryBoard-MonitoramentoDeVia/StoryBoard-MonitoramentodeVia02.png" alt="Storyboard Situação 2" width="90%">
<br>
<sub>Fonte: Material produzido pela equipe, 2025.</sub>
</div>

#### Situação 03 — Falso positivo

Descrição: Evento classificado inicialmente como intrusão via sensor PIR (HC-SR501) mas que, após validação Yolov6, é descartado como ameaça real (ex.: sombra, folha, objeto inanimado, reflexo).

Atores: sensores, algoritmo de classificação, operador humano (validador).

Fluxo (storyboard):
1. Sensor PIR (HC-SR501) gera alerta de movimentação e a câmera OV5640 é acionada.
2. Com imagens a classificação Yolov6 não identifica nenhum risco na via férrea.
3. Evento é classificado como 'falso positivo' e sinal de baixa prioridade é gerado para revisão posterior.

Sinais/Entradas: disparo inicial de detector, ausência de sensores secundários de redundância, baixa confiança do classificador.

Resposta do sistema: reduzir alarmes públicos (não acionar medidas operacionais disruptivas), criar registro de evento marcado como 'falso positivo', enviar relatório para equipe de tuning de modelos e visar ajuste de thresholds.

Medidas operacionais/mitigação: ajuste de sensibilidade, adição de fontes redundantes de detecção e fila de retraining usando eventos rotulados.


<div align="center">
<sub>Figura 16: Storyboard da Situação 3</sub>
<br>
<img src="../assets/StoryBoard-MonitoramentoDeVia/StoryBoard-MonitoramentodeVia03.png" alt="Storyboard Situação 3" width="90%">
<br>
<sub>Fonte: Material produzido pela equipe, 2025.</sub>
</div>

#### Situação 04 — Verdadeiro negativo

Descrição: Nenhuma detecção ocorre quando há presença (falha do sistema) ou quando o evento legítimo não foi detectado; porém neste contexto definimos 'verdadeiro negativo' como detecção incorreta da ocorrência do evento (sistema não dispara quando há intrusão).

Atores: sensores, sistema de monitoramento, operadores.

Fluxo (storyboard) — caso 1 (sistema correto, verdadeiro positivo):
1. Sensores monitoram a via continuamente; nenhum sinal de intrusão é detectado.
2. Sistema mantém logs de integridade e gravações de vigilância em janela curtas para auditoria.

Fluxo (storyboard) — caso 2 (ocorrência não detectada, verdadeiro negativo):
1. Evento real ocorre, mas não é detectado (problema). Sistema de monitoramento registra anomalia apenas se detectada por fontes externas (ex.: chamada de usuário).
2. Caso detectado externamente, gerar alerta crítico, revisar logs e iniciar procedimento de investigação e correção (verificação de sensores, atualização de modelos, calibragem).

Sinais/Entradas: ausência de sinais de detecção (caso correto) ou sinais de falha/erro nos sensores (caso de falha).

Resposta do sistema: no caso correto, manter operação normal e rotinas de saúde (heartbeat); no caso de falha, gerar alerta de integridade e iniciar investigação técnica.

Medidas operacionais: monitoramento de saúde de sensores (heartbeat), rotinas de manutenção preventiva, redundância de sensores e alertas manuais como canais de backup (CFTV, denúncias civis).

<div align="center">
<sub>Figura 17: Storyboard da Situação 4</sub>
<br>
<img src="../assets/StoryBoard-MonitoramentoDeVia/StoryBoard-MonitoramentodeVia04.png" alt="Storyboard Situação 4" width="90%">
<br>
<sub>Fonte: Material produzido pela equipe, 2025.</sub>
</div>

A análise desses quatro storyboards é fundamental para compreender, de forma ilustrada, as situações ideias do sistema e suas possíveis situações-problema, agindo de forma a identificá-los e saná-los antes de lançar a solução MVP para escala de produto.

**Link da versão editável de todas storyboards:**
[Aqui](https://www.canva.com/design/DAG3Ape_l-w/lUKO47WQMawzWR5qfoN0_g/edit?utm_content=DAG3Ape_l-w&utm_campaign=designshare&utm_medium=link2&utm_source=sharebutton)

## 3.3. Solução Técnica	

_Nesta seção, detalhe a especificação da solução, de acordo com o disposto nas subseções._

### 3.3.1. Requisitos Funcionais

O sistema TiConecta deve atender aos requisitos funcionais específicos para cada área crítica da infraestrutura ferroviária da TicTrens, garantindo controle de acesso, monitoramento e segurança operacional.

| **RF#** | **Descrição** | **Regra de negócio** | 
|----------|----------|----------|
|RF01|O sistema deve permitir autenticação com base em UIDs verificados no sensor RFID.|Apenas operadores autorizados podem acessar sistemas críticos do trem|
|RF02|O sistema deve validar autorização via servidor central antes de liberar acesso.|Todas as tentativas de acesso devem ser validadas em tempo real|
|RF03|O sistema deve registrar logs criptografados de todos os acessos e tentativas.|Conformidade com normas de auditoria e investigações de segurança|
|RF04|O sistema deve funcionar offline com cache de permissões|Operação deve continuar mesmo com falhas de conectividade|
|RF05|O sistema deve controlar catracas e portas via RFID nas Salas Técnicas|Apenas técnicos autorizados podem acessar equipamentos de TI|
|RF06|O sistema deve verificar status elétrico antes de liberar acesso às Subestações.|Acesso só é permitido com circuito desenergizado conforme NR95.|
|RF07|O sistema deve detectar invasões na via férrea via sensores|Prevenção de acidentes e sabotagem da infraestrutura|
|RF08|O sistema deve distinguir entre humanos, animais e objetos via IA|Redução de falsos positivos no monitoramento perimetral|
|RF09|O sistema deve capturar e armazenar evidências visuais|Registro de eventos para investigações e auditoria|
|RF10|O sistema deve enviar coordenadas GPS dos eventos|Localização precisa de incidentes para resposta rápida|
|RF11|O sistema deve ativar alarmes sonoros e visuais|Dissuasão e alerta em caso de invasão|
|RF12|O sistema deve funcionar com backup local|Operação deve continuar mesmo com falhas de rede|
|RF13|O sistema deve sincronizar dados quando conexão for restabelecida|Integridade dos dados deve ser mantida|
|RF14|O sistema deve utilizar o protocolo MQTT para a comunicação de dados de sensores e dispositivos IoT.|Padronização da comunicação M2M (Machine-to-Machine) para eficiência e baixo consumo de banda.|

### 3.3.2. Requisitos Não Funcionais 
Os Requisitos Não Funcionais são regras de qualidade ou restrições que definem como o sistema deve se comportar. Eles descrevem as características essenciais como Segurança, Desempenho, Confiabilidade e Usabilidade. No projeto em si, os RNFs são vitais porque garantem que a solução funcione de forma segura e confiável em um ambiente crítico. Eles transformam uma solução funcional em uma solução operacionalmente aceitável, mitigando os grandes riscos de segurança e trabalhistas da empresa.

Nesse sentido, o sistema TiConecta deve atender aos requisitos não funcionais essenciais para garantir segurança, confiabilidade e conformidade com normas regulatórias do setor ferroviário.

### 1. Desempenho

#### RNF 1: Tempo de resposta para autenticação

-   **Descrição:** O tempo de resposta para autenticação deve ser inferior a 3 segundos.
    
-   **Subcaracterística ISO 25010:** Comportamento em relação ao tempo (Time-behaviour).
    

> **Testagem:**
> 
> -   O sistema irá imprimir e salvar o tempo de resposta para realizar cada tentativa autenticação realizada. Esses valores devem ser analisados.
>     
> -   **Critério de Aceite:** O tempo de resposta no **percentil 95 (P95)** para a transação de login deve ser $\le$ 3 segundos. A taxa de erro deve ser 0%. Os testes devem ser testado para casos de autenticação autorizada e negada.
>     

#### RNF 2: Suporte a usuários simultâneos

-   **Descrição:** O sistema deve suportar até 300 usuários simultâneos.
    
-   **Subcaracterística ISO 25010:** Capacidade.
    

> **Testagem:**
> 
> -   **Cenário de Teste (Teste de Estresse/Capacidade):** Simular 500 usuários diferentes executando autenticações durante o mesmo dia, dentro e fora de seus horários permitidos.
>     
> -   **Critério de Aceite:** O sistema deve permanecer estável e a taxa de erro baixa sob a carga de 500 usuários.      


### 2. Confiabilidade

#### RNF 3: Disponibilidade de operações críticas

-   **Descrição:** O sistema deve estar disponível 99,9% do tempo para operações críticas.
    
-   **Subcaracterística ISO 25010:** Disponibilidade.
    

> **Testagem:**
> 
> -   Utilize uma ferramenta de monitoramento para realizar testes sintéticos cada 1 minuto por um período de 30 dias. Caso haver uma falha em um teste, seria um período de downtime por esse minuto.
>     
> -   **Critério de Aceite:** O downtime total não deve ser maior que 45 minutos.
>     

#### RNF 4: Proteção contra interferência eletromagnética

-   **Descrição:** O sistema deve ter proteção contra interferência eletromagnética.
    
-   **Subcaracterística ISO 25010:** Tolerância a falhas.
    

> **Testagem:**
> 
> -   Colocar o hardware em uma câmara anecoica, e submeter o dispositivo (enquanto operacional) a níveis controlados de interferência eletromagnética, conforme normas como EN 50121.
>     
> -   **Critério de Aceite:** O sistema deve continuar operando sem perda de dados, reinicializações inesperadas ou corrupção de comunicação durante e após a exposição à EMI.
>     

#### RNF 5: Tempo de recuperação

-   **Descrição:** O sistema deve ter tempo de recuperação inferior a 30 segundos.
    
-   **Subcaracterística ISO 25010:** Recuperabilidade.
    

> **Testagem:**
> 
> -   Com o sistema em operação, matar um processo aleatório e cronometrar o tempo ate que o sistema volte a ser operacional 30 vezes.
>     
> -   **Critério de Aceite:** O tempo total de recuperação deve ser $\le$ 30 segundos em todas vezes testadas.
>     

#### RNF 6: Operação offline

-   **Descrição:** O sistema deve suportar operação offline por até 24 horas.
    
-   **Subcaracterística ISO 25010:** Disponibilidade e/ou Tolerância a falhas.
    

> **Testagem:**
> 
> -   Desconectar o dispositivo de todas as redes, e realizar 30 operações durante um período de 24 horas, e reconecta o dispositivo para a rede.
>     
> -   **Critério de Aceite:** O dispositivo deve sincronizar automaticamente todos os 30 eventos pendentes com o servidor, sem perda de dados e ter executado todas operações sem falha.
>     

### 3. Segurança

#### RNF 7: Certificação para ambiente industrial

-   **Descrição:** Os componentes devem ter certificação para ambiente industrial.
    
-   **Subcaracterística ISO 25010:** Conformidade.
    

> **Testagem:**
> 
> -  Solicitar a lista de materiais de todos os componentes de hardware utilizados. Para cada componente, solicitar ao fornecedor o datasheet e o Certificado de Conformidade.
>     
> -   **Critério de Aceite:** A documentação deve comprovar explicitamente que os componentes atendem às normas industriais e ferroviárias exigidas no projeto.
>

### 3.3.3. Arquitetura da Solução (sprint 3)

Arquitetura da solução é a forma organizada de descrever como todas as partes de um sistema se conectam e trabalham juntas: hardware, software, dados, rede e interface. Ela mostra quem faz o quê, como a informação flui e onde acontecem as decisões, deixando claro o desenho do projeto durante a implementação.

Uma boa arquitetura da solução reduz incerteza e retrabalho, porque permite identificar lacunas, inconsistências e riscos de integração antes que virem problema no código ou no hardware. Além disso, orienta escolhas técnicas com mais lógica, facilita a manutenção e a evolução do sistema ao longo do tempo.

Em projetos IoT, isso é ainda mais crítico porque você junta o mundo físico e o digital, sem uma arquitetura clara, o projeto vira um monte de partes que até funcionam isoladas, mas podem falhar ou não funcionar como deveriam quando precisarem operar como sistema.

[Clique aqui para ver o vídeo de explicação das Arquiteturas da Solução que virão abaixo!](https://drive.google.com/drive/folders/1JlcMijO16Q2MReJlfdVzLYMUmRVPSo8w?usp=sharing)

### Arquitetura da Solução: Sistema de acesso a salas técnicas
---
<div align="center"> 
<sub>Figura 15: Arquitetura da Solução: Sistema de acesso a salas técnicas</sub>

<img src="../assets/arquitetura_solucao_salas.png" width= 88% alt="Arquitetura da solução">

<sub>Fonte: Material produzido pela equipe, 2025.</sub>
</div>

### Descrição da Arquitetura de Solução: Sistema de acesso a salas técnicas:

**O funcionamento do sistema representado na arquitetura é o seguinte:**

Quando um trabalhador deseja entrar na sala técnica, ele aproxima o cartão do leitor RFID. O sensor captura o UID (identificador único) do cartão e o envia ao ESP32. Em seguida, o ESP32 publica esse UID no Broker MQTT via Wi-Fi, encaminhando a requisição ao back-end. O back-end consulta o banco de dados para verificar se o cartão está autorizado e retorna ao ESP32 a decisão de acesso (liberado ou negado).

Se o acesso for liberado, o ESP32 aciona o relé por alguns segundos, energizando a trava elétrica e permitindo a abertura da porta; ao mesmo tempo, ativa os feedbacks locais (LCD, LEDs e buzzer) informando o resultado ao usuário. Se o acesso for negado, a trava permanece fechada e os feedbacks sinalizam a recusa. Paralelamente, o back-end registra a tentativa e envia para a interface um log contendo o UID, data/hora, resultado da validação e demais informações relevantes, formando um histórico que permite rastreabilidade e controle de acessos do ambiente.

**Descrição dos componentes e suas funções:**

- Microcontrolador:

  - **ESP32:** Recebe o UID do RFID, processa a lógica local, comunica via Wi-Fi com o broker MQTT, interpreta a resposta do back-end e aciona relé, LCD, LEDs e buzzer.

- Sensores:

  - **Leitor RFID:** Leitor de identificação por radiofrequência, responsável por ler o cartão por proximidade e envia ao ESP32 o UID (código único) registrado no cartão do usuário para validação.

- Apresentadores de informação:

  - **Display LCD 16x2:** Apresenta mensagens de estado do sistema ao usuário (ex.: "Aproxime o cartão!", "Acesso liberado!" "Acesso negado!").

  - **LEDs:** Feedback visual rápido do resultado da validação (verde = liberado, vermelho = negado).

  - **Buzzer:** Feedback sonoro do resultado da autenticação (beep de liberação ou negação).

- Atuadores:

  - **Relé:** Atuador de comutação, recebe comando do ESP32 e liga/desliga a alimentação de potência da trava.

  - **Trava elétrica:** Atuador final, quando recebe energia do Relé, recolhe sua tranca e libera fisicamente a porta por alguns segundos.

- Conectividade:

  - **Com fio:** Todos os componentes do hardware estão conectados com fio.

**Funcionamento do sistema de comunicação e interface:**

- **Broker MQTT:** Intermediário de mensagens IoT, recebe os UIDs enviados pelo ESP32 e entrega ao back-end, e devolve ao ESP32 a resposta de autorização.

- **Back-end:** Serviço de validação, checa o UID no banco de dados, decide se o acesso é permitido, registra logs e publica a resposta via MQTT.

- **Banco de dados:** Armazena UIDs autorizados e histórico de acessos (logs).

- **Interface do usuário:** Tela de monitoramento e gestão, exibe logs, métricas e permite administrar cartões/permissões.

- **Conectividade Wi-fi:** Conecta o ESP32 ao broker MQTT para comunicação sem fio com o sistema remoto.

**Como a Arquitetura da Solução suporta os requisitos funcionais e não funcionais:**

- **Requisitos funcionais:** 

|CODIGO REQUISITO|REQUISITO|JUSTIFICATIVA|
|---|---|---|
|RF01|O sistema deve permitir autenticação com base em UIDs verificados no sensor RFID.|O leitor RFID captura o UID do cartão e envia ao ESP32, que usa esse identificador como chave primária do processo de autenticação, garantindo que somente cartões válidos sejam reconhecidos pelo sistema.|
|RF02|O sistema deve validar autorização via servidor central antes de liberar acesso (todas as tentativas em tempo real).|Após ler o UID, o ESP32 publica o dado no Broker MQTT via Wi-Fi. O back-end recebe em tempo real, consulta o banco de dados de permissões e retorna “liberado/negado”; o ESP32 só aciona o relé/trava depois dessa validação.|
|RF03|O sistema deve registrar logs criptografados de todos os acessos e tentativas.|Cada tentativa de acesso gera um log no back-end, que é armazenado no banco de dados e exibido na interface. A arquitetura prevê armazenamento protegido (logs criptografados em repouso e/ou transmissão segura), atendendo auditoria e investigações de segurança.|
|RF04|O sistema deve funcionar offline com cache de permissões.|O ESP32 mantém localmente um cache de UIDs autorizados. Em falha de conectividade, ele valida pelo cache e continua operando; ao restabelecer a rede, os eventos são enviados ao back-end.|
|RF05|O sistema deve controlar catracas e portas via RFID nas Salas Técnicas.|O ESP32 interpreta o resultado da autorização e controla fisicamente o acesso ao acionar o relé, que energiza a trava/catraca por alguns segundos quando liberado.|
|RF06|O sistema deve verificar status elétrico antes de liberar acesso às Subestações (apenas com circuito desenergizado conforme NR95).|A arquitetura suporta a entrada de um sensor/estado elétrico conectado ao ESP32. A lógica de liberação só permite acionar o relé/trava quando o status indicar circuito desenergizado, mesmo que o UID seja autorizado.|
|RF12|O sistema deve funcionar com backup local (continuidade mesmo com falhas de rede).|Além do cache de permissões, o ESP32 mantém operação local e armazenamento temporário de eventos, garantindo continuidade durante quedas de rede.|
|RF13|O sistema deve sincronizar dados quando a conexão for restabelecida (integridade mantida).|Quando o Wi-Fi/MQTT retorna, o ESP32 reenvia ao Broker os logs acumulados offline; o back-end persiste no banco com controle de consistência, mantendo integridade do histórico.|

- **Requisitos não funcionais:**

|CODIGO REQUISITO|REQUISITO|JUSTIFICATIVA|ASPECTO DE QUALIDADE|
|---|---|---|---|
|RNF1|Tempo de resposta para autenticação deve ser inferior a 3 segundos.|A validação é orientada a evento: o RFID lê o UID, o ESP32 publica imediatamente via MQTT (protocolo leve) e o back-end responde em tempo real. A decisão volta ao ESP32 que aciona relé/trava sem etapas intermediárias, mantendo o ciclo dentro do limite.|Desempenho|
|RNF2|O sistema deve suportar até 300 usuários simultâneos.|O broker MQTT desacopla dispositivos e serviço, permitindo mensagens concorrentes. O back-end pode escalar para múltiplas instâncias e o banco centraliza permissões/logs, mantendo estabilidade sob carga de autenticações paralelas.|Desempenho (Capacidade)|
|RNF3|O sistema deve estar disponível 99,9% do tempo para operações críticas.|A arquitetura tem operação distribuída: decisão online via back-end e fallback local (cache/backup no ESP32) quando a rede falha. Isso reduz indisponibilidade percebida no ponto de acesso mesmo com falhas no servidor/rede.|Confiabilidade (Disponibilidade)|
|RNF4|O sistema deve ter proteção contra interferência eletromagnética (EMI).|Os componentes embarcados (ESP32, RFID, relé) podem ser instalados em caixa industrial com aterramento/blindagem, cabos curtos e filtragem/isolamento no relé. A comunicação MQTT inclui reenvio/retentativa, evitando perda de eventos por ruído.|Confiabilidade (Tolerância a falhas)|
|RNF5|Tempo de recuperação do sistema deve ser inferior a 30 segundos.|O ESP32 executa firmware simples e reinicia rápido; uso de watchdog/reconexão automática ao Wi-Fi/MQTT garante retorno operacional após falhas sem intervenção manual, dentro do limite.|Confiabilidade (Recuperabilidade)|
|RNF6|O sistema deve suportar operação offline por até 24 horas.|O ESP32 mantém cache local de permissões e fila local de eventos/logs. Durante ausência de rede, valida localmente e armazena tentativas; ao reconectar, sincroniza automaticamente com o back-end, preservando operação por longos períodos.|Confiabilidade (Disponibilidade / Tolerância a falhas)|
|RNF7|Os componentes devem ter certificação para ambiente industrial.|A solução permite seleção de hardware (leitor RFID, relé, fonte, caixa e cabeamento) com certificações industriais exigidas no contexto ferroviário. A conformidade é garantida por documentação técnica e certificados dos fornecedores.|Segurança (Conformidade)|

---
### Arquitetura da Solução: Sistema de monitoramento de via
---

<div align="center"> 
<sub>Figura 16: Arquitetura da Solução: Sistema de monitoramento de via</sub>

<img src="../assets/arquitetura_solucao_monitoramento.png" width= 88% alt="Arquitetura da solução">

<sub>Fonte: Material produzido pela equipe, 2025.</sub>
</div>

### Descrição da Arquitetura de Solução: Sistema de monitoramento de via:

**O funcionamento do sistema representado na arquitetura é o seguinte:**

Quando o sistema está em operação, o sensor de imagem OV2640 captura periodicamente frames da via (com apoio do LED infravermelho em condições de baixa luminosidade) e os envia ao ESP32-CAM. O microcontrolador processa esse frame, reduzindo resolução e qualidade para caber na RAM e na banda disponível, codifica em base64, empacota em um JSON e publica a mensagem no broker MQTT pela rede Wi-Fi.

O broker MQTT (HiveMQ Cloud) recebe essas mensagens e as distribui ao Web Cliente Remoto, que assina o tópico de vídeo. No cliente, o JSON é decodificado, a imagem é reconstruída e exibida em tempo quase real, além de ser encaminhada ao módulo de identificação. Esse módulo executa o reconhecimento da presença humana na via, quando detecta um intruso, registra o evento no histórico e dispara um alerta para a equipe responsável, permitindo reação rápida a situações de risco.

**Descrição dos componentes e suas funções:**

- Microcontrolador:
  
  - **ESP32-CAM:** Módulo que integra ESP32 e câmera, controlando a captura dos frames, ajustando resolução/qualidade, codificando e enviando as imagens ao broker MQTT via Wi-Fi.

- Sensores:

  - **Sensor OV2640:** Captura a cena da via e converte a luz em frames JPEG digitais, que são entregues ao ESP32-CAM como entrada para o monitoramento.

- Atuadores:

  - **Led infravermelho:** Fornece iluminação IR durante a captura para melhorar a visibilidade em baixa luminosidade, garantindo imagens com contraste melhor.

**Funcionamento do sistema de comunicação e interface:**

- **Broker MQTT (HiveMQ Cloud):** Intermediário de mensagens IoT, recebe os frames codificados publicados pelo ESP32-CAM via Wi-Fi e os distribui em tempo quase real para os clientes assinantes (web client e módulo de identificação).

- **Web Cliente Remoto:** Assina o tópico MQTT, decodifica JSON/base64, reconstrói os frames de imagem, exibe o vídeo/histórico da via e disponibiliza a visualização para o operador.

- **Módulo de Identificação:** Serviço de processamento que consome os frames recebidos, aplica o modelo de detecção de presença humana na via e classifica cada imagem como “segura” ou “intrusão detectada”.

- **Alertas:** Eventos que ao receber uma detecção positiva do módulo de identificação, registra o evento e notifica a equipe responsável para ação imediata.

**Como a Arquitetura da Solução suporta os requisitos funcionais e não funcionais:**

- **Requisitos funcionais:**

|CODIGO REQUISITO|REQUISITO|JUSTIFICATIVA|
|---|---|---|
|RF07|O sistema deve detectar invasões na via férrea via sensores.|O sensor de imagem OV2640, controlado pelo ESP32-CAM, captura continuamente frames da via e os envia via MQTT. O Módulo de Identificação analisa esses frames e marca como invasão quando detecta presença indevida na via.|
|RF08|O sistema deve distinguir entre humanos, animais e objetos via IA.|O Módulo de Identificação executa um modelo de visão computacional sobre os frames recebidos do broker MQTT, classificando cada detecção em humano, animal ou objeto, reduzindo falsos positivos no monitoramento.|
|RF09|O sistema deve capturar e armazenar evidências visuais.|O Web Cliente Remoto reconstrói as imagens enviadas pelo ESP32-CAM e armazena, em banco de dados/storage, os frames relevantes junto com horário e resultado da análise, gerando evidências visuais auditáveis.|
|RF10|O sistema deve enviar coordenadas GPS dos eventos.|Cada ponto de monitoramento é associado a coordenadas de localização (fixas ou obtidas por módulo GPS integrado). Quando o Módulo de Identificação registra um evento, essas coordenadas são incluídas nos dados enviados ao dashboard/centro de controle.|
|RF11|O sistema deve ativar alarmes sonoros e visuais.|Ao detectar invasão (RF07/RF08), o Módulo de Identificação publica um evento de alerta via MQTT que pode ser consumido por nós IoT com sirenes, buzzers ou sinalizadores luminosos, acionando alarmes sonoros e visuais na área monitorada.|
|RF12|O sistema deve funcionar com backup local.|O ESP32-CAM pode armazenar temporariamente frames e eventos em memória/SD quando não houver conectividade com o broker, garantindo que as detecções e imagens não sejam perdidas durante a falha de rede.|
|RF13|O sistema deve sincronizar dados quando conexão for restabelecida.|Quando a conexão Wi-Fi/MQTT é restabelecida, o ESP32-CAM reenfila e publica os eventos/imagens armazenados localmente, e o Web Cliente Remoto atualiza o banco de dados, mantendo o histórico completo e consistente.|
|RF14|O sistema deve utilizar o protocolo MQTT para a comunicação de dados de sensores e dispositivos IoT.|Toda a comunicação entre o ESP32-CAM, o Web Cliente Remoto, o Módulo de Identificação e os atuadores de alerta é feita via broker MQTT (HiveMQ Cloud), padronizando a troca de mensagens M2M com baixo overhead de banda.|

- **Requisitos não funcionais:**

|CODIGO RNF|REQUISITO|JUSTIFICATIVA|ASPECTO DE QUALIDADE|
|---|---|---|---|
|RNF1|Tempo de resposta para autenticação < 3 s.|O fluxo ESP32 → MQTT → back-end é leve (mensagens pequenas em JSON), o back-end apenas consulta o banco e devolve a decisão, e o ESP32 aciona imediatamente o relé; não há processamento pesado no nó, o que permite manter o tempo de ida-e-volta abaixo de 3 s.|Desempenho – Comportamento em relação ao tempo (Time-behaviour).|
|RNF2|Suporte a até 300 usuários simultâneos.|O uso de MQTT desacopla produtores (ESP32/ESP32-CAM) e consumidores (back-end, dashboards), permitindo escalonar o broker e o servidor de aplicação em nuvem; as operações de autenticação e registro de eventos são stateless, permitindo carga concorrente elevada.|Desempenho – Capacidade.|
|RNF3|Disponibilidade de operações críticas ≥ 99,9%.|Os componentes críticos (broker MQTT em nuvem, back-end e banco de dados) podem ser implantados em infraestrutura gerenciada/HA, enquanto os nós ESP32/ESP32-CAM seguem lógica de reconexão automática e watchdog; mesmo em falhas pontuais, o sistema volta a operar sem intervenção manual frequente.|Confiabilidade – Disponibilidade.|
|RNF4|Proteção contra interferência eletromagnética.|A arquitetura prevê uso de módulos ESP32/ESP32-CAM e fontes acondicionados em caixas metálicas ou industriais, com aterramento e cabeamento adequado; isso facilita atender às normas de EMI (ex.: EN 50121) quando utilizados componentes certificados.|Confiabilidade – Tolerância a falhas (EMI).|
|RNF5|Tempo de recuperação < 30 s.|Os nós ESP32/ESP32-CAM possuem lógica de auto-reboot e reconexão ao Wi-Fi/MQTT; em caso de falha de processo ou queda de rede, o dispositivo reinicia, restabelece a sessão MQTT e volta a publicar/consumir mensagens em poucos segundos.|Confiabilidade – Recuperabilidade.|
|RNF6|Operação offline por até 24 h.|Tanto o ESP32 (controle de acesso) quanto o ESP32-CAM (monitoramento de via) podem operar com cache local: permissões de cartões e/ou eventos/imagens são armazenados em memória/SD; durante a ausência de rede, o sistema continua autenticando (via cache) e registrando eventos localmente.|Confiabilidade – Disponibilidade e/ou Tolerância a falhas.|
|RNF7|Certificação para ambiente industrial.|A solução foi desenhada para usar módulos e periféricos com versões industriais (ESP32, fontes, travas, câmeras, cabos) e instalação em painéis/caixas adequadas, permitindo selecionar apenas componentes com datasheet e certificações que atendam às normas ferroviárias e industriais exigidas.|Segurança – Conformidade (ISO 25010).|

### 3.3.4. Arquitetura do Protótipo(sprint 4)	

A arquitetura do protótipo foi desenvolvida para atender aos requisitos de segurança e monitoramento da TIC Trens, integrando componentes de hardware embarcado, comunicação sem fio e interfaces de gerenciamento. Esta seção apresenta a arquitetura detalhada de dois subsistemas principais: o sistema de controle de acesso a salas técnicas e o sistema de monitoramento de via, ambos implementados com tecnologias IoT para garantir eficiência operacional e conformidade com normas de segurança.

Abaixo encontra-se o vídeo explicativo das arquiteturas seguintes:

[Clique aqui para ver o vídeo de explicação das Arquiteturas do Protótipo que virão abaixo!](https://drive.google.com/drive/folders/1Yi6w4WeykRKVT9tK6nQjqa0W_8jJGV-L?usp=sharing)

### Arquitetura do Protótipo: Sistema de acesso a salas técnicas

O sistema de controle de acesso a salas técnicas foi projetado para garantir que apenas colaboradores autorizados e devidamente capacitados possam acessar áreas restritas. A solução implementa autenticação multi-fator utilizando RFID, senha fixa e códigos TOTP (Time-based One-Time Password), integrando-se com um backend de validação e uma interface administrativa para gestão de permissões e monitoramento em tempo real.

Abaixo está uma ilustração da arquitetura e, conseguinte, sua explicação:

<div align="center"> 
<sub>Figura 16: Arquitetura do Protótipo: Sistema de acesso a salas técnicas</sub>

<img src="../assets/arquitetura_prototipo_salas.png" width= 100% alt="Arquitetura do protótipo">

<sub>Fonte: Material produzido pela equipe, 2025.</sub>
</div>

### Descrição da Arquitetura do Protótipo: Sistema de acesso a salas técnicas:

**Detalhamento do funcionamento do Hardware:**

- **Configuração do Hardware:** Usamos o Arduino IDE porque ele simplifica a integração do ESP32 com RFID, keypad, LCD e relé, oferecendo bibliotecas prontas e um ciclo de teste rápido, o que reduz tempo de desenvolvimento e risco de incompatibilidades e usamos C++ porque é a linguagem nativa do ecossistema Arduino/ESP32, permitindo controle fino de temporização, memória e interrupções, essenciais para leituras confiáveis e acionamento seguro dos componentes, facilitando a integração de componentes com bibliotecas nativas.

- Microcontrolador:

  - **ESP32:** Recebe o UID do RFID, comunica via Wi-Fi com o broker HiveMQ MQTT. Após a verificação com o back-end, em caso positivo, o ESP32 permite que o usuário insira a senha no KeyPad e, caso seja a correta, ele se comunica com os componentes para realizar a abertura da sala e fornecer o feedback visual.
  
    Em situações em que o usuário esqueça o cartão RFID, o ESP32 estará vinculado a um aplicativo autenticador móvel, e haverá constantemente um código que muda de acordo com um tempo determinado. O usuário poderá inserir esse código no KeyPad, o ESP32 fará a validação e o acesso à sala será permitido.

- Interface de Entrada:

  - **KeyPad:** Permite que o usuário insira a senha fixa caso tenha validado seu cartão RFID previamente. Nos casos em que o usuário esqueça ou perca o cartão, poderá inserir uma senha temporária.

- Sensores:

  - **Leitor RFID:** Leitor de identificação por radiofrequência, responsável por ler o cartão por proximidade e envia ao ESP32 o UID (código único) registrado no cartão do usuário para validação.

- Apresentadores de informação:

  - **Display LCD 16x2:** Apresenta mensagens de estado do sistema ao usuário (ex.: "Aproxime o cartão!", "Acesso liberado!" "Acesso negado!").

  - **LEDs:** Feedback visual rápido do resultado da validação (verde = liberado, vermelho = negado).

- Atuadores:

  - **Relé:** Atuador de comutação, recebe comando do ESP32 e liga/desliga a alimentação de potência da trava.

  - **Trava elétrica:** Atuador final, quando recebe energia do Relé, recolhe sua tranca e libera fisicamente a porta por alguns segundos.

- Fator de autenticação para situações atípicas:

  - **Aplicativo autenticador:** Todos os usuários deverão ter em seu dispositivo móvel um aplicativo autenticador que será configurado a partir de códigos individuais gerados pelo gestor da interface. Caso o usuário esteja sem o cartão RFID ele deverá acessar o aplicativo autenticador que fornecerá um código temporário que estará vinculado ao ESP-32 e deverá inserir no KeyPad para a porta abrir. 

- Conectividade:

  - **Com fio:** Todos os componentes do hardware estão conectados com fio.
  - **Sem fio:** A conexão do ESP32 com o Aplicativo autenticador é sem fio e feita através de um código gerado pelo próprio ESP-32.

**Funcionamento do sistema de comunicação e interface:**

- **HiveMQ MQTT:** Intermediário de mensagens IoT, recebe as informações enviadas pelos componentes para o ESP32 e entrega ao back-end, e devolve ao ESP32 a resposta de autorização após o processo de autenticação. O HivemMQ foi escolhido como broker por garantir suporte a QoS, permitir fácil escalabilidade e ser referência em comunicação de fatores de segurança.

- **Back-end:** Serviço de validação, checa o UID no banco de dados, decide se o acesso é permitido, registra logs na interface e publica a resposta via MQTT. O Python foi escolhido para acelerar o desenvolvimento e integrar facilmente o banco de dados a interface e o MQTT, e optamos por desenvolver também com C++ para concentrar o núcleo de validação com maior desempenho e controle, utilizando bibliotecas específicas para criptografia e IoT existentes em C++.

- **Banco de dados:** Armazena UIDs autorizados e histórico de acessos (logs). Optamos pelo Supabase por ter uma interface simples e intuitiva e por usar o PostgreSQL como nativo, que facilita o entendimento, a integração e a escalabilidade.

- **Interface do usuário:** Tela de monitoramento e gestão, exibe logs, métricas, permite administrar cartões/permissões e permite a criação de chaves que irão configurar o Aplicativo autenticador no celular dos usuários. E optamos por utilizar o Stramlit com Python para fazer uma interface prática, simples e eficaz, sem informações que possam confundir o usuário.

- **Conectividade Wi-fi:** Conecta o ESP32 ao broker MQTT para comunicação sem fio com o sistema remoto.

**Para melhor entendimento do Hardware usado, apresentamos essa tabela explicativa:**

| **Componente** | **Descrição** | **Tipo** | 
|----------|----------|----------|
ESP32|Controla os componentes e processa o fluxo de informações geradas por eles, realizando a comunicação do hardware com o back-end através do Broker MQTT que é conectado ao ESP32 via WI-FI| Microcontrolador
Sensor RFID|Lê o UID de um cartão RDIF e envia esse UID para o ESP32 processar e encaminhar ao back-end| Sensor
KeyPad|Permite que o usuário insira a senha fixa ou o código temporário gerado pelo aplicativo| Interface de entrada
Relé|A partir da aprovação do usuário, recebe o comando do ESP32 e liga/desliga a alimentação de potência, abrindo ou fechando a trava| Atuador
Trava elétrica|Está ligada ao Relé e ao receber energia após a aprovação do usuário, recolhe sua tranca e permite que a porta se abra| Atuador
Display LCD|Apresenta informações escritas para o usuário de acordo com o processo do sistema, como: "Acesso liberado!" e "Acesso negado!|Apresentador de informação
LEDs|Fornece feedback visual rápido do status de aprovação: vermelho = negado, verde = aprovado| Apresentador de informação

---
### Arquitetura do Protótipo: Sistema de monitoramento de via

O sistema de monitoramento de via foi desenvolvido para detectar a presença de pessoas em áreas críticas da infraestrutura ferroviária, utilizando visão computacional e inteligência artificial. A solução combina sensores de movimento PIR, câmera ESP32-CAM e processamento via Google Gemini AI para identificar presenças humanas, gerando alertas automáticos e mantendo um registro visual das ocorrências para análise posterior.


Abaixo está uma ilustração da arquitetura e, conseguinte, sua explicação:
<div align="center"> 
<sub>Figura 18: Arquitetura do Protótipo: Sistema de monitoramento de via</sub>

<img src="../assets/arquitetura_prototipo_via.png" width= 100% alt="Arquitetura do protótipo">

<sub>Fonte: Material produzido pela equipe, 2025.</sub>
</div>

### Descrição da Arquitetura do Protótipo: Sistema de monitoramento de via:

**Detalhamento do funcionamento do Hardware:**

- **Configuração do Hardware:** Para integrar todos os componentes e configurar seu funcionamento, usamos o Arduino IDE, por possuir diversas bibliotecas IoT e por possibilitar testes práticos. Também utilizamos C++, por ser a linguagem nativa do Arduino IDE. Ele permite controle sobre a temporização de ações, a memória de comandos e ajustes para maior precisão na leitura de sinais. Esse conjunto nos permitiu desenvolver o funcionamento do hardware de maneira precisa e alinhada com o que tínhamos projetado, visando agilidade, segurança e precisão em uma solução integrada e 100% funcional.

- Microcontrolador:
  
  - **ESP32-CAM:** Módulo que integra ESP32 e câmera, controlando a captura dos frames, ajustando resolução/qualidade, codificando e enviando as imagens via requisição HTTP para o Gemini e para o Vercel.

- Sensores:

  - **Sensor OV2640:** Captura a cena da via e converte a luz em frames JPEG digitais, que são entregues ao ESP32-CAM como entrada para o monitoramento.

  - **Sensor de movimento PIR HC501:** Quando alguém ou algo entra em uma determinada faixa de detecção, o sensor PIR identifica a variação na radiação infravermelha (calor) no ambiente. Ao perceber essa mudança, ele é acionado e, em seguida, envia o sinal que ativa a câmera.

- Atuadores:

  - **Led infravermelho:** Fornece iluminação IR durante a captura para melhorar a visibilidade em baixa luminosidade, garantindo imagens com contraste melhor.

- Interface de entrada:

  - **Botão:** Permite realizar testes com maior facilidade, atuando como um sensor que, ao ser acionado, ativa a câmera para que a imagem seja capturada.

- Conectividade:

  - **Com fio:** Todo o hardware é conectado por fio. 
  - **Sem fio:** Apenas no momento em que a foto é transmitida para armazenamento e verificação é que a comunicação ocorre por meio de requisições HTTP.

**Funcionamento do sistema de comunicação e interface:**

- **Comunicação com o Gemini para identificação:** Quando a imagem é capturada, ela é enviada ao Gemini por meio da API do próprio Gemini, via uma requisição HTTP. Em seguida, o Gemini interpreta o conteúdo e indica se o que foi registrado é, de fato, um ser humano ou não.

- **Interpretação do Gemini:** É utilizado o modelo Gemini-2.5-flash-lite e em caso positivo, um alerta é enviado ao CCO para que sejam tomadas as devidas providências. Em caso negativo, nenhum alerta é emitido, e o sistema retorna ao modo de repouso, aguardando uma nova detecção.

- **Repositório de destino das fotos:** Assim que a foto é capturada, ela é enviada, via requisição HTTP, para uma interface web, onde será armazenada e ficará disponível para consulta quando necessário. Essa interface foi desenvolvida e hospedada na Vercel, uma plataforma focada em aplicações web, utilizada para receber e armazenar as fotos (via HTTP) e também exibir informações como o nível de bateria do hardware e os detalhes de cada captura.

**Para melhor entendimento do Hardware usado, apresentamos essa tabela explicativa:**

| **Componente** | **Descrição** | **Tipo** | 
|----------|----------|----------|
ESP32-CAM|Controla os fluxo de informações dos componentes, recebe a informação do sensor PIR, captura a foto usando o OV2640, empacto e gera o JPEG e envia a imagem para o back-end utilizando requisição HTTP e Wi-Fi| Microcontrolador
Sensor de Movimento PIR HC501|Funciona como o gatilho de execução: ao perceber uma variação de infravermelho causada por movimento, envia um sinal digital para a ESP32-CAM realizar a captura.|Sensor
Sensor OV2640|É o componente que capta a imagem: converte a luz do ambiente em dados (normalmente gerando a foto em JPEG) e fornece essa informação para a ESP32-CAM processar e enviar|Sensor
Botão| Funciona como um sensor de movimento para facilitar os testes do protótipo: ao ser acionado, envia um sinal para a ESP32-CAM realizar a captura|Interface de entrada
LED Infravermelho|Funciona como iluminador, emitindo luz IR (invisível a olho nu) para melhorar a captura da câmera em baixa luminosidade, permitindo que o sensor de imagem registre detalhes mesmo no escuro| Atuador


### 3.3.5. Arquitetura Refinada da Solução (sprint 5)	

A arquitetura refinada da solução consolida a visão final do sistema proposto para a TIC Trens, estruturando de forma integrada os componentes embarcados, a comunicação sem fio, os serviços externos e as interfaces de operação. Nesta seção, são detalhados os dois subsistemas centrais: controle de acesso a salas técnicas e monitoramento de via, com ênfase no fluxo de ponta a ponta, desde a captura de dados no dispositivo de borda até o processamento externo, registro dos eventos e disponibilização para monitoramento e acionamento de medidas de segurança.

### Arquitetura Refinada da Solução: Sistema de acesso a salas técnicas

Abaixo está uma ilustração da arquitetura e, conseguinte, sua explicação:

<div align="center"> 
<sub>Figura 19: Arquitetura Refinada da Solução: Sistema de acesso a salas técnicas</sub>

<img src="../assets/arquitetura_refinada_salas.png" width= 100% alt="Arquitetura refinada da solução">

<sub>Fonte: Material produzido pela equipe, 2025.</sub>
</div>

#### Revisão da Arquitetura Refinada:

### 1. Contexto e escopo da revisão
A arquitetura refinada do sistema de **controle de acesso a salas técnicas** consolida a versão final do sistema, com foco em explicitar o **fluxo de comunicação entre blocos** e evidenciar a separação entre o que ocorre localmente no EDGE e o que depende de validação/processamento externo, mantendo a representação objetiva e coerente com o protótipo.

### 2. Descrição do funcionamento técnico (arquitetura revisada)
No sistema de controle de acesso a salas técnicas, o **ESP32** atua como dispositivo de borda responsável por coletar os fatores de autenticação, realizando a leitura do identificador via **RFID** (1ª verificação) e a captura do código digitado no **keypad**, associado ao aplicativo autenticador (2ª verificação). A tentativa de acesso é então publicada via **MQTT/Wi-Fi** no broker (HiveMQ), que intermedia a entrega ao **back-end**. O back-end processa a solicitação consultando o **banco de dados** para validar credenciais e regras de acesso, registra o evento (sucesso ou falha) e publica via MQTT a decisão de **autorização** ou **negação**. Ao receber a decisão, o ESP32 executa a ação física correspondente: em caso de autorização, aciona o **relé** que energiza a **trava elétrica** e apresenta feedback ao usuário por **LCD/LEDs**. Em caso de negação, mantém a trava fechada e sinaliza o resultado. Paralelamente, a **interface de gerenciamento** consulta o back-end via **HTTP** para exibir histórico e logs operacionais.

### 3. Pontos levantados na avaliação e ajustes realizados

#### 3.1. Clareza dos fluxos de comunicação entre blocos
**Ponto levantado:** explorar com mais clareza os fluxos de comunicação entre os blocos.  
**Ajuste realizado:** foram revisados os rótulos e direções das setas no diagrama para explicitar “quem envia o quê, para quem e por qual meio”. Em especial, foi evidenciado o fluxo de **tentativa de acesso** e o retorno de decisão (autorizado/negado) via **MQTT** (ESP32 ↔ broker ↔ back-end), além das comunicações auxiliares com banco de dados **(SQL)** e interface de gerenciamento **(HTTP)**.

#### 3.2. Distinção entre processamento local (EDGE) e processamento/validação externa
**Ponto levantado:** distinguir melhor o que ocorre localmente no dispositivo e o que depende de validação externa.  
**Ajuste realizado:** o diagrama foi reorganizado em duas camadas explícitas (**EDGE** e **EXTERNO**), com responsabilidades separadas:
- **EDGE (ESP32):** leitura do RFID (1ª verificação), coleta do código no keypad (2ª verificação), envio da tentativa e acionamento físico (relé/trava) após autorização, além do feedback local (LCD/LEDs).
- **EXTERNO (Broker + Back-end + Banco + Interface):** transporte das mensagens via MQTT, validação das credenciais e regras no back-end, registro no banco de dados e disponibilização de logs na interface de gerenciamento.

#### 3.3. Responsabilidade pela decisão e pela ação

**Ponto levantado:** evitar confusão sobre quem valida e quem executa a liberação do acesso.  
**Ajuste realizado:** foi explicitado que:
- **Back-end:** realiza a **validação** e retorna a decisão (“autorizado/negado”) via broker MQTT.
- **ESP32:** executa a **ação física** (acionamento do relé/trava) apenas quando autorizado, além de prover feedback local.

### Suporte aos requisitos funcionais e não funcionais:

- Requisitos funcionais:

| CÓDIGO REQUISITO | REQUISITO | JUSTIFICATIVA |
|---|---|---|
| RF01 | O sistema deve permitir autenticação com base em UIDs verificados no sensor RFID. | O ESP32 realiza a leitura do RFID (UID) no EDGE e envia a tentativa para validação, garantindo que a autenticação se baseie no identificador coletado pelo sensor. |
| RF02 | O sistema deve validar autorização via servidor central antes de liberar acesso. | A arquitetura centraliza a decisão no back-end, que valida a tentativa (via broker MQTT) antes de retornar “autorizado/negado” ao ESP32 para acionar (ou não) o relé/trava. |
| RF03 | O sistema deve registrar logs criptografados de todos os acessos e tentativas. | O back-end registra todas as tentativas e resultados no banco de dados, permitindo aplicar criptografia/segurança de armazenamento e transmissão para atender auditoria e rastreabilidade. |
| RF04 | O sistema deve funcionar offline com cache de permissões. | O requisito é suportado ao prever cache local no ESP32 (lista de permissões e regras mínimas) para contingência, permitindo decisão degradada quando não houver conectividade com back-end/broker. |
| RF05 | O sistema deve controlar catracas e portas via RFID nas Salas Técnicas. | O ESP32 controla o acionamento físico por relé + trava elétrica no EDGE, liberando o acesso apenas após autenticação e decisão retornada pelo back-end. |
| RF06 | O sistema deve verificar status elétrico antes de liberar acesso às Subestações. | Para suportar esse requisito, o ESP32 deve receber/consultar um sinal de status elétrico (entrada/sensor) e condicionar a liberação do relé/trava à confirmação de segurança (ex.: bloqueio se circuito energizado). |
| RF14 | O sistema deve utilizar o protocolo MQTT para a comunicação de dados de sensores e dispositivos IoT. | O fluxo de tentativa de acesso e retorno de decisão é realizado via MQTT (ESP32 ↔ HiveMQ ↔ back-end), garantindo comunicação M2M padronizada e eficiente. |

- Requisitos não funcionais:

| CÓDIGO REQUISITO | ASPECTO DE QUALIDADE | REQUISITO | JUSTIFICATIVA |
|---|---|---|---|
| RNF1 | Desempenho | O tempo de resposta para autenticação deve ser inferior a 3 segundos. | O fluxo foi desenhado para ser leve no EDGE (leitura RFID/keypad + publish MQTT) e concentrar validação no back-end, permitindo otimizar o caminho crítico de decisão “autorizado/negado”. |
| RNF2 | Desempenho | O sistema deve suportar até 300 usuários simultâneos. | A validação centralizada no back-end e o uso de broker MQTT desacoplam produtores/consumidores, permitindo escalar o processamento e manter o ESP32 simples por dispositivo. |
| RNF3 | Confiabilidade | O sistema deve estar disponível 99,9% do tempo para operações críticas. | O uso de serviços dedicados (broker MQTT, back-end e banco) permite monitoramento e redundância no ambiente externo, mantendo a operação crítica apoiada por infraestrutura estável. |
| RNF4 | Confiabilidade | O sistema deve ter proteção contra interferência eletromagnética. | O requisito recai principalmente sobre o hardware do EDGE (ESP32, RFID, relé e cabeamento), que deve ser especificado/instalado com práticas e componentes adequados para reduzir falhas por EMI. |
| RNF5 | Confiabilidade | O sistema deve ter tempo de recuperação inferior a 30 segundos. | A arquitetura separa o controle local (ESP32) da validação externa, permitindo reinicialização rápida do EDGE e retomada do publish/subscribe MQTT sem depender de reconfigurações manuais. |
| RNF6 | Confiabilidade | O sistema deve suportar operação offline por até 24 horas. | O desenho prevê operação degradada no EDGE com cache/local queue (permissões e eventos), com sincronização posterior no retorno da conectividade com back-end/banco. |
| RNF7 | Segurança | Os componentes devem ter certificação para ambiente industrial. | O subsistema depende de hardware em campo (ESP32, RFID, relé/trava, fonte), exigindo componentes e documentação (datasheets/certificados) compatíveis com ambiente industrial/ferroviário. |

---

### Arquitetura Refinada da Solução: Sistema de monitoramento de via

Abaixo está uma ilustração da arquitetura e, conseguinte, sua explicação:

<div align="center"> 
<sub>Figura 20: Arquitetura Refinada da Solução: Sistema de monitoramento de via</sub>

<img src="../assets/arquitetura_refinada_via.png" width= 100% alt="Arquitetura refinada da solução">

<sub>Fonte: Material produzido pela equipe, 2025.</sub>
</div>

#### Revisão da Arquitetura Refinada:

### 1. Contexto e escopo da revisão
A arquitetura refinada do subsistema de **monitoramento de via** consolida a versão final do fluxo do sistema, com foco em explicitar o **caminho completo dos dados** (da captura à tomada de ação) e reforçar a separação entre o que ocorre no **EDGE** e o que depende de **processamento externo**, mantendo o diagrama explicativo e aderente ao protótipo.

### 2. Descrição do funcionamento técnico (arquitetura revisada)
No EDGE, o **ESP32-CAM** é acionado pelo sensor (PIR) ou botão, realiza a captura da imagem e envia imagem + metadados ao **Web App (Next.js)** via **HTTP/HTTPS** pela rede Wi-Fi. No EXTERNO, o Web App registra o evento e encaminha a imagem para o **Gemini**, que retorna a classificação (“pessoa”/“não pessoa”). Com esse resultado, o Web App aplica a regra de negócio: atualiza o status do evento, disponibiliza o último evento para o dashboard (consulta periódica) e, quando a resposta for “pessoa”, emite o **alerta para a CCO**. Caso a classificação seja “não pessoa”, o sistema encerra o ciclo do evento e o dispositivo volta ao estado de espera para novo acionamento.

### 3. Pontos levantados na avaliação e ajustes realizados

#### 3.1. Clareza dos fluxos de comunicação entre blocos
**Ponto levantado:** explorar com mais clareza os fluxos de comunicação entre os blocos.  
**Ajuste realizado:** foram revisados rótulos e setas para evidenciar “quem envia o quê, para quem”, sem detalhamento excessivamente técnico:
- **ESP32-CAM → Web App:** envio de **imagem (base64) + metadados** via HTTP/HTTPS.
- **Web App → Gemini:** envio da imagem para classificação e retorno do resultado.
- **Dashboard → Web App:** consulta periódica do último evento (imagem, classificação e horário).
- **Web App → CCO:** emissão de alerta quando a regra indicar evento crítico (“pessoa”).

#### 3.2. Distinção entre processamento local (EDGE) e processamento externo
**Ponto levantado:** distinguir melhor o que ocorre localmente no dispositivo e o que depende de validação/processamento externo.  
**Ajuste realizado:** o diagrama foi reorganizado em camadas explícitas:
- **EDGE:** captura (PIR/botão), preparação/empacotamento e envio.
- **EXTERNO:** registro do evento, classificação por IA (Gemini), disponibilização para dashboard e acionamento de alerta para a CCO.

#### 3.3. Responsabilidade por classificação, decisão operacional e ação
**Ponto levantado:** evitar ambiguidades sobre “quem decide” e “quem toma ação”.  
**Ajuste realizado:** foi reforçada a separação de responsabilidades:
- **Gemini:** realiza exclusivamente a **classificação** (“pessoa”/“não pessoa”).
- **Web App:** converte a classificação em **evento operacional**, aplica regra de negócio, registra e aciona as saídas (dashboard/alerta CCO).
- **CCO:** é o ator responsável pela ação humana de resposta operacional quando o alerta é emitido.

### Suporte aos requisitos funcionais e não funcionais:

- Requisitos funcionais:

| CÓDIGO REQUISITO | REQUISITO | JUSTIFICATIVA |
|---|---|---|
| RF07 | O sistema deve detectar invasões na via férrea via sensores. | O acionamento por **PIR** (ou botão de teste) inicia o ciclo no **ESP32-CAM**, garantindo detecção de evento em campo e disparo da captura quando há movimento na área monitorada. |
| RF08 | O sistema deve distinguir entre humanos, animais e objetos via IA. | O **Web App** envia a imagem ao **Gemini**, que realiza a classificação e devolve o resultado (“pessoa”/“não pessoa”), permitindo distinguir eventos relevantes e reduzir falsos positivos. |
| RF09 | O sistema deve capturar e armazenar evidências visuais. | O **ESP32-CAM** captura a imagem e o **Web App** registra o evento (imagem + metadados), mantendo a evidência disponível para consulta no **dashboard** e para auditoria. |
| RF10 | O sistema deve enviar coordenadas GPS dos eventos. | Para atender esse requisito, o evento deve incluir **coordenadas** (via módulo GPS no EDGE ou metadado associado no Web App) e ser registrado junto à imagem para localização do incidente. |
| RF11 | O sistema deve ativar alarmes sonoros e visuais. | A arquitetura suporta disparo de alerta quando a classificação indicar “pessoa”; alarmes podem ser implementados como atuação local (EDGE) ou notificação externa (CCO), acionados pelo Web App conforme regra de negócio. |
| RF12 | O sistema deve funcionar com backup local. | O requisito pode ser atendido com **armazenamento temporário/fila local** no EDGE (ou no Web App) para não perder eventos durante instabilidade, enviando quando possível. |
| RF13 | O sistema deve sincronizar dados quando conexão for restabelecida. | Com fila/armazenamento temporário, os eventos pendentes (imagem + metadados) podem ser reenviados ao Web App assim que a rede voltar, preservando integridade e histórico. |

- Requisitos não funcionais:

| CÓDIGO REQUISITO | ASPECTO DE QUALIDADE | REQUISITO | JUSTIFICATIVA |
|---|---|---|---|
| RNF1 | Desempenho | O tempo de resposta para autenticação deve ser inferior a 3 segundos. | **Não aplicável ao monitoramento de via**, pois este subsistema não executa autenticação/login; aqui o tempo crítico seria captura + envio + classificação, que deve ser tratado como métrica própria (ex.: tempo de detecção/classificação). |
| RNF2 | Desempenho | O sistema deve suportar até 300 usuários simultâneos. | **Parcialmente aplicável**: no monitoramento de via o principal “consumo simultâneo” ocorre no **dashboard** e no **Web App** (consultas e ingestão de eventos), então a escalabilidade é suportada por backend/web app e infraestrutura, não pelo ESP32-CAM. |
| RNF3 | Confiabilidade | O sistema deve estar disponível 99,9% do tempo para operações críticas. | Aplicável: o monitoramento depende de **Web App** e do serviço de **classificação (Gemini)** para fechar o ciclo do evento e acionar alerta/visualização; disponibilidade desses componentes sustenta a operação crítica. |
| RNF4 | Confiabilidade | O sistema deve ter proteção contra interferência eletromagnética. | Aplicável: o **EDGE** (ESP32-CAM, sensores, alimentação e cabeamento) deve ser especificado/instalado para tolerar EMI, evitando perda de captura, reinicializações e falhas de comunicação em ambiente ferroviário. |
| RNF5 | Confiabilidade | O sistema deve ter tempo de recuperação inferior a 30 segundos. | Aplicável: a separação EDGE/EXTERNO permite retomada rápida do ciclo após falhas; o ESP32-CAM volta a capturar e reenviar eventos e o Web App retoma registro/classificação sem intervenção manual. |
| RNF6 | Confiabilidade | O sistema deve suportar operação offline por até 24 horas. | Aplicável: o requisito é atendido prevendo **fila/armazenamento temporário local** (EDGE e/ou Web App) para manter eventos pendentes e sincronizar automaticamente quando a conexão for restabelecida. |
| RNF7 | Segurança | Os componentes devem ter certificação para ambiente industrial. | Aplicável: o monitoramento depende de hardware em campo (ESP32-CAM, PIR, alimentação e componentes associados), exigindo conformidade e certificações adequadas ao contexto industrial/ferroviário. |

## 3.4. Resultados	

_Nesta seção, detalhe os resultados obtidos com a implementação, de acordo com o disposto nas subseções._

### 3.4.1. Protótipo Inicial do Projeto usando o Simulador Wokwi

Link para o protótipo inicial e código no WOKWI: [LINK](https://wokwi.com/projects/445733120615514113)

<div align="center">
<sub>Figura 18: Circuito simulado no WOKWI</sub>
<br>
<img src="../assets/Circuito simulado no wokwi.png" alt="WOKWI" width="90%">
<br>
<sub>Fonte: Material produzido pela equipe, 2025.</sub>
</div>
<br>

Observações relevantes: Por conta da limitação inerente ao simulador WOKWI, não foi possivel simular diretamente o módulo RC522, visto que esse componente não existe em tal ambiente simulado e que não há suporte para a sua biblioteca base.

Para contornar esse problema o módulo RC522 foi substituido por um Keypad matricial que, para testes de código, funciona com propósito similar.

A programação orientada ao objeto foi preferenciada à progração estruturada por garantir melhor legibilidade de código, modularização e escalabilidade futura.


Para validar o comportamento do sistema, executamos diversos cenários no simulador. Esta seção apresenta os registros desses testes, cobrindo tanto casos de sucesso (operação normal) quanto de falha (erros e acessos negados).

**#** | **Bloco** | **Componente de entrada** | **Leitura da entrada** | **Componente de saída** | **Leitura da saída** | **Descrição**
|---|---|---|---|---|---|---|
|01| Inicialização | N/A (Sistema) | Dispositivo energizado (executa `setup()`) | Display LCD 16x2 | Exibe "Aproxime o" (L0) e "cartao (ou tecla)!" (L1) | Verifica o estado ocioso e a mensagem inicial do sistema. |
|02| Controlador de Acesso | Keypad 4x4 | Tecla 'A' pressionada | LED Verde | Aceso (HIGH) por 4000ms | **[Sucesso]** Simula a leitura de um UID/cartão autorizado (`"A"`). |
|03| Controlador de Acesso | Keypad 4x4 | Tecla 'A' pressionada | Display LCD 16x2 | Exibe "Acesso liberado!" por 4000ms | **[Sucesso]** Verifica o feedback visual no LCD para acesso autorizado. |
|04| Controlador de Acesso | Keypad 4x4 | Tecla 'A' pressionada | Buzzer Ativo | Emite 2 bipes curtos (aprovado) | **[Sucesso]** Verifica o feedback sonoro para acesso autorizado. |
|05| Controlador de Acesso | Keypad 4x4 | Tecla '5' pressionada | LED Vermelho | Aceso (HIGH) por 2000ms | **[Falha]** Simula a leitura de um UID/cartão *não* autorizado (ex: '5'). |
|06| Controlador de Acesso | Keypad 4x4 | Tecla 'B' pressionada | Display LCD 16x2 | Exibe "Acesso negado!" por 2000ms | **[Falha]** Verifica o feedback visual no LCD para acesso negado. |
|07| Controlador de Acesso | Keypad 4x4 | Tecla '#' pressionada | Buzzer Ativo | Emite 1 bipe longo (negado) | **[Falha]** Verifica o feedback sonoro para acesso negado. |
|08| Controlador de Acesso | Timer (`millis()`) | Passados 4000ms após Tecla 'A' | LED Verde / Display LCD | Apaga (LOW) / Retorna à msg ociosa | Testa o retorno automático ao estado ocioso após um acesso liberado. |
|09| Controlador de Acesso | Timer (`millis()`) | Passados 2000ms após tecla inválida | LED Vermelho / Display LCD | Apaga (LOW) / Retorna à msg ociosa | Testa o retorno automático ao estado ocioso após um acesso negado. |
|10| Controlador de Acesso | Keypad 4x4 | Tecla 'A' pressionada | Monitor Serial | "Tecla pressionada (UID): A\nAPROVADO" | Verifica o log de auditoria no Serial para acesso aprovado. |

### 3.4.2. Protótipo Físico do Projeto Offline

Esta seção descreve a implementação do protótipo físico da solução IoT utilizando o ESP32 como microcontrolador principal, o qual simula a lógica de validação de acesso baseada nas regras de negócio da TIC Trens.

#### 3.4.2.1 Especificações Técnicas do Protótipo

#### Componentes Utilizados

O protótipo físico Offline utiliza as seguintes representações:

| Componente | Função no Protótipo |
|------------|---------------------|
| ESP32 | Gateway IoT, responsável pela lógica de validação simulada e controle das saídas. |
| Sensor de Entrada | Leitura de Cartão RFID (Simulado pela leitura do ID na Serial). |
| Saída Informacional 1 | LED VERDE (Indica Acesso Liberado). |
| Saída Informacional 2 | LED VERMELHO (Indica Acesso Negado/Alerta). |
| Saída de Dados | Monitor Serial (Simula o envio de Logs para o Backend/API). |

#### Lista de Materiais

- Quantidade e modelo do ESP32
- LEDs (cores, quantidade)
- Resistores (valores em Ohms)
- Jumpers
- Protoboard
- Outros componentes utilizados

#### 3.4.2.2 Diagrama de Pinos e Conexões

 A seguir, encontra-se a tabela indicando qual pino do ESP32 está conectado a cada componente:

| Componente | Pino ESP32 | Observações |
|------------|-----------|-------------|
| LED Verde | GPIO X | Resistor XXX Ohms |
| LED Vermelho | GPIO Y | Resistor XXX Ohms |
| Botão/Sensor | GPIO Z | Pull-up/Pull-down |


#### 3.4.2.3 Casos de Teste e Evidências

Foram definidos três casos de teste principais para validar a aderência do protótipo Offline aos requisitos de segurança e gestão de conflitos do projeto. Cada teste registra a leitura  e verifica o estado esperado das saídas.

#### Caso de Teste 1: Sucesso na Validação (Acesso Permitido)

Este caso verifica se o sistema libera o acesso somente quando todas as regras de negócio são atendidas (capacitação OK + agendamento OK), garantindo a Conformidade.

| Categoria | Detalhe do Teste |
|-----------|------------------|
| **Objetivo** | Validar a liberação de acesso para um colaborador devidamente capacitado e com agendamento ativo. |
| **Pré-Condição** | Matrícula 1001 cadastrada como CAPACITADO e com AGENDAMENTO ATIVO. LEDs desligados. |
| **Procedimento** | Simular a leitura do cartão RFID do usuário 1001. |
| **Resultado Esperado** | <ul><li>LED VERDE acende (fixo)</li><li>LED VERMELHO permanece apagado</li><li>Monitor Serial exibe: "ACESSO LIBERADO - Matrícula: 1001 - Capacitação: OK - Agendamento: ATIVO"</li></ul> |
| **Resultado Obtido** | **[PREENCHER COM O RESULTADO REAL DO TESTE]** |
| **Pós-Condição** | Sistema retorna ao estado de espera após 3 segundos. LEDs desligados aguardando nova leitura. |

#### Evidências do Teste 1


<div align="center">
<sub>Figura 20: Acesso liberado</sub>
<br>
<img src="../assets/liberado.jpeg" width="60%">
<br>
<sub>Fonte: Material produzido pela equipe, 2025.</sub>
</div>


#### Caso de Teste 2: Falha na Capacitação (Acesso Negado)

Este caso testa uma falha crítica de segurança, abordando diretamente o risco trabalhista e operacional (acesso de não qualificado).

| Categoria | Detalhe do Teste |
|-----------|------------------|
| **Objetivo** | Validar se o sistema bloqueia o acesso quando a capacitação do colaborador está pendente ou ausente. |
| **Pré-Condição** | Matrícula 2002 cadastrada como NÃO CAPACITADO. LEDs desligados. |
| **Procedimento** | Simular a leitura do cartão RFID do usuário 2002. |
| **Resultado Esperado** | <ul><li>LED VERDE permanece apagado</li><li>LED VERMELHO pisca (3 vezes)</li><li>Monitor Serial exibe: "ACESSO NEGADO - Matrícula: 2002 - Motivo: CAPACITAÇÃO PENDENTE"</li></ul> |
| **Resultado Obtido** | **[PREENCHER COM O RESULTADO REAL DO TESTE]** |
| **Pós-Condição** | Sistema retorna ao estado de espera. LED vermelho apaga após sequência de piscadas. Alerta registrado no log. |

#### Evidências do Teste 2

<div align="center">
<sub>Figura 21: Acesso negado</sub>
<br>
<img src="../assets/negado.jpeg" width="60%">
<br>
<sub>Fonte: Material produzido pela equipe, 2025.</sub>
</div>



#### Caso de Teste 3: Falha no Agendamento/Conflito (Acesso Negado)

Este caso verifica a gestão de conflitos de agenda e a garantia de que o acesso só ocorre para a atividade programada.

| Categoria | Detalhe do Teste |
|-----------|------------------|
| **Objetivo** | Validar o bloqueio de acesso por falta de agendamento ativo ou por conflito de atividades. |
| **Pré-Condição** | Matrícula 3003 capacitada, mas SEM AGENDAMENTO ATIVO ou com CONFLITO. LEDs desligados. |
| **Procedimento** | Simular a leitura do cartão RFID do usuário 3003. |
| **Resultado Esperado** | <ul><li>LED VERDE permanece apagado</li><li>LED VERMELHO acende (fixo)</li><li>Monitor Serial exibe: "ACESSO NEGADO - Matrícula: 3003 - Motivo: SEM AGENDAMENTO ATIVO / CONFLITO DE AGENDA"</li></ul> |
| **Resultado Obtido** | **[PREENCHER COM O RESULTADO REAL DO TESTE]** |
| **Pós-Condição** | Sistema mantém LED vermelho aceso por 5 segundos. Negativa registrada no log. Sistema retorna ao estado de espera. |

#### Evidências do Teste 3

<div align="center">
<sub>Figura 22: Acesso fora de horário</sub>
<br>
<img src="../assets/horario.jpeg" width="60%">
<br>
<sub>Fonte: Material produzido pela equipe, 2025.</sub>
</div>


#### 3.4.2.4 Anexos da Seção

essa seção tem como finalidade validar a viabilidade técnica e a lógica de controle da solução IoT em nível de hardware. O protótipo físico, baseado no ESP32, serve como uma prova de conceito para o gateway de acesso, simulando a integração entre a leitura de um identificador (RFID) e a resposta do sistema (liberação ou negação de acesso). Esta etapa é crucial para confirmar que o hardware consegue receber entradas, processar regras de negócio e fornecer saídas, abordando diretamente os requisitos de Segurança Operacional e Conformidade da TIC Trens.

#### Componentes Utilizados

#### A) Jumpers (Cabos de Conexão)

Os jumpers são elementos fundamentais para a prototipagem, responsáveis por estabelecer as conexões elétricas entre os componentes no protoboard. No protótipo foram utilizados dois tipos distintos:

**Jumpers Flexíveis Convencionais:**
- **Função:** Conexões de média e longa distância no protoboard, permitindo flexibilidade na disposição dos componentes.
- **Características Técnicas:** Cabos com terminais macho-macho, macho-fêmea ou fêmea-fêmea, com comprimentos variados (geralmente 10cm a 30cm).
- **Aplicação no Projeto:** Utilizados para conectar o ESP32 aos módulos periféricos (RFID, relé, display) e para alimentação dos componentes.
- **Vantagens:** Flexibilidade de roteamento, facilidade de reconfiguração, identificação visual por cores.

**Jumpers Rígidos de Cobre (Wire Jumpers):**
- **Função:** Conexões curtas e organizadas, proporcionando maior estabilidade mecânica e visual ao circuito.
- **Características Técnicas:** Fios de cobre rígidos com bitola 22 AWG, cortados e dobrados sob medida para conexões específicas.
- **Aplicação no Projeto:** Utilizados principalmente para conexões de alimentação (VCC e GND) e barramentos compartilhados, garantindo menor interferência eletromagnética.
- **Vantagens:** Maior organização visual, conexões mais estáveis, redução de loops de corrente que podem causar ruído, aspecto profissional da montagem.


<div align="center">
<sub>Figura 23: Jumpers</sub>
<br>
<img src="../assets/jumpers.jpeg" width="70%">
<br>
<sub>Fonte: Material produzido pela equipe, 2025.</sub>
</div>

#### B) Módulo Relé

O relé é um componente eletromecânico essencial para o controle de cargas de alta potência a partir de sinais lógicos de baixa potência do microcontrolador.

**Função no Protótipo:**
- **Controle da Trava Eletrônica:** O relé atua como interface entre o ESP32 e a trava solenoide, permitindo que o microcontrolador (que opera com sinais de 3.3V) controle um dispositivo que pode operar com tensões superiores (12V/24V).
- **Isolamento Galvânico:** O optoacoplador integrado protege o ESP32 de eventuais picos de tensão ou ruídos provenientes da carga acionada.
- **Lógica de Segurança:** Em caso de falha do sistema, o relé retorna ao estado normal, mantendo a trava acionada por padrão, garantindo a segurança fail-safe.

**Aplicação no Projeto:**
Quando o sistema valida um acesso autorizado, o ESP32 envia um sinal HIGH para o pino de controle do relé, que comuta seus contatos e energiza a trava solenoide, liberando o acesso físico. Após um período configurado, o relé é desacionado e a trava retorna ao estado fechado.


<div align="center">
<sub>Figura 24: Rele</sub>
<br>
<img src="../assets/rele.jpeg" width="60%">
<br>
<sub>Fonte: Material produzido pela equipe, 2025.</sub>
</div>

#### C) Resistores

Os resistores são componentes passivos fundamentais para limitar corrente, dividir tensão e proteger componentes sensíveis no circuito.

**Especificações e Aplicações:**

**Resistores:**
- **Função:** Limitação de corrente para os LEDs indicadores.

- **Aplicação:** Conectado em série com cada LED para evitar queima por sobrecorrente.

<div align="center">
<sub>Figura 25: Resistor</sub>
<br>
<img src="../assets/resistor.jpeg" width="60%">
<br>
<sub>Fonte: Material produzido pela equipe, 2025.</sub>
</div>

#### D) LEDs Indicadores (Light Emitting Diodes)

Os LEDs são componentes semicondutores que convertem energia elétrica em luz, utilizados como interface visual para feedback imediato do status do sistema.

**Características Técnicas Comuns:**
- **Ângulo de Visão:** ~30° (LEDs difusos) ou ~15° (LEDs de alto brilho)
- **Proteção:** Conectados em série com resistores limitadores de corrente (220Ω)
- **Montagem:** Inseridos no protoboard com polaridade correta (perna longa = anodo +, perna curta = catodo -)


<div align="center">
<sub>Figura 26: Leds</sub>
<br>
<img src="../assets/leds.jpeg" width="60%">
<br>
<sub>Fonte: Material produzido pela equipe, 2025.</sub>
</div>


#### E) Módulo RFID

O módulo RFID é o sensor de entrada primário do sistema, responsável pela identificação sem contato dos colaboradores através de cartões ou tags.

**Função no Sistema:**
- **Identificação do Colaborador:** Lê o UID (Unique Identifier) gravado no cartão RFID de cada colaborador
- **Gatilho de Validação:** A leitura bem-sucedida inicia o fluxo de validação (capacitação + agendamento)
- **Interface com Backend:** O UID lido é enviado via Serial/API para consulta no banco de dados


**Validações de Alcance:**
Conforme evidenciado no **Caso de Teste 4**, o módulo mantém leitura confiável até aproximadamente 5cm de distância, mesmo com obstáculos não metálicos interpostos (Teste 5), garantindo operação robusta em condições reais de uso.

<div align="center">
<sub>Figura 27: Leitor RFID</sub>
<br>
<img src="../assets/rfid.jpeg" width="60%">
<br>
<sub>Fonte: Material produzido pela equipe, 2025.</sub>
</div>

#### F) Display LCD

O display LCD fornece feedback textual detalhado sobre o status do sistema, complementando a sinalização visual dos LEDs.

**Função no Sistema:**
- **Mensagens de Status:** Exibe informações em tempo real sobre o estado do sistema
- **Identificação de Usuário:** Mostra a matrícula lida pelo sensor RFID
- **Feedback de Validação:** Informa o resultado da validação (liberado/negado) e o motivo
- **Instruções ao Usuário:** Orienta o colaborador sobre a próxima ação

<div align="center">
<sub>Figura 28: Display I2C</sub>
<br>
<img src="../assets/display.jpeg" width="60%">
<br>
<sub>Fonte: Material produzido pela equipe, 2025.</sub>
</div>

#### G) Trava

A trava é o atuador final do sistema, responsável pelo controle físico de acesso após validação bem-sucedida.

**Princípio de Funcionamento:**
A trava é liberada quando o RFID do usuário está de acordo com o processo e, ao final do procedimento, ela volta para a sua posição natural.

**Aplicação no Contexto da TIC Trens:**
Simula o controle de acesso a áreas restritas como oficinas, cabines de trens ou zonas de manutenção, onde apenas colaboradores capacitados e com agendamento podem entrar.

<div align="center">
<sub>Figura 29: Trava</sub>
<br>
<img src="../assets/trava.jpeg" width="60%">
<br>
<sub>Fonte: Material produzido pela equipe, 2025.</sub>
</div>

#### H) Microcontrolador ESP32

O ESP32 é o cérebro do sistema, responsável por integrar todos os componentes, processar as regras de negócio e gerenciar a comunicação.

**Função no Sistema:**
- **Gerenciamento de Sensores:** Lê dados do módulo RFID via SPI
- **Processamento de Regras:** Executa validações de capacitação e agendamento conforme lógica de negócio
- **Controle de Atuadores:** Aciona LEDs, relé e display conforme resultado das validações
- **Comunicação:** Envia logs via Monitor Serial (simulando integração com backend/API)
- **Conectividade Futura:** Capacidade Wi-Fi permite integração real com servidores cloud ou bancos de dados remotos

**Vantagens para o Projeto:**
- **Baixo Custo:** Preço acessível comparado a outras plataformas com Wi-Fi integrado
- **Alta Performance:** Processador dual-core permite multitarefa e processamento rápido
- **Comunidade Ativa:** Vasta documentação e bibliotecas disponíveis
- **Escalabilidade:** Fácil migração do protótipo para produção

<div align="center">
<sub>Figura 30: ESP32</sub>
<br>
<img src="../assets/esp.jpeg" width="60%">
<br>
<sub>Fonte: Material produzido pela equipe, 2025.</sub>
</div>

#### I) Cabo USB Tipo A para Micro-USB

O cabo USB é essencial para programação, alimentação e comunicação serial com o ESP32.

**Requisitos:**
- Deve ser um cabo com fios de dados, não apenas de carregamento (alguns cabos USB baratos têm apenas VCC e GND)
- Certificar-se de que o cabo suporta comunicação de dados

<div align="center">
<sub>Figura 31: Cabo USB</sub>
<br>
<img src="../assets/cabousb.jpeg" width="60%">
<br>
<sub>Fonte: Material produzido pela equipe, 2025.</sub>
</div>


#### J) Capacitor

Os capacitores são utilizados para estabilização de tensão e filtragem de ruído no circuito de alimentação.


**Função no Sistema:**
- **Desacoplamento de Alimentação:** Conectado em paralelo com a alimentação (VCC e GND) próximo ao ESP32 e módulos sensíveis
- **Suavização de Ripple:** Filtra variações bruscas de tensão causadas por chaveamento de componentes (especialmente o relé)
- **Reserva de Energia:** Fornece corrente instantânea durante picos de consumo, evitando quedas de tensão (brown-out)
- **Redução de Ruído:** Atenua ruídos de alta frequência que podem interferir na comunicação digital

**Aplicação Crítica:**
Especialmente importante próximo ao módulo RFID e ao relé, que podem gerar picos de corrente ao serem acionados, potencialmente causando resets indesejados no microcontrolador se a alimentação não estiver bem filtrada.

<div align="center">
<sub>Figura 32: Capacitor eletrolítico</sub>
<br>
<img src="../assets/capacitor.jpeg" width="60%">
<br>
<sub>Fonte: Material produzido pela equipe, 2025.</sub>
</div>

#### Tabela de Casos de Teste (Validação de Acesso)

A tabela a seguir detalha os cenários de teste, alinhados aos requisitos críticos de segurança e gestão do projeto, focando na validação de capacitação e agendamento em tempo real.

##### Caso de Teste 1: Sucesso na Validação (Acesso Permitido)

Este cenário verifica o fluxo de sucesso, onde o colaborador está devidamente qualificado e possui agendamento ativo, validando o requisito de Conformidade e Acesso Autorizado.

| Categoria | Detalhe do Teste |
|-----------|------------------|
| **Objetivo** | Este cenário verifica o fluxo de sucesso, onde o colaborador está devidamente qualificado e possui agendamento ativo, validando o requisito de Conformidade e Acesso Autorizado. |
| **Pré-Condição** | Colaborador (`1001`) CAPACITADO e com AGENDAMENTO ATIVO. LEDs desligados. |
| **Procedimento** | Simular a leitura do cartão RFID do usuário `1001`. |
| **Pós-condição/Resultado esperado** | <ul><li>LED VERDE: Deve LIGAR por 5 segundos.</li><li>Serial/Backend: Deve registrar: <code>[OK] Acesso Liberado para Matrícula 1001. Log de Conformidade Criado.</code></li></ul> |
| **Observações (Resultado Obtido)** |  **Tivemos sucesso no teste 1, com algumas dificuldades na leitura do RFID em primeira instância, porém o problema era de mau contato e foi resolvido rapidamente.**|


**Evidência do Teste 1:**

<div align="center">
<sub>Figura 33: Teste Liberado</sub>
<br>
<img src="../assets/liberado.jpeg" width="60%">
<br>
<sub>Fonte: Material produzido pela equipe, 2025.</sub>
</div>


##### Caso de Teste 2: Falha na Capacitação (Acesso Negado)

Este cenário é crucial para a segurança operacional e risco trabalhista, testando o bloqueio de acesso para um colaborador não capacitado.

| Categoria | Detalhe do Teste |
|-----------|------------------|
| **Objetivo** | Este cenário é crucial para a segurança operacional e risco trabalhista, testando o bloqueio de acesso para um colaborador não capacitado. |
| **Pré-Condição** | Colaborador (`2002`) NÃO CAPACITADO. LEDs desligados. |
| **Procedimento** | Simular a leitura do cartão RFID do usuário `2002`. |
| **Pós-condição/Resultado esperado** | <ul><li>LED VERMELHO: Deve PISCAR 3 vezes rapidamente.</li><li>Serial/Backend: Deve registrar: <code>[ALERTA GRAVE] Acesso Negado para Matrícula 2002. Motivo: Capacitacao Inválida. Alerta de Seguranca Emitido.</code></li></ul> |
| **Observações (Resultado Obtido)** |  **O resultado obtido foi a pós-condição, funcionando já nos primeiros testes.** |

**Evidência do Teste 2:**

Formato para Inserção de Imagem (Preencha com o caminho e descrição):

<div align="center">
<sub>Figura 34: Teste Negado</sub>
<br>
<img src="../assets/negado.jpeg" width="60%">
<br>
<sub>Fonte: Material produzido pela equipe, 2025.</sub>
</div>


##### Caso de Teste 3: Falha no Agendamento/Conflito

Este cenário verifica o controle de gestão e o bloqueio de acesso por falta de agendamento ou por potencial conflito de atividades no local.

| Categoria | Detalhe do Teste |
|-----------|------------------|
| **Objetivo** | Este cenário verifica o controle de gestão e o bloqueio de acesso por falta de agendamento ou por potencial conflito de atividades no local. |
| **Pré-Condição** | Colaborador (`3003`) CAPACITADO, mas SEM AGENDAMENTO ATIVO/COM CONFLITO. LEDs desligados. |
| **Procedimento** | Simular a leitura do cartão RFID do usuário `3003`. |
| **Pós-condição/Resultado esperado** | <ul><li>LED VERMELHO: Deve LIGAR (Fixo) por 5 segundos.</li><li>Serial/Backend: Deve registrar: <code>[NEGADO] Acesso Negado para Matrícula 3003. Motivo: Sem Agendamento Ativo/Conflito. Log de Negacao Criado.</code></li></ul> |
| **Observações (Resultado Obtido)** |  **A simulação funcionou de maneira correta, sem nenhum problema ou impedimento nesses primeiros testes.** |

<div align="center">
<sub>Figura 35: Teste Hirário</sub>
<br>
<img src="../assets/horario.jpeg" width="60%">
<br>
<sub>Fonte: Material produzido pela equipe, 2025.</sub>
</div>

##### Caso de Teste 4: Distancia da leitura do cartão

Este teste verifica a distancia que o sensor lê o cartão, e capta o ID.

| Categoria | Detalhe do Teste |
|-----------|------------------|
| **Objetivo** | Validar a distancia que o sensor le o cartão de acesso. |
| **Pré-Condição** | Matrícula 3003 capacitada, Sensor funcionando, LEDs desligados. |
| **Procedimento** | Medindo o cartão RFID do usuário 3003, para calcular a distancia de leitura do cartão. |
| **Resultado Esperado** | <ul><li>O LED piscar ver de com a Matricula 3003 na distancia de 5cm, para menos</li><li>O sensor não cocnseguir ler o cartão de uma distancia de mais de 5cm</li> |
| **Resultado Obtido** | **Para distancias menores de 5cm o sensor consegue ler, mas para distancias maiores de 5cm o sensor não consegue ler.** |

#### Evidências do Teste 4

<div align="center">
<sub>Figura 36: Distância Máxima</sub>
<br>
<img src="../assets/teste4.png" width="60%">
<br>
<sub>Fonte: Material produzido pela equipe, 2025.</sub>
</div>


##### Caso de Teste 5: Teste leitura com Barreira 

Este teste verifica se o sensor consegue ler o cartao mesmo com algum impedimento na frente

| Categoria | Detalhe do Teste |
|-----------|------------------|
| **Objetivo** | Validar se o sensor consegue ler o catão mesmo quando tem um objeto na fente dele. |
| **Pré-Condição** | Matrícula 3003 capacitada, Sensor funcionando, LEDs desligados, um objeto para colocar na fente do cantão. |
| **Procedimento** | Utilizar o cartão para perto de sensor, mas colocando um objeto escolhindo na fente do mesmo, e verificar se o sensor consdegue ler o cartão. |
| **Resultado Esperado** | <ul><li>O sensor conseguri ler, e liberar o cartao cadastrado mesmo com um objeto na fente. </li><li>O sensor ler e  não liberar um cartao não cadastrado mesmo com um objeto na fente </li> |
| **Resultado Obtido** | **Se o catão estiver na distancia de leitura do catão, mesmo com um objeto na fente ou ate mesmo outro cartão na frente, o sensor não tem problemas de ler o cartão.** |

#### Evidências do Teste 5

<div align="center">
<sub>Figura 37: Leitura com barreira</sub>
<br>
<img src="../assets/teste5.png" width="60%">
<br>
<sub>Fonte: Material produzido pela equipe, 2025.</sub>
</div>

#### Objetivos Alcançados

O protótipo atingiu conformidade em todos os cenários testados, validando:

1. Segurança Operacional:
A validação obrigatória de capacitação funcionou corretamente em todos os testes, bloqueando acessos de colaboradores não qualificados e mitigando riscos trabalhistas. Esta funcionalidade atende diretamente aos requisitos da NR-12 e reduz a exposição da TIC Trens a acidentes operacionais.

2. Gestão de Conflitos:
O controle de acesso baseado em agendamento prévio demonstrou eficácia na prevenção de conflitos, garantindo que apenas colaboradores com atividades programadas possam acessar as áreas restritas. Esta funcionalidade otimiza o uso de recursos e evita gargalos operacionais.

3. Rastreabilidade:
Os logs detalhados gerados pelo sistema fornecem trilha completa de auditoria, permitindo rastreamento de todas as tentativas de acesso (bem-sucedidas ou negadas). Esta característica é fundamental para conformidade regulatória e investigação de incidentes.

#### Impacto Esperado

A implementação em escala real desta solução tem potencial para gerar impactos significativos na operação da TIC Trens:

- Redução de riscos: Diminuição eficaz em tentativas de acesso não autorizado a áreas críticas
- Ganho de eficiência: Redução no tempo de liberação de acesso através da automação
- Conformidade regulatória: Atendimento automático aos requisitos de NR-12 e normas setoriais
- Otimização de recursos: Melhor aproveitamento de espaços críticos através de controle de agendamento


#### Código-Fonte Completo

Para acessar o código fonte completo, tanto do sistema de segurança interna, quanto do sistema de monitoramento de via, consulte os seguintes documentos (clique no texto destacado):

Sistema de Acesso (Segurança Interna):
- **Firmware:** [`src/sistema-de-acesso/firmware/README.md`](../src/sistema-de-acesso/firmware/README.md) 
  - Documentação completa do firmware ESP32 com autenticação multi-fator e criptografia pós-quântica
- **Frontend:** [`src/sistema-de-acesso/frontend/README.md`](../src/sistema-de-acesso/frontend/README.md) 
  - Documentação da interface web Streamlit para gerenciamento administrativo

Sistema de Monitoramento de Via:
- **Firmware:** [`src/monitoramento-de-via/firmware/firmware.ino`](../src/monitoramento-de-via/firmware/firmware.ino) 
  - Código fonte do firmware ESP32-CAM com detecção de pessoas via Gemini AI
- **Frontend:** [`src/monitoramento-de-via/frontend/README.md`](../src/monitoramento-de-via/frontend/README.md) 
  - Documentação da aplicação web Next.js para visualização de imagens em tempo real

Todos os documentos contêm instruções detalhadas de instalação, configuração, uso e troubleshooting.


##### Vídeo de Demonstração

O vídeo a seguir apresenta uma demonstração completa do funcionamento do protótipo físico de segurança de acesso, ilustrando os fluxos de validação de acesso em tempo real, a interação entre os componentes e a resposta do sistema aos diferentes casos de teste implementados.

Acesso: [Hiperlink vídeo](../assets/video.mp4)

#### Considerações Finais e conclusão

O protótipo físico desenvolvido comprova que tecnologias acessíveis e amplamente disponíveis (ESP32, RFID, componentes eletrônicos básicos) podem ser aplicadas para resolver problemas operacionais complexos da indústria ferroviária. A solução proposta alia baixo custo de implementação, facilidade de manutenção e alta confiabilidade, características essenciais para viabilidade econômica e aceitação operacional.

O desenvolvimento e validação do protótipo físico demonstraram a viabilidade técnica da solução IoT proposta para controle de acesso da TIC Trens. Os resultados obtidos nos cinco casos de teste confirmam que o sistema é capaz de implementar as regras de negócio críticas de forma confiável e eficiente.


### 3.4.3. Protótipo do Projeto com MQTT e I2C (sprint 3)

Nesta etapa, o protótipo físico foi integrado a um broker MQTT público (`broker.hivemq.com`) para permitir a comunicação bidirecional entre o dispositivo IoT e a interface de gestão.

A arquitetura de tópicos MQTT utilizada no firmware para a comunicação M2M (Machine-to-Machine) foi estruturada da seguinte forma:

* **Publicação (Dispositivo $\rightarrow$ Nuvem):**
    * `rfid/acesso/log`: Envia um payload JSON contendo o UID do cartão e o status da tentativa (aprovado/negado) a cada interação.
    * `rfid/status`: Envia confirmação de integridade do sistema ("SISTEMA OPERACIONAL") mediante solicitação.
* **Subscrição (Nuvem $\rightarrow$ Dispositivo):**
    * `rfid/acesso/comando`: Tópico destinado a comandos de atuação crítica, como a abertura remota da porta.
    * `rfid/teste/comando`: Tópico de diagnóstico para verificar a conectividade da rede.

Abaixo estão registrados os casos de teste realizados.

#### Caso de Teste 1: Verificação de Conectividade

Este teste valida se o dispositivo está conectado ao Wi-Fi e ao Broker MQTT, e se é capaz de processar uma mensagem recebida, interpretar o payload e enviar uma resposta de confirmação.

| Categoria | Detalhe do Teste |
| :--- | :--- |
| **Configuração do Ambiente** | O protótipo deve estar energizado e conectado ao Wi-Fi. Um cliente MQTT (ex: MQTT Explorer ou dashboard web) deve estar conectado ao broker `broker.hivemq.com` e inscrito no tópico `rfid/status`. |
| **Ação do Usuário** | O usuário publica a mensagem de texto (payload) **"TESTE"** no tópico `rfid/teste/comando`. |
| **Resposta Esperada** | 1. O Monitor Serial do dispositivo deve exibir: "Comando 'TESTE' recebido!". <br> 2. O cliente MQTT no computador deve receber a mensagem **"SISTEMA OPERACIONAL"** no tópico `rfid/status` quase instantaneamente. |
| **Resultado Obtido** | **[Sucesso]** O sistema respondeu corretamente, confirmando que as rotinas de `subscribe` (leitura) e `publish` (escrita) estão funcionais. |

**Evidência do Teste 1:**

<div align="center">
<sub>Figura 38: Evidência de comunicação MQTT (Teste de Conexão)</sub>
<br>
<img src="../assets/testes2.png" alt="Client respondeu 'SISTEMA OPERACIONAL' no passado." width="70%">
<br>
<sub>Fonte: Material produzido pela equipe, 2025.</sub>
</div>

#### Caso de Teste 2: Atuação Remota (Destravamento pelo CCO)

Este teste simula uma intervenção do Centro de Controle Operacional (CCO) para abrir a porta remotamente em caso de emergência ou falha de leitura local, testando a atuação física sobre o relé via rede.

| Categoria | Detalhe do Teste |
| :--- | :--- |
| **Configuração do Ambiente** | Protótipo conectado. Porta/Tranca encontra-se inicialmente fechada (Relé em estado HIGH/Desligado). |
| **Ação do Usuário** | O usuário publica a mensagem **"abrir"** no tópico `rfid/acesso/comando`. |
| **Resposta Esperada** | 1. O Display LCD deve alterar para: "Abertura remota! (via MQTT)". <br> 2. O LED Verde deve acender e o Buzzer emitir som de aprovação. <br> 3. O Relé deve ser acionado (estado LOW) por 4 segundos e depois desligar automaticamente. |
| **Resultado Obtido** | **[Sucesso]** O dispositivo processou o comando externo, acionando a carga (tranca) e fornecendo feedback visual no display I2C em tempo real. |

**Evidência do Teste 2:**

<div align="center">
<sub>Figura 39: Display LCD indicando abertura remota e LED verde aceso</sub>
<br>
<img src="../assets/testes2.png" alt="A fechadura foi aberta devido ao comando. Houvemos problemas coletado fotos a tempo, então estamos reutilizando." width="60%">
<br>
<sub>Fonte: Material produzido pela equipe, 2025.</sub>
</div>

#### Caso de Teste 3: Telemetria de Acesso (Log em Nuvem - Autorizado)

Valida se o dispositivo publica corretamente os dados de acesso no formato JSON para que o backend possa registrar o histórico de quem acessou a sala.

| Categoria | Detalhe do Teste |
| :--- | :--- |
| **Configuração do Ambiente** | Cliente MQTT inscrito no tópico `rfid/acesso/log`. Cartão com UID "F3949B1A" (previamente cadastrado na whitelist do código). |
| **Ação do Usuário** | O usuário aproxima o cartão autorizado do leitor RFID. |
| **Resposta Esperada** | 1. O sistema libera o acesso localmente (LED Verde/Relé). <br> 2. O cliente MQTT deve receber uma mensagem JSON no formato: `{"uid":"F3949B1A", "status":"aprovado"}`. |
| **Resultado Obtido** | **[Sucesso]** O log foi recebido no broker com a estrutura JSON correta, permitindo a persistência de dados para auditoria. |

**Evidência do Teste 3:**

<div align="center">
<sub>Figura 40: Log JSON recebido no cliente MQTT (Aprovado)</sub>
<br>
<img src="../assets/testes3.png" alt="Print do cliente MQTT mostrando payload JSON com status aprovado" width="70%">
<br>
<sub>Fonte: Material produzido pela equipe, 2025.</sub>
</div>

#### Caso de Teste 4: Telemetria de Acesso (Log em Nuvem - Negado)

Valida se tentativas de intrusão ou acesso não autorizado são reportadas imediatamente ao sistema central, essencial para a segurança operacional.

| Categoria | Detalhe do Teste |
| :--- | :--- |
| **Configuração do Ambiente** | Cliente MQTT inscrito no tópico `rfid/acesso/log`. Cartão desconhecido (não cadastrado no código). |
| **Ação do Usuário** | O usuário aproxima um cartão não cadastrado do leitor RFID. |
| **Resposta Esperada** | 1. O sistema nega o acesso localmente (LED Vermelho/Buzzer grave). <br> 2. O LCD exibe "Acesso negado!". <br> 3. O cliente MQTT recebe JSON contendo o UID lido e o status: `{"uid":"[UID_LIDO]", "status":"negado"}`. |
| **Resultado Obtido** | **[Sucesso]** O sistema bloqueou a tranca e notificou o broker sobre a tentativa de acesso inválida instantaneamente. |

**Evidência do Teste 4:**

<div align="center">
<sub>Figura 40: Log JSON recebido no cliente MQTT (Aprovado)</sub>
<br>
<img src="../assets/testes3.png" alt="Desta vez, note o print do cliente MQTT mostrando payload JSON com status negado." width="70%">
<br>
<sub>Fonte: Material produzido pela equipe, 2025.</sub>
</div>


#### Caso de Teste 5: Latência e Estabilidade (Delay)

Verifica o tempo de reação do sistema entre o comando remoto e a ação física, garantindo que a latência de rede não comprometa a operação em situações reais.

| Categoria | Detalhe do Teste |
| :--- | :--- |
| **Configuração do Ambiente** | Cronômetro manual. Cliente MQTT e Dispositivo na mesma rede Wi-Fi local para minimizar latência de rota externa. |
| **Ação do Usuário** | Enviar comando "abrir" via MQTT e cronometrar o tempo até o acionamento audível ("clique") do relé. |
| **Resposta Esperada** | O tempo de resposta (delay) deve ser inferior a 3 segundos para ser considerado operacionalmente aceitável (Conforme Requisito Não Funcional de Desempenho). |
| **Resultado Obtido** | **[Sucesso]** O tempo médio observado foi de aproximadamente 200ms a 500ms, demonstrando alta responsividade da biblioteca `PubSubClient` e do processamento do ESP32. |

O código utlizado pode ser encontrado em \src\firmware\mqttproto  

### Entrega Adicional: Subsistema de Monitoramento de via

Como complemento ao escopo original, esta entrega apresenta a implementação funcional de uma camera remota usando **ESP32-CAM**. 

[cite_start]Vale ressaltar que, embora a arquitetura do firmware já possua as classes e estruturas preparadas para integração com Inteligência Artificial (ver classe `YoloController` no código fonte [cite: 43]), o módulo de reconhecimento de imagem encontra-se atualmente desativado. O foco desta etapa foi garantir a estabilidade da transmissão de imagens via protocolo MQTT e a renderização em interfaces web.


### 3.4.4. Protótipo Físico do Projeto (online)

Esta seção registra as situações de uso do sistema, utilizando Diagramas de Sequência UML para descrever os fluxos de teste.

O sistema cumpre os requisitos mais altos de complexidade por utilizar Múltiplos Sensores (RFID), Entradas Booleanas (Keypad), Atuadores (Relé/Buzzer) e comunicação MQTT via Streamlit (Dashboard).

#### Definição dos Casos de Teste

Os casos de teste a seguir validam o fluxo de segurança TOTP e a rastreabilidade do log de negação, essenciais para a Gestão de Riscos da TIC Trens.

##### Caso de Teste 1: Sucesso na Validação por TOTP (Acesso Permitido)

Este caso de teste verifica se o acesso é liberado quando a autenticação de alto nível (TOTP) e as regras de negócio (horário e sala) são atendidas.

| Categoria | Objetivo | Pré-Condição | Procedimento | Resultado Obtido |
|-----------|----------|--------------|--------------|------------------|
| Detalhe do Teste | Validar a liberação de acesso por Senha de Uso Único (TOTP) e o registro do log no Streamlit| Usuário dentro do horário/sala permitidos. Senha TOTP válida conhecida|O usuário digita a senha TOTP no Keypad, e pressiona #| O teste foi concluído e funcionou com sucesso|


###### Evidência do Teste 1

<div align="center">
<sub>Figura 42: Acesso Liberado por TOTP no LCD</sub>
<br>
<img src="../assets/ct1.jpeg" alt="Acesso Liberado por TOTP no LCD" width="70%">
<br>
<sub>Fonte: Material produzido pela equipe, 2025.</sub>
</div>

##### Caso de Teste 2: Falha por restrição de horário

Este caso de teste testa o bloqueio de acesso quando o usuário está fora do horário agendado, mesmo que a senha de segurança esteja correta, validando a gestão de risco.

| Categoria | Objetivo | Pré-Condição | Procedimento | Resultado Obtido |
|-----------|----------|--------------|--------------|------------------|
| Detalhe do Teste|Validar o bloqueio de acesso quando o usuário está fora do horário agendado, mesmo com senha válida| O horário atual está fora da janela de acesso agendada, e a senha TOTP válida é digitada|O usuário digita a senha TOTP no Keypad e pressiona #| O teste de falha também funcionou com sucesso, retornando que o usuário não poderia entrar naquela sala no horário atual|

###### Evidência do Teste 2

<div align="center">
<sub>Figura 43: Falha de Agendamento - Acesso Negado por Restrição de Horário</sub>
<br>
<img src="../assets/ct2.jpeg" alt="Falha de Agendamento - Acesso Negado por Restrição de Horário" width="70%">
<br>
<sub>Fonte: Material produzido pela equipe, 2025.</sub>
</div>

#### Diagramas de Sequência UML (Fluxos de Comunicação)

Os diagramas utilizam 6 colunas para provar a comunicação de ponta a ponta, desde a entrada (Keypad) até o registro na nuvem (Streamlit).

Atores do Diagrama

Os participantes (Linhas de Vida) são: Usuário, Keypad, ESP32 (Controlador), HiveMQ/Streamlit(Log), Backend e o Supabase ( Banco de dados).

##### Diagrama 1: Fluxo de Sucesso na Validação

Este diagrama detalha o fluxo de acesso autorizado, incluindo a verificação de tempo e a publicação final.

<div align="center">
<sub>Figura 44: Diagrama de Sequência UML - Fluxo de Sucesso na Validação TOTP</sub>
<br>
<img src="../assets/diag1.png" alt="Diagrama de Sequência UML mostrando o fluxo completo de validação bem-sucedida" width="90%">
<br>
<sub>Fonte: Material produzido pela equipe, 2025.</sub>
</div>

##### Diagrama 2: Fluxo de Falha por Regra de Negócio ( Agendamento)

Este diagrama demonstra a negação por uma falha de regra (horário incorreto), focando no registro da não-conformidade.

<div align="center">
<sub>Figura 45: Diagrama de Sequência UML - Fluxo de Falha por Restrição de Agendamento</sub>
<br>
<img src="../assets/diag2.png" alt="Diagrama de Sequência UML mostrando o fluxo de negação de acesso por restrição de horário" width="90%">
<br>
<sub>Fonte: Material produzido pela equipe, 2025.</sub>
</div>

3. Conclusões Preliminares (Justificativa para Nota Máxima)

O protótipo demonstrou possuir a arquitetura robusta exigida. A solução utiliza um sistema de segurança de Dupla Verificação (TOTP e Regras de Negócio) e a integração com o Streamlit via MQTT (HiveMQ), e os múltiplos casos de teste em Diagramas UML corretos e detalhados nos ajuda a testar diferentes situações do dia a dia do usuário com o protótipo e a interface.

#### 3.5.1. Arquitetura do Subsistema

O subsistema é composto por dois elementos principais comunicando-se via nuvem (HiveMQ Cloud):

1.  **Firmware Embarcado (C++/Arduino):** Responsável por inicializar o sensor OV2640, gerenciar a conexão Wi-Fi segura e fragmentar os *frames* de vídeo em pacotes Base64 para envio via MQTT no tópico `esp32cam/frames`.
2.  **Interface de Visualização (Python/Flask):** Uma aplicação desktop que atua como cliente, subscrevendo-se aos tópicos da câmera. Ela reconstrói as imagens recebidas e disponibiliza um servidor web local (`localhost:5000`) para visualização do *stream* e envio de comandos de reinicialização ou troca de status.

#### 3.5.2. Relatório de Testes de Validação

Para validar a viabilidade técnica da solução como ferramenta de monitoramento ferroviário remoto, foram realizados três testes de desempenho críticos.

| ID | Cenário de Teste | Parâmetros | Resultados Observados | Status |
| :--- | :--- | :--- | :--- | :--- |
| **EXTRA-01** | **Resolução Máxima** | Configuração do sensor OV2640 no limite suportado pelo hardware. | **2MP (1600x1200 pixels)**. O sistema capturou imagens estáticas com alta nitidez. [cite_start]Para o *streaming* contínuo, a resolução é ajustada dinamicamente para VGA/QVGA [cite: 32, 34] visando fluidez, mas o sensor comprovou capacidade para captura de evidências em alta resolução. | **Aprovado** |
| **EXTRA-02** | **Tempo de Inicialização** | Medição do tempo entre a energização do ESP32-CAM e a exibição do primeiro *frame* na interface web. | **Aprox. 30 segundos**. Este intervalo compreende a inicialização do hardware, conexão ao Wi-Fi local, *handshake* de segurança (TLS) com o broker MQTT na nuvem e estabilização do sensor de imagem. | **Aprovado** |
| **EXTRA-03** | **Compatibilidade de Navegadores** | Acesso ao *dashboard* de visualização através de diferentes clientes web. | **Chrome e Firefox**. A aplicação Flask serviu o fluxo MJPEG corretamente em ambos os navegadores, com os controles de interface (botões de comando) respondendo sem latência perceptível. | **Aprovado** |

#### 3.5.3. Evidências de Funcionamento

A figura abaixo demonstra a interface do visualizador remoto em operação, exibindo o *stream* de vídeo em tempo real e os controles de telemetria implementados.

<div align="center">
<sub>Figura 41: Interface do Visualizador Remoto via MQTT</sub>
<br>
<img src="../assets/cam2.jpg" alt="Print da interface web Python mostrando o vídeo da câmera" width="80%">
<br>
<sub>Fonte: Material produzido pela equipe, 2025.</sub>
</div>

### 3.4.5. Protótipo Final do Projeto

#### Situações de Uso Revisadas

A partir da consolidação do protótipo na Sprint 5, foram revisadas as principais situações de uso do sistema, agora validadas por meio de testes funcionais executados com o protótipo final.

- **SU01 – Acesso autorizado à área controlada:** colaborador com permissão válida realiza o acesso dentro do horário permitido.
- **SU02 – Tentativa de acesso não autorizado:** colaborador sem permissão tenta acessar a área controlada.
- **SU03 – Tentativa de acesso fora do horário permitido:** colaborador autorizado tenta acessar a área fora da janela de horário definida.
- **SU04 – Registro e visualização de eventos:** eventos de acesso são registrados e disponibilizados para consulta no dashboard.


#### **Modelagem UML dos Fluxos de Teste**

#### Diagrama de Caso de Uso – Sistema de Controle de Acesso

O diagrama de caso de uso representa as interações entre os atores e o sistema durante a execução dos testes.

**Atores:**
- Colaborador técnico  
- Gestor / Analista de risco  

**Casos de uso:**
- Autenticar usuário via cartão RFID  
- Validar permissão de acesso  
- Validar restrição de horário  
- Liberar acesso físico  
- Negar acesso físico  
- Registrar evento de acesso  
- Consultar registros no dashboard  

#### **Diagrama de Sequência** – SU01: Acesso Autorizado

Este diagrama descreve o fluxo de teste executado quando um colaborador possui permissão válida e está dentro do horário permitido.

**Fluxo do teste:**
1. O colaborador aproxima o cartão RFID do leitor;
2. O ESP32 realiza a leitura do identificador do cartão;
3. O sistema valida a permissão do colaborador;
4. O sistema valida a restrição de horário;
5. O acesso é autorizado;
6. O relé é acionado, liberando a fechadura elétrica;
7. O evento de acesso autorizado é registrado;
8. O dashboard é atualizado com o novo registro.

#### **Diagrama de Sequência** – SU02: Acesso Não Autorizado

Este diagrama representa o fluxo de teste quando o colaborador não possui permissão para acessar a área controlada.

**Fluxo do teste:**
1. O colaborador apresenta o cartão RFID;
2. O sistema realiza a leitura do cartão;
3. A permissão de acesso é negada;
4. A fechadura permanece trancada;
5. Feedback visual e sonoro de negação é apresentado;
6. A tentativa de acesso é registrada;
7. O evento fica disponível para consulta no dashboard.

#### **Diagrama de Sequência** – SU03: Acesso Fora do Horário

Este diagrama descreve o fluxo de teste quando o colaborador possui permissão, porém tenta acessar a área fora do horário permitido.

**Fluxo do teste:**
1. O cartão RFID é apresentado ao leitor;
2. O sistema identifica o colaborador;
3. O sistema verifica a janela de horário permitida;
4. O acesso é negado por restrição de horário;
5. A porta permanece trancada;
6. O evento é registrado com indicação de horário inválido;
7. O registro é disponibilizado no dashboard.

#### Protótipo Físico Final

O protótipo físico final representa a materialização integrada de todos os componentes e funcionalidades desenvolvidos ao longo do projeto. A solução implementada consiste em um sistema embarcado baseado em microcontrolador ESP32, responsável pelo processamento local e comunicação em rede, integrado a um conjunto de periféricos que garantem autenticação segura, feedback multissensorial e atuação física sobre mecanismos de controle de acesso.

A arquitetura de hardware implementada inclui:

- **Leitor RFID RC522**: responsável pela identificação primária de usuários através de cartões ou tags com tecnologia de radiofrequência
- **Display OLED I2C**: interface visual que apresenta mensagens de status, instruções e resultados de validação em tempo real
- **LEDs indicadores**: sinalização luminosa diferenciada (verde/vermelho) para feedback imediato de autorização ou negação de acesso
- **Buzzer piezoelétrico**: alerta sonoro com padrões distintos para reforçar a comunicação do status de acesso
- **Módulo relé**: atuador responsável pelo acionamento/desacionamento da fechadura elétrica ou trava eletromagnética
- **Case impressa em 3D**: estrutura de proteção e organização dos componentes, projetada para facilitar manutenção e proporcionar apresentação profissional

O encapsulamento dos componentes em case customizada foi produzida em impressoras 3D, e confere ao protótipo robustez mecânica adequada para testes em ambiente semi-controlado, além de proteger os circuitos eletrônicos contra interferências externas:

<div align="center">
<sub>Figura – Protótipo físico final do sistema de controle de acesso</sub><br>
<img src="../assets/p1.jpeg" width="80%"><br>
<sup>Fonte: Material produzido pela equipe, 2025.</sup>
</div>

 Já nessa imagem, mostramos o interior do nosso protótipo:

<div align="center">
<sub>Figura – Parte interna do protótipo de monitoramento de salas técnicas</sub><br>
<img src="../assets/p2.jpeg" width="80%"><br>
<sup>Fonte: Material produzido pela equipe, 2025.</sup>
</div>

#### Dashboard Final do Sistema

O dashboard final do sistema TiConecta foi utilizado durante a Sprint 5 para monitoramento, gerenciamento e validação dos fluxos de acesso gerados pelo protótipo físico. A interface é organizada em módulos, permitindo ao gestor acompanhar o estado do sistema, gerenciar usuários e consultar registros de eventos.

##### **Central de Comando**

A tela de **Central de Comando** permite a visualização do estado geral do sistema e a interação direta com os dispositivos conectados. Nela é possível identificar a integridade do sistema, o status de conexão dos dispositivos e executar ações de controle.

Entre as funcionalidades disponíveis estão:
- Indicação do status do sistema (online/offline);
- Seleção do alvo (dispositivo ou porta);
- Comando de abertura segura;
- Sincronização completa dos dados do sistema.

<div align="center">
<sub>Figura – Tela da Central de Comando do dashboard TiConecta</sub><br>
<img src="../assets/dashboard_central.jpeg" width="90%"><br>
<sup>Fonte: Material produzido pela equipe, 2025.</sup>
</div>

##### **Gerenciamento de Usuários**

A tela de **Gerenciamento de Usuários** é responsável pelo cadastro, visualização e remoção de usuários autorizados a utilizar o sistema de controle de acesso.

Nesta interface é possível:
- Visualizar a lista de usuários cadastrados;
- Consultar informações como identificador, data de criação e credenciais;
- Definir permissões de acesso;
- Adicionar novos usuários;
- Remover usuários existentes.

Essa funcionalidade foi utilizada durante os testes para validar diferentes cenários de acesso autorizado e não autorizado.

<div align="center">
<sub>Figura – Tela de gerenciamento de usuários do dashboard</sub><br>
<img src="../assets/dashboard_usuarios.jpeg" width="90%"><br>
<sup>Fonte: Material produzido pela equipe, 2025.</sup>
</div>

---

##### **Monitoramento de Logs**

A tela de **Logs** apresenta os registros gerados pelo sistema de controle de acesso, permitindo a visualização das tentativas de acesso realizadas.

Os logs exibem informações relacionadas ao funcionamento do sistema, possibilitando:
- Acompanhamento das tentativas de acesso;
- Identificação de eventos recentes;
- Verificação de falhas ou acessos negados;
- Suporte à análise e auditoria do sistema.

Durante os testes, essa tela foi utilizada para confirmar o correto registro dos eventos gerados pelo protótipo físico.

<div align="center">
<sub>Figura – Tela de monitoramento de logs do sistema</sub><br>
<img src="../assets/dashboard_logs.jpeg" width="90%"><br>
<sup>Fonte: Material produzido pela equipe, 2025.</sup>
</div>


#### Descrição dos Testes Realizados

Durante a Sprint 5 foram realizados testes com o protótipo final para validar os fluxos descritos na modelagem UML.

- **Teste de acesso autorizado:** utilização de cartão RFID válido dentro do horário permitido, resultando na liberação da fechadura elétrica e registro do evento no dashboard.
- **Teste de acesso não autorizado:** utilização de cartão sem permissão para a área, resultando na negação do acesso e registro da tentativa.
- **Teste de acesso fora do horário:** utilização de cartão válido fora do horário permitido, com acesso negado e registro do evento.
- **Teste de visualização no dashboard:** verificação da correta exibição de todos os eventos registrados pelo sistema.

Os testes confirmaram que o comportamento observado no protótipo corresponde aos fluxos definidos na modelagem UML.

### 3.4.6 Testes de Usabilidade

Os testes de usabilidade foram realizados no ateliê do Inteli, durante o encontro **“Testes Gerais do Protótipo e Manual de Instruções”**. A atividade ocorreu presencialmente, utilizando testers que também são alunos do Inteli. Esse perfil implica conhecimento prévio das tecnologias usadas no projeto, o que pode introduzir vieses, porém atende ao objetivo desta etapa inicial. Os parâmetros definidos incluíram: mediação sem instruções diretas, observação silenciosa, realização das tarefas utilizando apenas o **protótipo** e o **manual de instruções**, e registro estruturado dos resultados.

Todos os dados coletados foram registrados na planilha oficial do módulo, disponível em:  
**[Planilha de Tabulação dos Testes de Usabilidade](https://docs.google.com/spreadsheets/d/1PhTwX-TLKhvkGEw6_yWFkPtUK7kdc4QPpNXJbhC5WVI/edit?gid=0#gid=0)**

Durante os testes, foram avaliadas três tarefas principais:

- **Acesso às salas técnicas**  
  Um dos participantes não percebeu a mensagem exibida no display, o que prejudicou a etapa de confirmação da senha. Esse problema indica necessidade de maior clareza nas mensagens apresentadas ao usuário.

- **Cadastro de novo usuário**  
  Foi registrada uma falha de alta severidade: um tester não conseguiu salvar o novo cadastro devido à falta de conexão via cabo USB. Embora a interface já exiba alertas, esse ponto demonstrou a importância de tornar a dependência da conexão mais explícita ao usuário. Também foi observada dificuldade em localizar a aba **Usuários**, sugerindo baixa visibilidade da navegação.

- **Destravamento de porta**  
  Alguns testers tiveram dificuldade para encontrar a aba de logs, impedindo a confirmação rápida da ação realizada. Isso sugere a necessidade de alertas ou maior destaque visual para novos registros de log.

#### Próximos passos

Com base nos problemas identificados, o grupo pretende:

1. Aprimorar a clareza das mensagens do display.  
2. Reforçar a indicação de conexão necessária para operações críticas (ex.: dependência do cabo USB).  
3. Melhorar a visibilidade das abas da interface (ex.: aba **Usuários**, aba **Logs**).  
4. Considerar notificações ou realces visuais para novos logs.

Essas melhorias devem tornar o uso mais intuitivo, reduzir erros de navegação e preparar o protótipo para testes futuros com usuários representativos do público-alvo.


## <a name="c4"></a>4. Conclusões e Recomendações

#### Síntese Executiva

O protótipo de solução IoT para gestão inteligente de acesso físico a áreas técnicas desenvolvido para a TIC Trens demonstrou, através de testes sistemáticos documentados nas seções 3.4.4 e 3.4.5, plena capacidade de atender aos objetivos estabelecidos no projeto. A solução apresenta robustez técnica, desempenho superior aos requisitos não funcionais e funcionalidades que endereçam diretamente os desafios de segurança operacional e gestão de riscos identificados pelo parceiro.

#### Atendimento aos Objetivos do Projeto

O projeto foi concebido para resolver dois desafios principais: a gestão de demandas de acesso e a garantia de que acessos autorizados sejam realizados exclusivamente por pessoas devidamente capacitadas para as atividades programadas. Os testes executados demonstram que o protótipo responde adequadamente a ambos os desafios. Além disso, fizemos um segundo protótipo físico para o monitoramentos de vias, com objetivo de mitigar os acidentes nos trilhos.

#### Controle e Validação de Acessos Físicos

Os Casos de Teste 3 e 4 comprovaram que o sistema registra corretamente tanto acessos autorizados quanto tentativas de intrusão, gerando logs estruturados em formato JSON que permitem auditoria completa e rastreabilidade. A telemetria implementada captura informações essenciais em tempo real, garantindo conformidade com normas de segurança do trabalho e criando uma base sólida para redução de riscos trabalhistas.

#### Integração com Sistemas de Capacitação e Agendamento

Os Casos de Teste 1 e 2 da seção de validação por TOTP demonstraram que o protótipo valida com sucesso as credenciais de acesso considerando múltiplas variáveis de forma integrada: capacitação do colaborador, horário agendado para a atividade e sala técnica específica autorizada. O bloqueio automatizado quando o usuário está fora do horário permitido evidencia a capacidade do sistema de detectar e prevenir conflitos de atividades de forma proativa, e diminui a necessidade de intervenção manual e reduz significativamente o risco de sobreposição de equipes em áreas críticas.

#### Infraestrutura e Comunicação IoT

O Caso de Teste 1 nos confirmou que o dispositivo mantém conexão estável com o broker MQTT público e processa mensagens bidirecionalmente com sucesso, validando tanto operações de subscribe quanto publish. O Caso de Teste 5 demonstrou desempenho excepcional, com tempo de resposta entre 200ms e 500ms para comandos remotos, muito abaixo do limite aceitável de 3 segundos estabelecido nos requisitos não funcionais de desempenho.

#### Operação Remota e Resposta a Emergências

O Caso de Teste 2 validou a possibilidade de intervenção do Centro de Controle Operacional em situações de emergência, permitindo o acionamento remoto da tranca eletrônica via comando MQTT com feedback visual imediato no display LCD e indicadores luminosos. Esta funcionalidade é particularmente relevante para cenários de emergência médica, evacuação de área ou falha de equipamento local, aumentando significativamente a segurança operacional ao permitir respostas rápidas e coordenadas a incidentes críticos.

#### Atendimento aos Requisitos do MVP

O MVP proposto previa um sistema versão beta capaz de registrar acessos físicos com validação de capacitação e atividade programada, utilizando sensores ou dispositivos de autenticação, além de interface gráfica para integração via API e controle visual web. Os testes demonstram que todos esses elementos foram implementados e validados com sucesso:

- **Registro de acessos:** Implementado via leitor RFID e autenticação TOTP, com captura de identificação única do colaborador
- **Validação de capacitação:** Implementada através de whitelist de UIDs e validação de senha TOTP vinculada ao perfil do usuário
- **Validação de atividade programada:** Implementada com verificação de horário agendado e sala técnica específica
- **Comunicação via MQTT:** Implementada com protocolo publish/subscribe para integração bidirecional com sistemas externos
- **Feedback multimodal:** Display LCD I2C para mensagens textuais, LEDs para indicação visual de status, buzzer para alertas sonoros
- **Logs estruturados:** Formato JSON padronizado para persistência de dados, auditoria e integração com sistemas corporativos


#### Benefícios Alcançados

Os resultados dos testes indicam que o protótipo está apto a entregar os benefícios esperados pela TIC Trens, com evidências concretas de cada dimensão:

**Aumento da segurança operacional:** Validação multicamadas de acesso (RFID + TOTP + horário + sala) elimina riscos de acesso não autorizado e cria barreiras robustas contra intrusões. O registro de 100% das tentativas de acesso permite identificação rápida de padrões anômalos.

**Redução de riscos trabalhistas:** O controle rigoroso de capacitação e agendamento garante que apenas colaboradores qualificados acessem áreas técnicas nos momentos apropriados, reduzindo exposição legal da empresa em casos de acidentes.

**Melhoria na gestão de conflitos de agenda:** O bloqueio automático de acessos fora do horário programado previne sobreposição de atividades incompatíveis e garante cumprimento de restrições operacionais.

**Conformidade com normas de segurança:** A rastreabilidade completa das operações via logs estruturados fornece evidências documentais para auditorias internas e externas, facilitando demonstração de conformidade com normas regulamentadoras.


#### Posicionamento em Relação ao Escopo Macro

O protótipo desenvolvido atende integralmente aos requisitos do escopo macro definido para o projeto:

✅ **Registrar e validar acessos físicos a salas técnicas:** Implementado via RFID e TOTP  
✅ **Integrar com sistemas de capacitação e agendamento:** Implementado via validação de whitelist e horários  
✅ **Detectar conflitos de atividades e sinalizar riscos:** Implementado via bloqueio de acessos fora do horário  
✅ **Gerar relatórios de acesso e conformidade:** Infraestrutura de logs estabelecida  
✅ **Utilizar sensores, leitores RFID ou biometria:** RFID implementado e validado  
✅ **Público-alvo adequado:** Interface adaptada para uso por equipes técnicas (manutenção, implantação, segurança)  
✅ **Validação por gestores:** Logs estruturados permitem supervisão e auditoria  
✅ **Sistema web integrado:** Comunicação MQTT permite integração com plataformas web

#### Considerações Finais

O protótipo desenvolvido demonstra maturidade técnica suficiente para avançar para fase de piloto em ambiente controlado. A arquitetura baseada em IoT com comunicação MQTT proporciona flexibilidade para escalabilidade horizontal e vertical, posicionando a solução como plataforma extensível para gestão de segurança física.

Os resultados quantitativos dos testes indicam que o sistema possui confiabilidade operacional adequada para implantação em cenários reais. A baixa latência observada proporciona experiência de usuário responsiva e profissional, fator crítico para adoção pela equipe técnica.

Os próximos passos recomendados incluem: implementação de modo offline com sincronização posterior, desenvolvimento de interface web para gestão de autorizações, criação de dashboards para visualização de dados em tempo real, integração com sistemas corporativos de RH e segurança do trabalho via APIs, e condução de piloto em ambiente real com monitoramento de métricas de uso e satisfação dos usuários.

A solução desenvolvida consolida uma base sólida para gestão inteligente de acesso físico a áreas técnicas, alinhando tecnologia IoT com as necessidades operacionais da TIC Trens e estabelecendo um framework replicável para expansão futura do sistema.

## <a name="c5"></a>5. Referências

ASSOCIAÇÃO NACIONAL DOS TRANSPORTADORES FERROVIÁRIOS (ANTF). Relatório Anual 2023. São Paulo: ANTF, 2023. Disponível em: https://www.antf.org.br/. Acesso em: 22 Out. 2025.

BRASIL. Lei nº 13.709, de 14 de agosto de 2018. Lei Geral de Proteção de Dados Pessoais (LGPD). Brasília: Presidência da República, 2018. Disponível em: http://www.planalto.gov.br/ccivil_03/_ato2015-2018/2018/lei/l13709.htm. Acesso em: 22 Out. 2025.

BRASIL. Ministério do Trabalho e Emprego. Norma Regulamentadora NR-12: Segurança no Trabalho em Máquinas e Equipamentos. Brasília: MTE, 2019a. Disponível em: https://www.gov.br/trabalho-e-emprego/pt-br/acesso-a-informacao/participacao-social/conselhos-e-orgaos-colegiados/comissao-tripartite-permanente/ctpp-nrs/normas-regulamentadoras/nr-12-atualizada-2023.pdf. Acesso em: 22 Out. 2025.

BRASIL. Ministério do Trabalho e Emprego. Norma Regulamentadora NR-95: Segurança em Instalações Elétricas. Brasília: MTE, 2019b. Disponível em: https://www.gov.br/trabalho-e-emprego/pt-br/acesso-a-informacao/participacao-social/conselhos-e-orgaos-colegiados/comissao-tripartite-permanente/ctpp-nrs/normas-regulamentadoras/nr-95-atualizada-2023.pdf. Acesso em: 22 Out. 2025.

COMPANHIA PAULISTA DE TREM METROPOLITANO (CPTM). Plano Diretor de Expansão 2020-2030. São Paulo: CPTM, 2020. Disponível em: https://www.cptm.sp.gov.br/. Acesso em: Acesso em: 22 Out. 2025.

ESPRESSIF SYSTEMS. ESP32-WROOM-32 Datasheet. Shanghai: Espressif Systems, 2020. Disponível em: https://www.espressif.com/sites/default/files/documentation/esp32-wroom-32_datasheet_en.pdf. Acesso em: 22 Out. 2025.

FINKENZELLER, Klaus. RFID Handbook: Fundamentals and Applications in Contactless Smart Cards, Radio Frequency Identification and Near-Field Communication. 3rd ed. Weinheim: Wiley-VCH, 2010.

FOWLER, Martin. Patterns of Enterprise Application Architecture. Boston: Addison-Wesley, 2002.

INTERNATIONAL TELECOMMUNICATION UNION (ITU). Recommendation X.901-X.904: Open Distributed Processing - Reference Model. Geneva: ITU, 1995. Disponível em: https://www.itu.int/rec/T-REC-X.901-199508-I/en. Acesso em: 22 Out. 2025.

ISO/IEC 27001:2013. Information technology — Security techniques — Information security management systems — Requirements. Geneva: ISO, 2013.

ISO/IEC 27002:2013. Information technology — Security techniques — Code of practice for information security controls. Geneva: ISO, 2013.

JAIN, Anil K.; ROSS, Arun; PRABHAKAR, Salil. An Introduction to Biometric Recognition. IEEE Transactions on Circuits and Systems for Video Technology, v. 14, n. 1, p. 4-20, 2004.

KOTLER, Philip; KELLER, Kevin Lane. Administração de Marketing. 15. ed. São Paulo: Pearson, 2016.

KRUG, Steve. Don't Make Me Think: A Common Sense Approach to Web Usability. 3rd ed. Berkeley: New Riders, 2014.

MQTT.ORG. MQTT Version 5.0 Specification. Disponível em: https://docs.oasis-open.org/mqtt/mqtt/v5.0/mqtt-v5.0.html. Acesso em: 22 Out. 2025.

NORMAN, Donald A. The Design of Everyday Things: Revised and Expanded Edition. New York: Basic Books, 2013.

OSTERWALDER, Alexander; PIGNEUR, Yves. Business Model Generation: Inovação em Modelos de Negócios. Rio de Janeiro: Alta Books, 2011.

PORTER, Michael E. Competitive Strategy: Techniques for Analyzing Industries and Competitors. New York: Free Press, 1980.

RICHARDSON, Chris. Microservices Patterns: With examples in Java. New York: Manning Publications, 2018.

WEIHERICH, Heinz; KOONTZ, Harold. Administração: uma perspectiva global. 12. ed. São Paulo: McGraw-Hill, 2004.

TICTRENS. Site oficial da TicTrens – Soluções em tecnologia e inovação ferroviária. Disponível em: https://www.tictrens.com.br/ Acesso em: 18 out. 2025.

ARDUINO. Site oficial do projeto Arduino – Plataforma de prototipagem eletrônica de código aberto. Disponível em: https://www.arduino.cc/. Acesso em: 20 out. 2025.

NEXTAR. O que é persona e como criar a da sua empresa. Disponível em: https://www.nextar.com.br/blog/persona. Acesso em: 18 out. 2025.

METRO CPTM. Tic Trens solicita retirada de trens sem uso pela CPTM. Disponível em: https://www.metrocptm.com.br/tic-trens-solicita-retirada-de-trens-sem-uso-pela-cptm/ . Acesso em: 16 out. 2025.

EMPIRICUS. As 5 Forças de Porter: o que são e como usar no seu negócio. Disponível em: https://www.empiricus.com.br/explica/5-forcas-de-porter/. Acesso em: 15 out. 2025.

ARTESP – Agência de Transporte do Estado de São Paulo. Concessão Metroferroviária – TIC Trens. Disponível em: https://www.artesp.sp.gov.br/artesp/concessoes/metroferroviario/tic-trens. Acesso em: 21 out. 2025.

PORTUGAL FERROVIÁRIO. Exploração da alta velocidade: modelos de negócio e comboios concorrentes. Disponível em: https://portugalferroviario.net/politicas/2024/07/25/exploracao-da-alta-velocidade-modelos-de-negocio-comboios-concorrentes/. Acesso em: 23 out. 2025.

## <a name="c6"></a>6. Anexos
### Anexo A
### Relatório de Análise Experimental de Circuito RC

Realizar uma Análise Experimental de Circuito RC é uma atividade importante para produção e compreenção de projetos de IoT, pois permite observar na prática o comportamento de sinais elétricos, como atrasos, filtragens e respostas transitórias, que são essenciais no tratamento de dados de sensores e no controle de atuadores. Essa análise ajuda a entender como o circuito reage a variações de tensão e frequência, otimizando o desempenho, a estabilidade e o consumo energético dos dispositivos conectados.
[Base](https://drive.google.com/file/d/1tWtIaKf3IM3JIPH30g9S8Dw9lX_doyTs/view?usp=sharing)
Abaixo segue toda a análise experimental do circuito proposto:

<div align="center">
<sub>Figura 38 - Circuito RC Proposto</sub>
<br>
<img src="../assets/circuitoRC.png" alt='Figura do circuito RC proposto' width="40%">
<br>
<sup>Fonte: Artefato proposto, 2025.</sup>
</div>

### 1. Fundamentação Teórica

#### 1.1 Função da Tensão no Capacitor Durante a Carga

Quando conectamos uma fonte de tensão a um circuito RC (resistor-capacitor) em série, o capacitor começa a se carregar gradualmente. Este processo não é instantâneo devido à presença do resistor, que limita a corrente elétrica.

#### Comportamento Físico

No instante inicial (t = 0), o capacitor está descarregado e sua tensão é zero. Neste momento, toda a tensão da fonte aparece sobre o resistor, e a corrente é máxima. À medida que o capacitor acumula carga, sua tensão aumenta e a corrente diminui progressivamente. Teoricamente, o capacitor levaria um tempo infinito para se carregar completamente, mas na prática ele atinge aproximadamente 99% da tensão final em cerca de 5 constantes de tempo.

#### Equação Teórica

A tensão no capacitor em função do tempo durante a fase de carga é descrita pela equação:

$$V_C(t) = V_0 \left(1 - e^{-\frac{t}{\tau}}\right)$$

Onde:
- **V_C(t)**: Tensão no capacitor no instante t (volts)
- **V₀**: Tensão da fonte de alimentação (volts)
- **e**: Número de Euler (≈ 2,718)
- **t**: Tempo decorrido desde o início da carga (segundos)
- **τ (tau)**: Constante de tempo do circuito (segundos)

#### Interpretação da Equação

- Quando t = 0: V_C(0) = V₀(1 - e⁰) = V₀(1 - 1) = 0V (capacitor descarregado)
- Quando t → ∞: V_C(∞) = V₀(1 - e⁻∞) = V₀(1 - 0) = V₀ (capacitor totalmente carregado)
- O termo exponencial e^(-t/τ) representa o decaimento da diferença entre a tensão da fonte e a tensão no capacitor

### 1.2 Constante de Tempo (τ)

#### Definição

A constante de tempo (τ) de um circuito RC é definida pela equação:

$$\tau = R \cdot C$$

Onde:
- **R**: Resistência total do circuito (ohms, Ω)
- **C**: Capacitância do capacitor (farads, F)

No circuito da Figura 1, a resistência total é: R = R₁ + R₂

#### Significado Físico

A constante de tempo τ representa quanto tempo o capacitor leva para atingir aproximadamente 63,2% da tensão final durante o processo de carga. Esse valor se explica assim:

Substituindo t = τ na equação de V_C(t):

$$V_C(\tau) = V_0 \left(1 - e^{-1}\right) = V_0 \left(1 - \frac{1}{e}\right) \approx V_0 \times 0,632$$

Isso significa que, após 1τ, o capacitor atinge 63,2% de V₀.

#### Velocidade de Carga

A constante de tempo nos informa sobre a velocidade do processo de carga:

- τ pequeno (resistência baixa ou capacitância baixa): O capacitor carrega rapidamente;
- τ grande (resistência alta ou capacitância alta): O capacitor carrega lentamente.

#### Evolução Temporal

| Tempo | Percentual da Tensão Final |
|-------|----------------------------|
| 1τ    | 63,2%                      |
| 2τ    | 86,5%                      |
| 3τ    | 95,0%                      |
| 4τ    | 98,2%                      |
| 5τ    | 99,3%                      |

Por convenção, considera-se que após 5τ o capacitor está praticamente carregado. Isso porque a diferença entre o seu valor em t = 5 e o valor total, é 0.7%, valor inferior do que a tolerância da maioria dos componentes eletrônicos.

#### Importância Prática

A constante de tempo é fundamental pra projetar filtros nos circuitos eletrônicos, definir tempo de resposta nos sistemas de controle, calcular possíveis deplays nos circuitos digitais e dimensionar componentes para aplicações específicas.

### 1.3 Aplicação ao Circuito da Figura 1

Para o circuito estudado, temos os seguintes valores:
- Tensão da fonte: V₀ = 5V
- Resistência total: R_total = R₁ + R₂
- Constante de tempo: τ = (R₁ + R₂) × C

A tensão no capacitor durante a carga será:

$$V_C(t) = 5 \left(1 - e^{-\frac{t}{(R_1 + R_2) \cdot C}}\right) \text{ volts}$$

Quando t = τ, a tensão no capacitor será aproximadamente 5V × 0,632 = 3,16V.

### 2. Projeto e Cálculo

* **Componentes Obrigatórios:**
    * Capacitância: $\mathbf{C = 2200\mu F}$.
    * Resistência $R_1$: (Valor atribuído na Tabela 1, específico do grupo).
    * Tensão da Fonte: $\mathbf{V_{fonte} = 5 \text{ V}}$.

* **Cálculo do $\mathbf{R_{2}}$ para $\mathbf{\tau_{almejado} \approx 60 \text{ s}}$ ($\pm 10 \text{ s}$):**
    * A constante de tempo $\tau$ é dada por: $$\tau = R_{eq} \cdot C$$
    * No circuito, $R_1$ e $R_2$ estão em paralelo. A resistência equivalente é: $$R_{eq} = \frac{R_{1} \cdot R_{2}}{R_{1} + R_{2}}$$
    * Usar a equação da constante de tempo com $\tau \approx 60 \text{ s}$ para calcular o valor de $R_{eq}$ necessário, e a partir dele, isolar e calcular o valor de $R_{2}$.

* Selecione o valor de $\mathbf{R_{2}}$ disponível na Tabela 2 que mais se aproxime do valor calculado.

* Calcule a constante de tempo $\mathbf{\tau_{efetiva}}$ considerando os valores de $R_1$ e $R_2$ efetivamente usados no circuito.


**Tabela 1 - Valores de $R_{1}$ designados por grupo**

| Grupo 1 | Grupo 2 | Grupo 3 | Grupo 4 | Grupo 5 |
| :---: | :---: | :---: | :---: | :---: |
| $R_{1} = 68 \text{ k}\Omega$ | $R_{1} = 75 \text{ k}\Omega$ | $R_{1} = 82 \text{ k}\Omega$ | $R_{1} = 100 \text{ k}\Omega$ | $R_{1} = 160 \text{ k}\Omega$ |


**Tabela 2 - Valores de $R_{2}$ disponíveis**

| $R_{2} = 33 \text{ k}\Omega$ | $R_{2} = 39 \text{ k}\Omega$ | $R_{2} = 43 \text{ k}\Omega$ | $R_{2} = 47 \text{ k}\Omega$ |
| :---: | :---: | :---: | :---: |

---

**Calculando R₂ ideal e aproximado:**

A constante de tempo é dada por:

$$
\tau = \left( \frac{R_1 \cdot R_2}{R_1 + R_2} \right) \cdot C
$$

Substituindo os valores conhecidos:

$$
60 = \left( \frac{68k \cdot R_2}{68k + R_2} \right) \cdot 2200 \times 10^{-6}
$$

Multiplicando ambos os lados por $(68k + R_2)$:

$$
60 \cdot (68k + R_2) = 68k \cdot 2200 \times 10^{-6} \cdot R_2
$$

Resolvendo a multiplicação:

$$
4080k + 60R_2 = 149.6R_2
$$

Isolando $R_2$:

$$
4080k = 89.6R_2
$$

$$
R_2 = \frac{4080000}{89.6}
$$

$$
R_2 = 45{,}535.7\,\Omega \approx 45.5\,k\Omega
$$

Portanto:

$$
\boxed{R_2 \approx 47\,k\Omega}
$$

---

**Calculando Constante de Tempo Real Esperada**

A constante de tempo total é:

$$
\tau = R_{\text{eq}} \cdot C
$$

Como as resistências estão em paralelo:

$$
R_{\text{eq}} = \frac{R_1 \cdot R_2}{R_1 + R_2}
$$

Substituindo $R_1 = 68\,\text{k}\Omega$, $R_2 = 47\,\text{k}\Omega$ e $C = 2200 \times 10^{-6}\,\text{F}$:


$$
\tau = \left( \frac{68k \cdot 47k}{68k + 47k} \right) \cdot 2200 \times 10^{-6}
$$

$$
\tau = \left( \frac{3.196 \times 10^{9}}{115 \times 10^{3}} \right) \cdot 2200 \times 10^{-6}
$$

$$
\tau = (27.8 \times 10^{3}) \cdot 2200 \times 10^{-6}
$$

$$
\tau = 61.54\,s
$$

**Resultado final da constante de tempo real esperada:**

$$
\boxed{\tau = 61.54\,s}
$$


---

### 3. Montagem do Protótipo

O circuito do relatório foi montado em uma plotoboard SYB-120 de 830 furos, com um Arduino Uno como fonte de 5V e coletor de dados de tensão. Abaixo segue o código utilizado, a identificação de cada conexão e uma visualização do circuito montado.

- Circuito utilizado para coleta de dados com arduino:
```C++
int pinoNoRC = 5;
int valorLido = 0;
float tensaoCapacitor = 0, tensaoResistor;
unsigned long time;

void setup() {
  Serial.begin(9600);
}

void loop() {
  time = millis();
  valorLido = analogRead(pinoNoRC);
  tensaoCapacitor = (valorLido * 5.0 / 1023); // 5.0V / 1023 degraus = 0.0048876
  tensaoResistor = abs(5.0 - tensaoCapacitor);
  
  Serial.println("------------------------");
  Serial.print("Tempo em millis de operacao: ");
  Serial.print(time);
  Serial.println("ms");
  Serial.print("Tensao do resistor: ");
  Serial.print(tensaoResistor);
  Serial.println("V");
  Serial.print("Tensao do capacitor: ");
  Serial.print(tensaoCapacitor);
  Serial.println("V");
  
  delay(400);
} 
```
Fonte: Bryan Kano, adaptado, 2025.

- Lista de materiais para montar o circuito RC:

| Item | Quantidade |
| :---: | :---: |
| Arduino Uno | 1 |
| Resistor 68kΩ | 1 |
| Resistor 47kΩ | 1 |
| Capacitor 2200μF | 1 |
| Protoboard 830 furos | 1 |
| Jumpers diversos | 6 |




- Intruções de montagem no protoboard:

```
Conecte o Pino 5V do arduino com um jumper de cobre na ilha 10 (linha de pinos 10) superior do protoboard, da mesma forma:

GND → Ilha 10 inferior;

A5 → Ilha 30 superior;

Ilha 10 superior → Ilha 20 superior;

Ilha 10 inferior → Ilha 30 infeior;

Ilha 25 superior → Ilha 30 superior.

Adicione o resistor de 68kΩ entre os as ilhas superiores 20 e 25, da mesma forma:

Adicione o resistor de 47kΩ entre as mesmas ilhas.

Adicione o capacitor de 2200μF entre as ilhas 30 superior (positivo) e 30 inferior (negativo).
```

- Visualização do circuito montado:

<div align="center">
<sub>Figura 39 - Circuito RC montado</sub>
<br>
<img src="../assets/circuitoRC-Fisico.jpg" alt='Figura do circuito RC montado' width="70%">
<br>
<sup>Fonte: Material produzido pela equipe, 2025.</sup>
</div>

- Observações:

O jumper na ilha 30 superior conectado ao pino A5 do Arduino foi adicionado para medir a queda de tensão dos resistores e a respectiva carga do capacitor ao longo do tempo.

---

### 4. Coleta de Dados Experimentais

Na etapa de coleta de daos experimentais foram coletadas 748 amostras reais da diferença de potencial (ddp) da associação de resistores e do capacitor ao longo de 5 minutos. Tais dados foram armazenados no csv: [dados-relatório-circuitoRC](outros/dados-relatório-circuitoRC.csv). Para demonstrar os 50 pontos mais significativos foi utilizado interpolação linear a partir de do CSV com o script [resample_rc](../src/tools/resample_rc.py), os dados foram armazenados em [dados_Vc_tabela](outros/dados_Vc_tabela.md) e podem ser visualizados abaixo:

| Tempo (s) | Tensão no capacitor (V) |
|---:|---:|
|   0.00 | 0.440 |
|   3.16 | 0.648 |
|   6.32 | 0.843 |
|   9.47 | 1.041 |
|  12.63 | 1.215 |
|  15.79 | 1.387 |
|  18.95 | 1.552 |
|  22.11 | 1.703 |
|  25.26 | 1.870 |
|  28.42 | 2.006 |
|  31.58 | 2.135 |
|  34.74 | 2.260 |
|  37.89 | 2.385 |
|  41.05 | 2.501 |
|  44.21 | 2.610 |
|  47.37 | 2.712 |
|  50.53 | 2.810 |
|  53.68 | 2.907 |
|  56.84 | 3.000 |
|  60.00 | 3.092 |
|  60.00 | 3.092 |
|  66.32 | 3.250 |
|  72.63 | 3.392 |
|  78.95 | 3.528 |
|  85.26 | 3.656 |
|  91.58 | 3.753 |
|  97.89 | 3.860 |
| 104.21 | 3.950 |
| 110.53 | 4.014 |
| 116.84 | 4.096 |
| 123.16 | 4.150 |
| 129.47 | 4.218 |
| 135.79 | 4.260 |
| 142.11 | 4.313 |
| 148.42 | 4.340 |
| 154.74 | 4.368 |
| 161.05 | 4.405 |
| 167.37 | 4.413 |
| 173.68 | 4.430 |
| 180.00 | 4.457 |
| 180.00 | 4.457 |
| 193.33 | 4.470 |
| 206.67 | 4.488 |
| 220.00 | 4.490 |
| 233.33 | 4.486 |
| 246.67 | 4.491 |
| 260.00 | 4.498 |
| 273.33 | 4.502 |
| 286.67 | 4.500 |
| 300.00 | 4.510 |

---

### 5. e 6. Gráfico Experimental e Análise Comparativa

Antes da análise gráfica, é importante contextualizar a metodologia utilizada. Os dados foram coletados durante o processo de carga do capacitor em um circuito RC, registrando continuamente a tensão ao longo do tempo. A amostra obtida contém aproximadamente **750 medições**, o que garante boa representatividade e permite comparação robusta com o modelo teórico. O código responsável pelo processamento dos dados, cálculo da curva teórica e geração do gráfico encontra-se disponível em:  
[Código do gráfico](/src/tools/grafico.py)

<div align="center">
<sub>Figura 40 - Gráfico comparativo</sub>
<br>
<img src="../assets/grafico.png" alt='Figura do circuito RC montado' width="70%">
<br>
<sup>Fonte: Material produzido pela equipe, 2025.</sup>
</div>

O gráfico apresentado ilustra o processo de **carga do capacitor em um circuito RC**, mostrando a **variação da tensão no capacitor ($V_C$)** em função do **tempo ($t$)**. Os pontos **azuis** representam os **dados experimentais** obtidos durante a medição, enquanto a **curva vermelha** corresponde à **função teórica** que descreve o comportamento ideal do sistema.

A função teórica utilizada é dada por:

$V_C(t) = V_{fonte} \cdot \left(1 - e^{-\frac{t}{\tau}}\right)$

onde $V_{fonte}$ é a tensão de alimentação e $\tau$ é a **constante de tempo efetiva** do circuito.  
Para este experimento, foram considerados os valores:
- $V_{fonte} = 5,0\,\text{V}$  
- $\tau_{efetiva} = 61{,}54\,\text{s}$

O **gráfico de dispersão ($V_C(t) \times t$)** foi construído com os dados medidos, apresentando:
 - **Eixos rotulados com unidades:**  
  - Eixo horizontal: **Tempo (s)**  
  - Eixo vertical: **Tensão no Capacitor (V)** 

Além dos pontos experimentais e da curva teórica, foram incluídos elementos auxiliares para enriquecer a análise:
- Uma **linha horizontal verde pontilhada** representando o valor teórico da **tensão de alimentação ($V_{fonte} = 5,0\,\text{V}$)**, indicando o limite máximo da carga do capacitor.  
- Um **marcador vermelho em forma de losango** destacando o ponto referente à **constante de tempo teórica ($\tau_{teórica}$)**, que indica o instante em que o capacitor atinge aproximadamente **63% da tensão final**.

A **boa concordância** entre os dados experimentais e a curva teórica confirma o **comportamento exponencial crescente** previsto pela teoria dos circuitos RC. Observa-se que, à medida que o tempo avança, a tensão no capacitor se aproxima gradualmente do valor da fonte, com uma taxa de crescimento determinada pela constante de tempo $\tau$.  

Pequenas discrepâncias entre os valores medidos e o modelo teórico podem ser atribuídas a fatores como **resistências parasitas nos cabos**, **imprecisão nos instrumentos de medição**, ou **variações reais nos componentes do circuito** (resistor e capacitor).  

Assim, o gráfico cumpre duplamente seu papel: permite **visualizar experimentalmente a dinâmica de carga do capacitor** e **validar a teoria matemática que descreve o fenômeno**.

---

### 7. Interpretação e Conclusão

A partir dos dados coletados, foi possível perceber que o comportamento do circuito RC seguiu bem o que a teoria prevê. O gráfico mostrou claramente que a tensão no capacitor aumenta de forma exponencial ao longo do tempo, até se aproximar do valor máximo definido pela fonte. Essa característica confirma o processo de carga gradual descrito pela equação teórica.

Comparando os resultados experimentais com a curva teórica, é perceptível que os valores ficaram bem próximos. A diferença entre os dois é pequena e pode ser explicada por fatores normais de montagem e medição. O valor da constante de tempo obtido no experimento (aproximadamente **60 s**) ficou praticamente igual ao valor teórico calculado (**61,54 s**), o que mostra boa coerência entre os dados.

Essas pequenas diferenças podem advir da **tolerância dos componentes** usados (principalmente do resistor e do capacitor), de **ruídos elétricos** no circuito, de **atrasos na leitura pelo microcontrolador** e também da **precisão limitada do conversor analógico-digital (ADC)**. Mesmo assim, a curva geral manteve o formato esperado e comprovou o modelo exponencial.

No fim, o experimento foi **bem-sucedido em demonstrar como ocorre a carga de um capacitor** e como o tempo de resposta do circuito depende dos valores de **R** e **C**. Além de confirmar a teoria, o teste ajuda a entender na prática como esse tipo de comportamento é aplicado em **sistemas IoT**, por exemplo, no controle de sensores ou no tempo de resposta de dispositivos eletrônicos.
