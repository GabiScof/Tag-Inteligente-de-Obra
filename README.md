
<div align="center">

# <sub>🏛️</sub> <strong>Tag Inteligente de Obra</strong>

**Sistema IoT para interação, proteção de obras e monitoramento de visitas em museus**

</div>

<br>

## Sobre o Projeto

O **Tag Inteligente de Obra** é um projeto baseado em **Internet das Coisas (IoT)** que busca tornar a experiência de visitação a museus mais interativa, informativa e tecnológica.

A proposta consiste no desenvolvimento de um **totem inteligente conectado a uma plataforma de gerenciamento**, capaz de identificar a aproximação de visitantes, disponibilizar informações sobre as obras de arte, registrar dados de visitação e auxiliar na proteção das obras expostas.

Por meio da integração entre **RFID, Beacon Bluetooth, sensores de proximidade, displays e-paper, sistemas embarcados e uma plataforma web**, o projeto proporciona uma experiência mais dinâmica ao público, além de disponibilizar aos gestores informações sobre o comportamento e o interesse dos visitantes.

O sistema permite ainda a atualização remota das informações exibidas nos totens, sem a necessidade de intervenção física nos dispositivos.

<br>

## Funcionamento do Sistema

O sistema integra dispositivos IoT, identificação de visitantes, uma plataforma administrativa e ferramentas de monitoramento.

| Etapa | Funcionamento |
|:---|:---|
| **1. Cadastro da obra** | O administrador cadastra uma obra na plataforma web e associa suas informações a um totem específico. |
| **2. Cadastro do visitante** | O visitante é cadastrado na plataforma e recebe uma identificação RFID. |
| **3. Aproximação do visitante** | O sistema identifica a aproximação do visitante por meio da tecnologia Beacon BLE. |
| **4. Exibição das informações** | O display e-paper é ativado, apresentando as informações da obra e um QR Code para acesso a informações complementares. |
| **5. Registro da interação** | As interações dos visitantes com as obras são registradas e armazenadas no banco de dados. |
| **6. Atualização da obra** | O administrador pode cadastrar, alterar ou excluir obras. O totem atualiza automaticamente as informações exibidas, apresentando a obra mais recente associada ao dispositivo. |
| **7. Proteção da obra** | Caso o visitante ultrapasse o limite de proximidade permitido, o totem apresenta uma mensagem de alerta e aciona um buzzer sonoro. |
| **8. Monitoramento** | Os dados registrados são disponibilizados em dashboards para acompanhamento e análise da visitação. |

### Sistema de Proteção por Proximidade

Além de disponibilizar informações sobre as obras, o totem possui um mecanismo de proteção que busca evitar a aproximação excessiva dos visitantes.

Quando o visitante ultrapassa a distância mínima permitida, o sistema:

- Identifica a aproximação excessiva;
- Substitui temporariamente as informações da obra por uma mensagem de alerta no display;
- Solicita que o visitante se afaste;
- Aciona o buzzer para emitir um aviso sonoro.

Essa funcionalidade contribui para a preservação das obras e para uma experiência de visitação mais segura.

<br>

## Fluxograma do Sistema

O fluxograma apresenta a integração entre os diferentes componentes do projeto, desde o cadastro das informações até a interação dos visitantes com os dispositivos e o monitoramento dos dados.

<div align="center">
  <img src="imagens/fluxograma.png" alt="Fluxograma do sistema Tag Inteligente de Obra" width="100%">
</div>

<br>

## Arquitetura e Comunicação

A arquitetura do sistema é composta por diferentes camadas, responsáveis pela interação física com os visitantes, gerenciamento das informações, comunicação entre dispositivos e monitoramento dos dados.

| Camada | Descrição |
|:---|:---|
| **Hardware e sistemas embarcados** | ESP32, display e-paper, sensores, RFID, Beacon BLE e componentes eletrônicos responsáveis pela interação física com o visitante. |
| **Comunicação IoT** | Protocolo MQTT, utilizado para a comunicação entre os dispositivos e os serviços do sistema. |
| **Integração e automação** | Node-RED, responsável pelo processamento e encaminhamento das informações entre os diferentes componentes. |
| **Aplicação web** | Servidores desenvolvidos em Python, responsáveis pelas interfaces de cadastro e gerenciamento. |
| **Armazenamento** | Banco de dados responsável pela persistência das informações das obras, visitantes e interações. |
| **Monitoramento** | Grafana, responsável pela visualização dos dados e indicadores de visitação. |

<br>

## Circuito Eletrônico

Para a implementação física do totem inteligente, foi desenvolvido um circuito eletrônico dedicado, integrando os componentes necessários ao funcionamento do dispositivo.

O ESP32 atua como unidade central de processamento, sendo responsável pelo controle dos periféricos, processamento das informações, comunicação com o sistema e execução das funcionalidades do totem.

<div align="center">
  <img src="imagens/Circuito%20Eletronico.png" alt="Circuito eletrônico do totem inteligente" width="90%">
  <p><em>Circuito eletrônico desenvolvido para o totem inteligente.</em></p>
</div>

### Principais Componentes

| Componente | Função |
|:---|:---|
| **ESP32** | Processamento das informações, comunicação e controle dos periféricos. |
| **Display e-paper** | Exibição das informações das obras, QR Codes e mensagens de alerta. |
| **Beacon BLE** | Identificação da aproximação dos visitantes por meio de comunicação Bluetooth Low Energy. |
| **RFID** | Identificação dos visitantes cadastrados. |
| **Sensor de proximidade** | Identificação de aproximações excessivas em relação à obra. |
| **Buzzer** | Emissão de alertas sonoros quando o limite de proximidade é ultrapassado. |
| **Botão de configuração** | Permite acessar o modo de configuração do ESP32. |
| **PCB** | Integração e organização dos componentes eletrônicos em uma placa de circuito impresso. |

O desenvolvimento de uma PCB própria permite concentrar os componentes eletrônicos em uma estrutura mais compacta, organizada e adequada à montagem do protótipo.

<br>


### Desenvolvimento da PCB — EasyEDA

A placa de circuito impresso (PCB) foi desenvolvida utilizando o software **EasyEDA**, com o objetivo de integrar os componentes eletrônicos necessários ao funcionamento do totem inteligente.

O arquivo original do projeto está disponibilizado no formato JSON, permitindo sua importação no EasyEDA para visualização, edição e reprodução do projeto eletrônico.

📁 [Acessar o projeto da PCB no EasyEDA](PCB.json)


## Modelagem 3D

Para acomodar e proteger os componentes eletrônicos, foi desenvolvida uma estrutura física personalizada para o totem, utilizando técnicas de modelagem e impressão 3D.

A estrutura é composta por duas partes principais:

| Arquivo | Descrição |
|:---|:---|
| [CAIXA.stl](modelagem_3D/CAIXA.stl) | Estrutura principal destinada à acomodação dos componentes eletrônicos. |
| [TAMPA.stl](modelagem_3D/TAMPA.stl) | Elemento de fechamento da estrutura do protótipo. |

Os arquivos de modelagem estão disponíveis no formato STL, permitindo a visualização dos modelos tridimensionais e a reprodução física da estrutura por meio de impressão 3D.

📁 [Acessar arquivos de modelagem 3D](modelagem_3D/)

<br>

### Resultado da Fabricação do Protótipo

Após a etapa de modelagem, foi realizada a impressão 3D da estrutura e a montagem dos componentes eletrônicos, resultando no protótipo funcional apresentado abaixo.

<div align="center">
  <img src="imagens/Caixa.png" alt="Protótipo final do Tag Inteligente de Obra" width="70%">
  <p><em>Protótipo desenvolvido após a impressão 3D e a integração dos componentes eletrônicos.</em></p>
</div>

A estrutura foi desenvolvida para integrar os seguintes elementos:

- **Display e-paper:** apresentação do título, da descrição e do QR Code da obra;
- **Sensor ultrassônico:** detecção de aproximações excessivas dos visitantes;
- **Leitor RFID:** identificação do visitante e registro da visita à obra;
- **Buzzer:** emissão de alertas sonoros;
- **ESP32 e PCB:** processamento, comunicação e controle dos componentes eletrônicos.

O resultado integra o desenvolvimento mecânico, eletrônico e computacional em um único dispositivo, permitindo a interação dos visitantes com as obras, a atualização remota das informações e o monitoramento das visitas.

<br>

## Plataforma Web

A plataforma web foi desenvolvida para permitir o gerenciamento centralizado das informações do sistema, facilitando o cadastro de visitantes, o gerenciamento das obras e a configuração dos dispositivos.

### Gerenciamento de Obras

A interface administrativa permite:

- Cadastrar novas obras;
- Associar obras a totens específicos;
- Alterar informações de obras cadastradas;
- Excluir obras;
- Consultar as informações armazenadas;
- Atualizar automaticamente o conteúdo exibido nos totens.

A integração entre a plataforma web e os dispositivos permite que as informações sejam atualizadas remotamente, sem a necessidade de reprogramar o ESP32 a cada alteração de obra.

### Gerenciamento de Visitantes

A plataforma disponibiliza funcionalidades para:

- Cadastro de visitantes;
- Associação de identificadores RFID;
- Consulta dos visitantes cadastrados;
- Registro das interações com as obras;
- Acompanhamento do histórico de visitação.

### Configuração do ESP32

O dispositivo possui uma interface web própria, destinada à sua configuração.

Essa interface é disponibilizada pelo ESP32 e utiliza o arquivo `cadastroESP.html`, localizado na pasta `data/`.

Diferentemente das páginas administrativas executadas pelo servidor Python, essa interface está associada diretamente ao sistema embarcado e permite configurar o dispositivo para sua integração com o restante do sistema.

<br>

## Integração e Automação — Node-RED

O Node-RED atua como uma ferramenta de integração entre os dispositivos IoT, os serviços de comunicação e o banco de dados.

Suas principais responsabilidades incluem:

- Recebimento de mensagens MQTT;
- Processamento das informações provenientes dos dispositivos;
- Integração com o banco de dados;
- Encaminhamento de informações entre os componentes;
- Automação dos fluxos de comunicação do sistema.

Os fluxos desenvolvidos estão disponíveis no arquivo [`flows.json`](flows.json), que pode ser importado diretamente no ambiente Node-RED.

<br>

## Monitoramento e Dashboards — Grafana

O sistema utiliza o Grafana como ferramenta de visualização e análise dos dados coletados durante a visitação.

A partir das informações registradas no banco de dados, são disponibilizados indicadores que auxiliam na compreensão do comportamento dos visitantes e do interesse pelas obras expostas.

<div align="center">
  <img src="imagens/Grafana.png" alt="Dashboard de monitoramento desenvolvido no Grafana" width="100%">
  <p><em>Dashboard de monitoramento e análise dos dados de visitação.</em></p>
</div>

### Indicadores de Monitoramento

O monitoramento permite analisar informações relacionadas a:

- Quantidade de visitantes cadastrados;
- Interações dos visitantes com as obras;
- Quantidade de visitas por obra;
- Obras com maior interesse do público;
- Histórico de visitação;
- Distribuição das interações entre as obras expostas.

Essas informações podem auxiliar os gestores do museu na avaliação do interesse do público, no planejamento das exposições e na melhoria da experiência de visitação.

A configuração dos dashboards está disponível no arquivo [`grafana.json`](grafana.json), que pode ser importado no Grafana.

<br>

## Estrutura do Repositório

O repositório está organizado de forma a separar os arquivos relacionados ao sistema embarcado, à aplicação web, à integração IoT, ao monitoramento e ao desenvolvimento físico do protótipo.

```text
Tag-Inteligente-de-Obra/
│
├── data/
│   └── cadastroESP.html
│
├── imagens/
│   ├── Circuito Eletronico.png
│   ├── Grafana.png
│   └── fluxograma.png
│
├── modelagem_3D/
│   ├── CAIXA.stl
│   └── TAMPA.stl
│
├── static/
│   └── style.css
│
├── templates/
│   ├── cadastro-obra.html
│   ├── cadastro-visitante.html
│   ├── lista-visitantes.html
│   └── obra.html
│
├── flows.json
├── grafana.json
├── main.cpp
├── main.py
├── PCB.json
└── README.md
```

### Organização das Pastas

| Pasta | Descrição |
|:---|:---|
| [`data/`](data/) | Arquivos HTML utilizados diretamente pelo ESP32 para disponibilizar sua interface de configuração. |
| [`imagens/`](imagens/) | Imagens utilizadas na documentação, incluindo o circuito eletrônico, o fluxograma e o dashboard do Grafana. |
| [`modelagem_3D/`](modelagem_3D/) | Arquivos STL utilizados na fabricação da estrutura física do protótipo. |
| [`static/`](static/) | Arquivos estáticos da aplicação web, incluindo a folha de estilos CSS. |
| [`templates/`](templates/) | Páginas HTML utilizadas pelos servidores Python para cadastro, gerenciamento e consulta das informações. |

### Principais Arquivos

| Arquivo | Descrição |
|:---|:---|
| [`main.cpp`](main.cpp) | Firmware do ESP32. Responsável pela configuração do dispositivo, comunicação, detecção de aproximação, controle do display e-paper e acionamento dos alertas. |
| [`main.py`](main.py) | Código responsável pela execução dos servidores web utilizados para o cadastro e gerenciamento de visitantes e obras. |
| [`flows.json`](flows.json) | Arquivo contendo os fluxos de integração e automação desenvolvidos no Node-RED. |
| [`grafana.json`](grafana.json) | Arquivo de configuração dos dashboards desenvolvidos no Grafana. |
| [`PCB.json`](PCB.json) | Arquivo original do projeto da placa de circuito impresso (PCB), desenvolvido no EasyEDA, permitindo sua visualização, edição e reprodução. |
| [`README.md`](README.md) | Documentação geral do projeto. |

### Interfaces HTML

| Arquivo | Função |
|:---|:---|
| [`data/cadastroESP.html`](data/cadastroESP.html) | Interface de configuração do ESP32, disponibilizada pelo próprio dispositivo. |
| [`templates/cadastro-obra.html`](templates/cadastro-obra.html) | Interface administrativa de cadastro e gerenciamento de obras. |
| [`templates/cadastro-visitante.html`](templates/cadastro-visitante.html) | Interface de cadastro dos visitantes. |
| [`templates/lista-visitantes.html`](templates/lista-visitantes.html) | Interface de consulta dos visitantes cadastrados. |
| [`templates/obra.html`](templates/obra.html) | Página destinada à apresentação de informações complementares sobre a obra. |
| [`static/style.css`](static/style.css) | Arquivo responsável pela estilização das interfaces web. |

<br>

## Tecnologias e Componentes

| Tecnologia | Função |
|:---|:---|
| **ESP32** | Processamento embarcado e controle do totem. |
| **C++** | Desenvolvimento do firmware do ESP32. |
| **Python** | Desenvolvimento dos servidores web e scripts de simulação. |
| **HTML e CSS** | Desenvolvimento e estilização das interfaces web. |
| **RFID** | Identificação dos visitantes. |
| **Beacon Bluetooth (BLE)** | Detecção de aproximação. |
| **Sensor de proximidade** | Detecção de aproximações excessivas. |
| **Buzzer** | Sinalização sonora e proteção das obras. |
| **Display e-paper** | Exibição de informações, QR Codes e mensagens de alerta. |
| **Node-RED** | Integração e automação dos fluxos de comunicação. |
| **MQTT** | Comunicação entre os componentes IoT. |
| **Banco de dados** | Armazenamento das informações e registros de visitação. |
| **Grafana** | Monitoramento e visualização dos indicadores. |
| **PCB** | Integração dos componentes eletrônicos. |
| **Modelagem e impressão 3D** | Desenvolvimento da estrutura física do protótipo. |

<br>

---

<div align="center">

**Tag Inteligente de Obra**

Tecnologia, interatividade e inovação aplicadas à experiência em museus.

</div>
