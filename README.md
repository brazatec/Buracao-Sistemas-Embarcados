# Buracao-Sistemas-Embarcados

# 🚗 Buracão Smart Parking

> Sistema embarcado de controle de acesso e contagem de vagas para o estacionamento interno da universidade, o famoso **"Buracão"**.

Projeto Final da disciplina de **Sistemas Embarcados** do curso de **Engenharia de Computação**.

---

## 📌 Sumário

- [Sobre o projeto](#-sobre-o-projeto)
- [Demonstração](#-demonstração)
- [Funcionalidades](#-funcionalidades)
- [Como funciona](#-como-funciona)
- [Hardware](#-hardware)
- [Ligações (pinagem)](#-ligações-pinagem)
- [Software e dependências](#-software-e-dependências)
- [Como executar](#-como-executar)
- [Cadastro de cartões](#-cadastro-de-cartões)
- [Estrutura do repositório](#-estrutura-do-repositório)
- [Limitações conhecidas](#-limitações-conhecidas)
- [Melhorias futuras](#-melhorias-futuras)
- [Equipe](#-equipe)
- [Contribuindo](#-contribuindo)
- [Licença](#-licença)

---

## 🎯 Sobre o projeto

Quem usa o estacionamento interno da universidade, o "Buracão", conhece o problema: é preciso se deslocar até lá **sem saber se haverá vagas disponíveis**, e o tempo perdido se acumula no dia a dia.

Este projeto propõe uma solução embarcada de baixo custo que:

- **controla o acesso** de veículos por meio de cartões RFID individuais;
- **conta automaticamente as vagas**, decrementando na entrada e incrementando na saída;
- **exibe a quantidade de vagas** em um display na entrada;
- **dá à equipe assistencial** um controle mais confiável da ocupação, e aos estudantes, informação para decidir se vale a pena ir até o local.

A prova de conceito foi montada em uma **maquete em escala**, com estacionamento, cancela e carrinho, para demonstrar o funcionamento completo do sistema.

---

## 🎬 Demonstração

> 📹 **Protótipo Tinkercad:** https://www.tinkercad.com/things/5GpTQ5Lxl0D-av3-sergio-?sharecode=MvDYfiAIYr4Vm7wLfiZXtyHna6QE-xp1XljBd6oyzyk

---

## ✨ Funcionalidades

- ✅ Detecção de veículo na entrada e na saída
- ✅ Autenticação por **cartão/tag RFID**
- ✅ Abertura e fechamento automático da **cancela** por servo motor
- ✅ **Contagem de vagas em tempo real** (decrementa ao entrar, incrementa ao sair)
- ✅ **Display LCD** com mensagens de status para o motorista
- ✅ Mensagem de boas-vindas com o número de vagas disponíveis

---

## ⚙️ Como funciona

Cada motorista possui seu **cartão de acesso**. O fluxo de uso é simples:

1. O sistema fica em espera, exibindo a mensagem de boas-vindas e o número de vagas.
2. Um **sensor** detecta a chegada do veículo.
3. O display pede que o motorista **aproxime o cartão** do leitor.
4. O cartão é lido e validado.
5. Se for válido, a **cancela abre**.
6. O veículo passa e é detectado pelos sensores de presença.
7. A **cancela fecha** e o contador de vagas é atualizado.
8. O sistema volta ao estado de espera.

### Diagrama de estados

```mermaid
stateDiagram-v2
    [*] --> Espera
    Espera --> CarroDetectado: sensor detecta veículo
    CarroDetectado --> AguardandoCartao: "Carro Detectado!"
    AguardandoCartao --> Escaneando: cartão aproximado
    Escaneando --> AbrindoCatraca: cartão válido
    Escaneando --> AguardandoCartao: cartão inválido
    AbrindoCatraca --> CatracaAberta: servo abre
    CatracaAberta --> FechandoCatraca: veículo passou
    FechandoCatraca --> Espera: servo fecha, vagas atualizadas
```

---

## 🔧 Hardware

| Componente | Quantidade | Função |
|---|:---:|---|
| Arduino Mega 2560 | 1 | Microcontrolador principal |
| Display LCD 16x2 | 1 | Exibição de vagas e mensagens de status |
| Módulo leitor RFID + cartões/tags | 1 | Identificação e autorização do motorista |
| Sensor infravermelho | 1 | Detecção de veículo |
| Servo motor | 1 | Acionamento da cancela |
| Sensor de presença | 2 | Detecção de entrada e saída de veículos |
| Protoboard e jumpers | - | Montagem do circuito |
| Maquete (papelão, peças de montar, Lego) | - | Representação do estacionamento |

---

## 💻 Software e dependências

- **Plataforma:** Arduino IDE (ou PlatformIO)
- **Linguagem:** C/C++ (Arduino)
- **Placa alvo:** Arduino Mega 2560

## 🚀 Como executar

### 1. Clone o repositório

```bash
git clone https://github.com/<seu-usuario>/<nome-do-repositorio>.git
cd <nome-do-repositorio>
```

### 2. Monte o circuito conforme mostrado no Tinkercad

### 3. Instale as bibliotecas

Na Arduino IDE: **Sketch → Incluir Biblioteca → Gerenciar Bibliotecas…** e instale as dependências listadas acima.

### 4. Grave o firmware

1. Abra o arquivo `.ino` da pasta `firmware/`.
2. Selecione a placa: **Ferramentas → Placa → Arduino Mega or Mega 2560**.
3. Selecione a porta serial correta.
4. Clique em **Carregar**.

### 5. Teste

Abra o **Monitor Serial** (9600 baud, ou o valor configurado) para acompanhar os logs e aproxime um cartão cadastrado do leitor.

---

## 🪪 Cadastro de cartões

Os cartões autorizados são identificados pelo **UID** da tag RFID.

1. Grave o firmware e abra o Monitor Serial.
2. Aproxime o cartão do leitor e anote o UID exibido.
3. Adicione o UID à lista de cartões autorizados no código:

```cpp
// Exemplo ilustrativo: adapte ao formato usado no seu firmware
byte cartaoAutorizado[4] = { 0xAA, 0xBB, 0xCC, 0xDD };
```

---

## ⚠️ Limitações conhecidas

- Projeto desenvolvido como **protótipo acadêmico em maquete**, não validado em ambiente real.
- O contador de vagas fica **apenas na memória do Arduino**: ao reiniciar, volta ao valor inicial.
- A confiabilidade da contagem depende do **posicionamento e da sensibilidade** dos sensores.
- O cadastro de cartões é feito diretamente no código.

---

## 🔭 Melhorias futuras

- [ ] Salvar a contagem de vagas na **EEPROM** para sobreviver a quedas de energia
- [ ] Cadastro dinâmico de cartões (cartão mestre ou banco de dados)
- [ ] Conectividade **Wi-Fi/MQTT** (ESP32) para consultar as vagas pelo celular
- [ ] **Painel web** ou aplicativo para estudantes e equipe assistencial
- [ ] Registro de **histórico de acessos** (data, hora e usuário)
- [ ] Tratamento de cartões inválidos, com alertas
- [ ] Detecção de **estacionamento lotado**, com bloqueio automático da entrada
- [ ] Testes automatizados da lógica de contagem
- [ ] Utilização de Sensor Indutivo no lugar de sensores de presença

---

**Orientação:** _Prof. Sérgio Ricardo Xavier da Silva 
**Disciplina:** Sistemas Embarcados, Engenharia de Computação
**Instituição:** Universidade Senai Cimatec

<p align="center">Feito com ☕, jumpers e muito carinho para facilitar a vida de quem vai ao Buracão.</p>
