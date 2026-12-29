"""i-Cida: treina, avalia e exporta para C++ os modelos estudados na dissertação.

Autor: Evandro da Silva dos Santos (PPGTCA/UTFPR, 2023).

Uso: python src/treinar.py dados --saida modelos
A pasta de dados contém um CSV por classe (sim.csv e nao.csv), sem cabeçalho,
com as colunas: precipitação, temperatura, umidade relativa, velocidade do vento.
"""

import argparse
from pathlib import Path

import numpy as np
from micromlgen import port
from sklearn.discriminant_analysis import LinearDiscriminantAnalysis
from sklearn.ensemble import RandomForestClassifier, RandomForestRegressor
from sklearn.linear_model import LinearRegression, LogisticRegression
from sklearn.metrics import accuracy_score, f1_score, precision_score, recall_score, roc_auc_score
from sklearn.model_selection import train_test_split
from sklearn.naive_bayes import GaussianNB
from sklearn.svm import SVC, OneClassSVM
from sklearn.tree import DecisionTreeClassifier, DecisionTreeRegressor, ExtraTreeClassifier

SEMENTE = 7

# Mesmos hiperparâmetros da dissertação. A semente fixa torna árvores e florestas reprodutíveis.
MODELOS = {
    "DecisionTreeClassifier": lambda: DecisionTreeClassifier(random_state=SEMENTE),
    "DecisionTreeRegressor": lambda: DecisionTreeRegressor(random_state=SEMENTE),
    "ExtraTreeClassifier": lambda: ExtraTreeClassifier(random_state=SEMENTE),
    "GaussianNB": GaussianNB,
    "LinearDiscriminantAnalysis": LinearDiscriminantAnalysis,
    "LinearRegression": LinearRegression,
    "LogisticRegression": LogisticRegression,
    "RandomForestClassifier": lambda: RandomForestClassifier(random_state=SEMENTE),
    "RandomForestRegressor": lambda: RandomForestRegressor(random_state=SEMENTE),
    "SVC": SVC,
    "SVC_linear": lambda: SVC(kernel="linear", gamma=0.001),
    "OneClassSVM": lambda: OneClassSVM(gamma=0.001),
}


# Só árvores e florestas: nelas o C++ gerado foi compilado e conferido contra o Python.
# Para os demais, o micromlgen 1.1.28 não exporta ou o C++ responde diferente do Python.
EXPORTAVEIS = {
    "DecisionTreeClassifier",
    "DecisionTreeRegressor",
    "ExtraTreeClassifier",
    "RandomForestClassifier",
    "RandomForestRegressor",
}


def carregar_dados(pasta):
    """Lê um CSV por classe; o nome do arquivo é o rótulo (ordem alfabética: nao=0, sim=1)."""
    arquivos = sorted(Path(pasta).glob("*.csv"))
    nomes = [a.stem for a in arquivos]
    if nomes != ["nao", "sim"]:
        raise SystemExit(f"Esperados nao.csv e sim.csv em '{pasta}'; encontrados: {nomes}")
    amostras = [np.loadtxt(a, delimiter=",", ndmin=2) for a in arquivos]
    X = np.vstack(amostras)
    y = np.concatenate([np.full(len(a), i) for i, a in enumerate(amostras)])
    return X, y, dict(enumerate(nomes))


def para_classes(nome, saida):
    """Converte a saída bruta do modelo para 0 (não pulverizar) ou 1 (pulverizar)."""
    if nome == "OneClassSVM":
        return (saida == 1).astype(int)
    return (saida >= 0.5).astype(int)


def avaliar(y, y_prev):
    return {
        "Acurácia": accuracy_score(y, y_prev),
        "Precisão": precision_score(y, y_prev, zero_division=0),
        "F1": f1_score(y, y_prev, zero_division=0),
        "Recall": recall_score(y, y_prev, zero_division=0),
        "AUC": roc_auc_score(y, y_prev),
    }


def main(argumentos=None):
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("dados", help="pasta com nao.csv e sim.csv")
    ap.add_argument("--modelo", choices=MODELOS, help="treina só este modelo (padrão: todos)")
    ap.add_argument("--saida", help="pasta onde gravar o código C++ (.h) para o Arduino")
    args = ap.parse_args(argumentos)

    X, y, classes = carregar_dados(args.dados)
    X_treino, X_teste, y_treino, y_teste = train_test_split(X, y, test_size=0.3, random_state=SEMENTE)
    if args.saida:
        Path(args.saida).mkdir(parents=True, exist_ok=True)

    print(f"{'Modelo':<28}" + "".join(f"{m:>10}" for m in ("Acurácia", "Precisão", "F1", "Recall", "AUC")))
    for nome in [args.modelo] if args.modelo else MODELOS:
        modelo = MODELOS[nome]().fit(X_treino, y_treino)
        metricas = avaliar(y_teste, para_classes(nome, modelo.predict(X_teste)))
        print(f"{nome:<28}" + "".join(f"{v:>10.2%}" for v in metricas.values()))
        if args.saida and nome in EXPORTAVEIS:
            codigo = port(modelo, classmap=classes)
            (Path(args.saida) / f"{nome}.h").write_text(codigo, encoding="utf-8")


if __name__ == "__main__":
    main()
