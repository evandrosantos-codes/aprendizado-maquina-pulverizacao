"""Teste rápido com dados sintéticos gerados pela regra de rotulagem da dissertação."""

import sys
import tempfile
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "src"))
import treinar


def gerar_dados(pasta, n=2000):
    r = np.random.default_rng(0)
    X = np.column_stack([r.choice([0, 0, 0, 2.0], n), r.uniform(5, 40, n), r.uniform(20, 100, n), r.uniform(0, 20, n)])
    sim = (X[:, 0] == 0) & (X[:, 1] >= 15) & (X[:, 1] <= 30) & (X[:, 2] >= 55) & (X[:, 3] >= 3) & (X[:, 3] <= 10)
    np.savetxt(Path(pasta) / "sim.csv", X[sim], delimiter=",")
    np.savetxt(Path(pasta) / "nao.csv", X[~sim], delimiter=",")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as pasta:
        gerar_dados(pasta)
        _, _, classes = treinar.carregar_dados(pasta)
        assert classes == {0: "nao", 1: "sim"}
        treinar.main([pasta, "--saida", str(Path(pasta) / "modelos")])
        assert (Path(pasta) / "modelos" / "RandomForestClassifier.h").exists()
    print("OK")
