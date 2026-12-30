from glob import glob
from os.path import basename

import numpy as np
from micromlgen import port
from sklearn.decomposition import PCA
from sklearn.model_selection import train_test_split


def load_features(folder):
    dataset = None
    classmap = {}
    for class_idx, filename in enumerate(glob('%s/*.csv' % folder)):
        class_name = basename(filename)[:-4]
        classmap[class_idx] = class_name
        samples = np.loadtxt(filename, dtype=float, delimiter=',')
        labels = np.ones((len(samples), 1)) * class_idx
        samples = np.hstack((samples, labels))
        dataset = samples if dataset is None else np.vstack((dataset, samples))

    return dataset, classmap


features, classmap = load_features('/Volumes/Macintosh HD 2/Mestrado - PPGTCA/Programas/Dados/DATA_SET')
X, y = features[:, :-1], features[:, -1]
X_train, x_test, y_train, y_test = train_test_split(X, y, test_size=0.3, random_state=7)
classifier = PCA().fit(X_train, y_train)

c_code = port(classifier, classmap=classmap)
print(c_code)