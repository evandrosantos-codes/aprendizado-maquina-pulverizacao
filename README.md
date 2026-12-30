<div align="justify">

# Embedded machine learning to support pesticide application

**English** | [Português](README.pt-BR.md)

[![Arduino](https://img.shields.io/badge/Arduino-00878F?logo=arduino&logoColor=white)](https://www.arduino.cc)
[![C++](https://img.shields.io/badge/C%2B%2B-00599C?logo=cplusplus&logoColor=white)](https://isocpp.org)
[![HTML5](https://img.shields.io/badge/HTML5-E34F26?logo=html5&logoColor=white)](https://html.spec.whatwg.org)
[![Last commit](https://img.shields.io/github/last-commit/evandrosantos-codes/icida-aprendizado-maquina-pulverizacao?label=updated)](https://github.com/evandrosantos-codes/icida-aprendizado-maquina-pulverizacao/commits/main)
[![License: all rights reserved](https://img.shields.io/badge/license-all%20rights%20reserved-lightgrey)](LICENSE)
[![micromlgen](https://img.shields.io/badge/micromlgen-6e7781?logo=python&logoColor=white)](https://github.com/eloquentarduino/micromlgen)
[![MySQL](https://img.shields.io/badge/MySQL-4479A1?logo=mysql&logoColor=white)](https://www.mysql.com)
[![NumPy](https://img.shields.io/badge/NumPy-013243?logo=numpy&logoColor=white)](https://numpy.org)
[![PHP](https://img.shields.io/badge/PHP-777BB4?logo=php&logoColor=white)](https://www.php.net)
[![Python](https://img.shields.io/badge/Python-3776AB?logo=python&logoColor=white)](https://www.python.org)
[![scikit-learn](https://img.shields.io/badge/scikit--learn-F7931E?logo=scikitlearn&logoColor=white)](https://scikit-learn.org)
[![Tests](https://img.shields.io/github/actions/workflow/status/evandrosantos-codes/icida-aprendizado-maquina-pulverizacao/tests.yml?label=tests)](https://github.com/evandrosantos-codes/icida-aprendizado-maquina-pulverizacao/actions/workflows/tests.yml)
[![UTFPR thesis](https://img.shields.io/badge/thesis-UTFPR-f7c600)](https://repositorio.utfpr.edu.br/srv-riut-s01/api/core/bitstreams/4e647d45-c7da-47de-8165-ee1559d5081c/content)
Code of the master's thesis **“Aplicação de algoritmos de aprendizagem supervisionada de máquina em sistemas embarcados no auxílio à aplicação de defensivos agrícolas”** (supervised machine learning on embedded systems to support pesticide application).

| | |
|---|---|
| **Author** | Evandro da Silva dos Santos |
| **Advisor** | Prof. Dr. Gilvan Moisés Bertollo |
| **Program** | Master's in Computational Technologies for Agribusiness (PPGTCA), UTFPR, Medianeira campus |
| **Defense** | March 31, 2023 |
| **Full text** | [UTFPR Institutional Repository (PDF, in Portuguese)](https://repositorio.utfpr.edu.br/srv-riut-s01/api/core/bitstreams/4e647d45-c7da-47de-8165-ee1559d5081c/content) |

## Problem

Spray drift depends on the weather at the time of application. This work built an embedded weather station (Mega 2560, W5500 Ethernet and BME280 sensor, with anemometer and rain gauge) that runs classification models on the microcontroller itself and tells, on the **i-Cida** web platform, whether the moment is suitable for spraying.

## Architecture

```mermaid
flowchart TB
    subgraph TRAINING["Training (computer)"]
        INMET[("INMET data")] --> PY["src/treinar.py<br/>scikit-learn"]
        PY -->|micromlgen| H[".h models<br/>trees and forests"]
    end

    subgraph STATION["Station (firmware/)"]
        BME["BME280<br/>temperature, humidity, pressure"] --> MEGA
        RAIN["Rain gauge"] --> MEGA
        SOIL["Soil moisture"] --> MEGA
        WIND["Wind<br/>random values in this version"] -.-> MEGA
        MEGA["Arduino Mega 2560<br/>on-board classification"]
    end

    subgraph SERVER["Server (web/)"]
        BD[("MySQL: banco_de_dados<br/>table DADOS")]
        LOGINBD[("MySQL: iagrit23_estacao<br/>table usuario")]
        PHP["PHP: Dados/ and Algoritmos/"]
        LOGIN["login.php"]
        HTML["i-Cida pages (HTML)"]
    end

    USER(["User's browser"])

    H -.->|compiled into the firmware| MEGA
    MEGA -->|"INSERT over Ethernet W5500"| BD
    BD -->|SELECT| PHP
    PHP -->|"panels refreshed every 5 s"| HTML
    HTML <--> USER
    USER -->|user and password| LOGIN
    LOGIN --> LOGINBD
    LOGIN -->|access granted| HTML
```

The `.h` models in `firmware/` are the ones from the original work; `src/treinar.py` is the reorganized version that generates them again.

## Data and labeling

- Source: INMET automatic station in Maringá (PR, Brazil), from November 21, 2006 to April 30, 2022.
- After preprocessing: 121,095 records, 37,289 “sim” (yes, 30.8%) and 83,806 “não” (no, 69.2%).
- Variables, in this order: precipitation (mm), air temperature (°C), relative humidity (%) and wind speed (km/h).
- Label “yes”, based on ANDEF (2004): precipitation = 0, 15 ≤ T ≤ 30 °C, RH ≥ 55% and 3 ≤ wind ≤ 10 km/h.

The data files are **not** in this repository. Raw data can be obtained from the [INMET portal](https://portal.inmet.gov.br/).

## How to run

Requires Python 3.

```bash
pip install -r requirements.txt
# dados/sim.csv and dados/nao.csv: no header, 4 columns in the order above
python src/treinar.py dados --saida modelos
```

The split is 70% training and 30% test (`random_state=7`). `--modelo NAME` trains a single model. `--saida` writes the C++ headers (`.h`) for the Arduino IDE.

Quick check without the INMET data (uses synthetic data generated by the labeling rule):

```bash
python tests/test_treinar.py
```

## Repository structure

| Folder | Contents |
|---|---|
| `src/`, `tests/` | model training in Python |
| `firmware/` | station program (Arduino) and the `.h` models |
| `web/` | i-Cida platform (HTML and PHP) and `schema.sql` |
| `coleta/` | `Dados.csv`: station readings and model responses |
| `extras/` | experimental algorithms, not used in the work; not guaranteed to run |

## Firmware (Arduino Mega 2560)

1. Copy the folders in `firmware/libraries/` to your Arduino `libraries` folder (each library keeps its own license). The program uses:
   - Adafruit BME280 Library 2.2.1
   - Adafruit BusIO 1.7.1
   - Adafruit Unified Sensor 1.1.4
   - Ethernet 2.0.0
   - MySQL Connector Arduino 1.2.0
2. Open `firmware/Firmware_1.0.0/Firmware_1.0.0.ino`.
3. Set `server_addr` (MySQL server IP), `ip` (board IP), `user` and `password`.
4. Compile and upload.

## Web platform

Requires PHP 7.4 (the code does not run on PHP 8) and MySQL or MariaDB.

```bash
mysql -u root -p < web/schema.sql
php -S localhost:8000 -t web
```

Open `http://localhost:8000`. Sample user and password: `admin` / `admin`. Change them before publishing on a server.

## Results published in the thesis

Values from the original text (Tables 1 and 5). They were not recomputed in this repository.

| Model | Test accuracy (%) | Test F1 (%) | Hits on 6,281 station readings (%) |
|---|---:|---:|---:|
| Decision Tree Classifier | 99.96 | 99.96 | 86.8 |
| Decision Tree Regressor | 99.96 | 99.96 | 86.8 |
| Extra Tree Classifier | 96.25 | 96.08 | 95.9 |
| Random Forest Classifier | 99.96 | 99.96 | 86.8 |
| Random Forest Regressor | 99.96 | 99.96 | 86.8 |
| Gaussian NB | 61.25 | 33.95 | 52.9 |
| Linear Discriminant Analysis | 69.79 | 68.66 | 47.0 |
| Support Vector Classifier | 75.67 | 73.09 | 47.0 |
| Linear Regression | 73.67 | 72.30 | not embedded |
| Logistic Regression | 74.25 | 74.71 | not embedded |
| One-Class SVM | 11.96 | 72.30 | not embedded |

## Limitations and reproducibility

- Labels come from a deterministic rule over the input variables themselves. The models learn to approximate that rule; the metrics do not measure drift observed in the field.
- C++ export is done only for trees and forests. In a test with synthetic data, trees and the Random Forest Classifier answered as in Python on 200 samples; the Random Forest Regressor, on 97.5%. For the other models, micromlgen 1.1.28 either does not export or the C++ diverges from Python.
- With current data and library versions, numbers may differ from the published ones.
- In the published firmware, the `INSERT` has 19 fields for 20 values: the LDA response lands in the Random Forest Classifier column, the Classifier's in the Regressor column, and the Regressor's is discarded.
- In the published firmware, wind speed (0 to 14 km/h) and direction (0 to 359°) are drawn with `random()` because the sensors failed; they are only replaced when a reading arrives on the serial port. Since wind speed is one of the model inputs, without that reading the spraying decision does not reflect the real wind and must not be used in the field.
- The pages use the [AdminLTE](https://adminlte.io) template and third-party libraries, under their own licenses.

## Differences from the original scripts

The 13 original scripts (one per algorithm) remain available in the [repository history](../../tree/1762aa3). In this version:

- they were merged into `src/treinar.py`, with a single data loading and evaluation path;
- errors that stopped some scripts from running (missing or commented-out variables) were fixed;
- continuous regressor outputs are turned into classes with a 0.5 threshold, and One-Class SVM +1 into “yes”;
- trees and forests use a fixed seed;
- PCA was removed, since it is not a classifier and does not appear in the results.

## How to cite

> SANTOS, Evandro da Silva dos. *Aplicação de algoritmos de aprendizagem supervisionada de máquina em sistemas embarcados no auxílio à aplicação de defensivos agrícolas*. 2023. Dissertação (Mestrado em Tecnologias Computacionais para o Agronegócio) – Universidade Tecnológica Federal do Paraná, Medianeira, 2023.

C++ code generation uses the [micromlgen](https://github.com/eloquentarduino/micromlgen) library, from the Eloquent Arduino project, whose examples were the basis for the scripts.

## License

Copyright (c) 2026 Evandro Santos. All rights reserved. See the terms in [LICENSE](LICENSE). Third-party components keep their own licenses.

</div>
