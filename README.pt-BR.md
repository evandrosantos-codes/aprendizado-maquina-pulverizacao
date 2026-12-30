<div align="justify">

# Aprendizado de máquina embarcado no auxílio à aplicação de defensivos agrícolas

[English](README.md) | **Português**

[![Arduino](https://img.shields.io/badge/Arduino-00878F?logo=arduino&logoColor=white)](https://www.arduino.cc)
[![C++](https://img.shields.io/badge/C%2B%2B-00599C?logo=cplusplus&logoColor=white)](https://isocpp.org)
[![Dissertação UTFPR](https://img.shields.io/badge/disserta%C3%A7%C3%A3o-UTFPR-f7c600)](https://repositorio.utfpr.edu.br/srv-riut-s01/api/core/bitstreams/4e647d45-c7da-47de-8165-ee1559d5081c/content)
[![HTML5](https://img.shields.io/badge/HTML5-E34F26?logo=html5&logoColor=white)](https://html.spec.whatwg.org)
[![Licença: direitos reservados](https://img.shields.io/badge/licen%C3%A7a-direitos%20reservados-lightgrey)](LICENSE)
[![micromlgen](https://img.shields.io/badge/micromlgen-6e7781?logo=python&logoColor=white)](https://github.com/eloquentarduino/micromlgen)
[![MySQL](https://img.shields.io/badge/MySQL-4479A1?logo=mysql&logoColor=white)](https://www.mysql.com)
[![NumPy](https://img.shields.io/badge/NumPy-013243?logo=numpy&logoColor=white)](https://numpy.org)
[![PHP](https://img.shields.io/badge/PHP-777BB4?logo=php&logoColor=white)](https://www.php.net)
[![Python](https://img.shields.io/badge/Python-3776AB?logo=python&logoColor=white)](https://www.python.org)
[![scikit-learn](https://img.shields.io/badge/scikit--learn-F7931E?logo=scikitlearn&logoColor=white)](https://scikit-learn.org)
[![Testes](https://img.shields.io/github/actions/workflow/status/evandrosantos-codes/icida-aprendizado-maquina-pulverizacao/tests.yml?label=testes)](https://github.com/evandrosantos-codes/icida-aprendizado-maquina-pulverizacao/actions/workflows/tests.yml)
[![Última atualização](https://img.shields.io/github/last-commit/evandrosantos-codes/icida-aprendizado-maquina-pulverizacao?label=atualizado)](https://github.com/evandrosantos-codes/icida-aprendizado-maquina-pulverizacao/commits/main)

Código da dissertação de mestrado **“Aplicação de algoritmos de aprendizagem supervisionada de máquina em sistemas embarcados no auxílio à aplicação de defensivos agrícolas”**.

| | |
|---|---|
| **Autor** | Evandro da Silva dos Santos |
| **Orientador** | Prof. Dr. Gilvan Moisés Bertollo |
| **Programa** | Mestrado em Tecnologias Computacionais para o Agronegócio (PPGTCA), UTFPR, Câmpus Medianeira |
| **Defesa** | 31 de março de 2023 |
| **Texto completo** | [Repositório Institucional da UTFPR (PDF)](https://repositorio.utfpr.edu.br/srv-riut-s01/api/core/bitstreams/4e647d45-c7da-47de-8165-ee1559d5081c/content) |

## Problema

A deriva na pulverização depende das condições do tempo no momento da aplicação. O trabalho construiu uma estação meteorológica embarcada (Mega 2560, Ethernet W5500 e sensor BME280, com anemômetro e pluviômetro) que executa modelos de classificação no próprio microcontrolador e informa, na plataforma web **i-Cida**, se o momento é adequado para pulverizar.

## Arquitetura

```mermaid
flowchart TB
    subgraph TREINO["Treinamento (computador)"]
        INMET[("Dados do INMET")] --> PY["src/treinar.py<br/>scikit-learn"]
        PY -->|micromlgen| H["Modelos .h<br/>árvores e florestas"]
    end

    subgraph ESTACAO["Estação (firmware/)"]
        BME["BME280<br/>temperatura, umidade, pressão"] --> MEGA
        PLUV["Pluviômetro"] --> MEGA
        SOLO["Umidade do solo"] --> MEGA
        VENTO["Vento<br/>valores aleatórios nesta versão"] -.-> MEGA
        MEGA["Arduino Mega 2560<br/>classificação embarcada"]
    end

    subgraph SERVIDOR["Servidor (web/)"]
        BD[("MySQL: banco_de_dados<br/>tabela DADOS")]
        LOGINBD[("MySQL: iagrit23_estacao<br/>tabela usuario")]
        PHP["PHP: Dados/ e Algoritmos/"]
        LOGIN["login.php"]
        HTML["Páginas i-Cida (HTML)"]
    end

    USUARIO(["Navegador do usuário"])

    H -.->|compilados no firmware| MEGA
    MEGA -->|"INSERT via Ethernet W5500"| BD
    BD -->|SELECT| PHP
    PHP -->|"quadros atualizados a cada 5 s"| HTML
    HTML <--> USUARIO
    USUARIO -->|usuário e senha| LOGIN
    LOGIN --> LOGINBD
    LOGIN -->|acesso liberado| HTML
```

Os modelos `.h` incluídos em `firmware/` são os do trabalho original; `src/treinar.py` é a versão reorganizada que os gera novamente.

## Dados e rotulagem

- Fonte: estação automática do INMET em Maringá (PR), de 21/11/2006 a 30/04/2022.
- Após o pré-processamento: 121.095 registros, sendo 37.289 “sim” (30,8%) e 83.806 “não” (69,2%).
- Variáveis, nesta ordem: precipitação (mm), temperatura do ar (°C), umidade relativa (%) e velocidade do vento (km/h).
- Rótulo “sim”, com base em ANDEF (2004): precipitação = 0, 15 ≤ T ≤ 30 °C, UR ≥ 55% e 3 ≤ vento ≤ 10 km/h.

Os arquivos de dados **não** estão neste repositório. Os dados brutos podem ser obtidos no [portal do INMET](https://portal.inmet.gov.br/).

## Como executar

Requer Python 3.

```bash
pip install -r requirements.txt
# dados/sim.csv e dados/nao.csv: sem cabeçalho, 4 colunas na ordem acima
python src/treinar.py dados --saida modelos
```

A divisão é de 70% para treino e 30% para teste (`random_state=7`). `--modelo NOME` treina um único modelo. `--saida` grava os cabeçalhos C++ (`.h`) para a IDE do Arduino.

Verificação rápida, sem os dados do INMET (usa dados sintéticos gerados pela regra de rotulagem):

```bash
python tests/test_treinar.py
```

## Estrutura do repositório

| Pasta | Conteúdo |
|---|---|
| `src/`, `tests/` | treinamento dos modelos em Python |
| `firmware/` | programa da estação (Arduino) e os modelos `.h` |
| `web/` | plataforma i-Cida (HTML e PHP) e `schema.sql` |
| `coleta/` | `Dados.csv`: leituras da estação e respostas dos modelos |
| `extras/` | algoritmos experimentais, não usados no trabalho; sem garantia de execução |

## Firmware (Arduino Mega 2560)

1. Copie as pastas de `firmware/libraries/` para a pasta `libraries` do seu Arduino (cada biblioteca mantém a própria licença). As usadas pelo programa são:
   - Adafruit BME280 Library 2.2.1
   - Adafruit BusIO 1.7.1
   - Adafruit Unified Sensor 1.1.4
   - Ethernet 2.0.0
   - MySQL Connector Arduino 1.2.0
2. Abra `firmware/Firmware_1.0.0/Firmware_1.0.0.ino`.
3. Ajuste `server_addr` (IP do servidor MySQL), `ip` (IP da placa), `user` e `password`.
4. Compile e envie.

## Plataforma web

Requer PHP 7.4 (o código não roda no PHP 8) e MySQL ou MariaDB.

```bash
mysql -u root -p < web/schema.sql
php -S localhost:8000 -t web
```

Acesse `http://localhost:8000`. Usuário e senha de exemplo: `admin` / `admin`. Troque-os antes de publicar em um servidor.

## Resultados publicados na dissertação

Valores do texto original (Tabelas 1 e 5). Não foram recalculados neste repositório.

| Modelo | Acurácia no teste (%) | F1 no teste (%) | Acerto em 6.281 leituras da estação (%) |
|---|---:|---:|---:|
| Decision Tree Classifier | 99,96 | 99,96 | 86,8 |
| Decision Tree Regressor | 99,96 | 99,96 | 86,8 |
| Extra Tree Classifier | 96,25 | 96,08 | 95,9 |
| Random Forest Classifier | 99,96 | 99,96 | 86,8 |
| Random Forest Regressor | 99,96 | 99,96 | 86,8 |
| Gaussian NB | 61,25 | 33,95 | 52,9 |
| Linear Discriminant Analysis | 69,79 | 68,66 | 47,0 |
| Support Vector Classifier | 75,67 | 73,09 | 47,0 |
| Linear Regression | 73,67 | 72,30 | não embarcado |
| Logistic Regression | 74,25 | 74,71 | não embarcado |
| One-Class SVM | 11,96 | 72,30 | não embarcado |

## Limitações e reprodutibilidade

- Os rótulos derivam de uma regra determinística sobre as próprias variáveis de entrada. Os modelos aprendem a aproximar essa regra; as métricas não medem deriva observada em campo.
- A exportação para C++ é feita apenas para árvores e florestas. Em um teste com dados sintéticos, árvores e Random Forest Classifier responderam como no Python em 200 amostras; o Random Forest Regressor, em 97,5%. Nos demais modelos, o micromlgen 1.1.28 não exporta ou o C++ diverge do Python.
- Com os dados e as versões de bibliotecas atuais, os números podem diferir dos publicados.
- Na versão publicada do firmware, o `INSERT` tem 19 campos para 20 valores: a resposta do LDA cai na coluna do Random Forest Classifier, a do Classifier na do Regressor, e a do Regressor é descartada.
- Na versão publicada do firmware, a velocidade (0 a 14 km/h) e a direção (0 a 359°) do vento são sorteadas com `random()`, porque os sensores falharam; elas só são substituídas quando uma leitura chega pela porta serial. Como a velocidade do vento é uma das entradas dos modelos, sem essa leitura a decisão de pulverizar não reflete o vento real e não deve ser usada em campo.
- As páginas usam o modelo [AdminLTE](https://adminlte.io) e bibliotecas de terceiros, sob as licenças próprias.

## Diferenças em relação aos scripts originais

Os 13 scripts originais (um por algoritmo) continuam disponíveis no [histórico do repositório](../../tree/1762aa3). Nesta versão:

- foram reunidos em `src/treinar.py`, com leitura de dados e avaliação únicas;
- foram corrigidos erros que interrompiam a execução de alguns scripts (variáveis inexistentes ou comentadas);
- saídas contínuas dos regressores são convertidas em classe com limiar 0,5, e o One-Class SVM em +1 → “sim”;
- árvores e florestas usam semente fixa;
- o PCA foi retirado, pois não é um classificador e não consta nos resultados.

## Como citar

> SANTOS, Evandro da Silva dos. *Aplicação de algoritmos de aprendizagem supervisionada de máquina em sistemas embarcados no auxílio à aplicação de defensivos agrícolas*. 2023. Dissertação (Mestrado em Tecnologias Computacionais para o Agronegócio) – Universidade Tecnológica Federal do Paraná, Medianeira, 2023.

A geração de código C++ usa a biblioteca [micromlgen](https://github.com/eloquentarduino/micromlgen), do projeto Eloquent Arduino, cujos exemplos serviram de base aos scripts.

## Licença

Copyright (c) 2026 Evandro Santos. Todos os direitos reservados. Veja as condições em [LICENSE](LICENSE). Os componentes de terceiros mantêm suas próprias licenças.

</div>
