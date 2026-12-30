import time

from sklearn.svm import SVC

hora_inicial = time.time()

import os

import pandas as pd
from sklearn.metrics import accuracy_score, f1_score, roc_auc_score
from sklearn.model_selection import train_test_split
from sklearn.preprocessing import MinMaxScaler

# Importa Dados e mostras as 5 primeiras linhas
df = pd.read_csv('/Volumes/Macintosh HD 2/Mestrado - PPGTCA/Programas/Dados/dados.csvimport time

from sklearn.svm import SVC

hora_inicial = time.time()

import os

import pandas as pd
from sklearn.metrics import accuracy_score, f1_score, roc_auc_score
from sklearn.model_selection import train_test_split
from sklearn.preprocessing import MinMaxScaler

# Importa Dados e mostras as 5 primeiras linhas
df = pd.read_csv('/Volumes/Macintosh HD 2/Mestrado - PPGTCA/Programas/Dados/dados.csv', delimiter=';',
                 encoding='ISO-8859-1')
df.head(5)

# Separando variaveis explicativas de preditivas
features = df.loc[:, df.columns != 'Pulverização '].values[:, 1:]
labels = df.loc[:, 'Pulverização '].values

# Calcula o tamanho do arquivo
sz = os.path.getsize('/Volumes/Macintosh HD 2/Mestrado - PPGTCA/Programas/Dados/dados.csv')
sz = ((sz / 1024) / 1024)
colunas = df.shape[1]

# Contador de Linhas do Arquivo
linhas = df['Data'].count()

# Mostra Estatisticas de váriavel Label de Pulverização
npulverizar = labels[labels == 0].shape[0]
spulverizar = labels[labels == 1].shape[0]
nqtd = ((npulverizar * 100) / linhas)
sqtd = ((spulverizar * 100) / linhas)

# O algoritmo requer dados de mesma escala
scaler = MinMaxScaler((-1, 1))
x = scaler.fit_transform(features)
y = labels

# Separando dados de treino e teste
x_train, x_test, y_train, y_test = train_test_split(x, y, test_size=0.3, random_state=7)

model = SVC()
model.fit(x_train, y_train)
resultado_lr = model.predict(x_test)
y_pred = model.predict(x_test)

# Avaliando Modelo
y_pred = model.predict(x_test)
acuracia = (accuracy_score(y_test, y_pred) * 100)

# Precisão
from sklearn.metrics import precision_score
precision = precision_score(y_test, resultado_lr) * 100

# Recall
from sklearn.metrics import recall_score
recall = recall_score(y_test, resultado_lr) * 100

# F1-Score
f1 = f1_score(y_test, resultado_lr) * 100

# calculate AUC
auc = roc_auc_score(y_test, resultado_lr) * 100

# Resultados
print('')
print('MODELO - Linear Discriminant Analysis')
print('Tamanho: %0.2f Mb' % sz)
print('Linhas disponíveis: %d' % linhas)
print('Acurácia: %0.2f%%' % acuracia)
print('Precisão: %0.2f%%' % precision)
print('F1-Score: %0.2f%%' % f1)
print('Recall: %0.2f%%' % recall)
print('AUC: %.2f%%' % auc)
print('')
print('DADOS SOBRE PULVERIZAÇÃO')
print('Não Pulverizar %d' % npulverizar, 'linhas', '= %0.2f%%' % nqtd )
print('Pulverizar %d' % spulverizar, 'linhas', '= %0.2f%%' % sqtd)
print('')
print('TEMPO DE EXECUÇÃO')
print("--- %s segundo ---" % (time.time() - hora_inicial))
', delimiter=';',
                 encoding='ISO-8859-1')
df.head(5)

# Separando variaveis explicativas de preditivas
features = df.loc[:, df.columns != 'Pulverização '].values[:, 1:]
labels = df.loc[:, 'Pulverização '].values

# Calcula o tamanho do arquivo
sz = os.path.getsize('/Volumes/Macintosh HD 2/Mestrado - PPGTCA/Programas/Dados/dados.csv')
sz = ((sz / 1024) / 1024)
colunas = df.shape[1]

# Contador de Linhas do Arquivo
linhas = df['Data'].count()

# Mostra Estatisticas de váriavel Label de Pulverização
npulverizar = labels[labels == 0].shape[0]
spulverizar = labels[labels == 1].shape[0]
nqtd = ((npulverizar * 100) / linhas)
sqtd = ((spulverizar * 100) / linhas)

# O algoritmo requer dados de mesma escala
scaler = MinMaxScaler((-1, 1))
x = scaler.fit_transform(features)
y = labels

# Separando dados de treino e teste
x_train, x_test, y_train, y_test = train_test_split(x, y, test_size=0.3, random_state=7)

model = SVC()
model.fit(x_train, y_train)
resultado_lr = model.predict(x_test)
y_pred = model.predict(x_test)

# Avaliando Modelo
y_pred = model.predict(x_test)
acuracia = (accuracy_score(y_test, y_pred) * 100)

# Precisão
from sklearn.metrics import precision_score
precision = precision_score(y_test, resultado_lr) * 100

# Recall
from sklearn.metrics import recall_score
recall = recall_score(y_test, resultado_lr) * 100

# F1-Score
f1 = f1_score(y_test, resultado_lr) * 100

# calculate AUC
auc = roc_auc_score(y_test, resultado_lr) * 100

# Resultados
print('')
print('MODELO - Linear Discriminant Analysis')
print('Tamanho: %0.2f Mb' % sz)
print('Linhas disponíveis: %d' % linhas)
print('Acurácia: %0.2f%%' % acuracia)
print('Precisão: %0.2f%%' % precision)
print('F1-Score: %0.2f%%' % f1)
print('Recall: %0.2f%%' % recall)
print('AUC: %.2f%%' % auc)
print('')
print('DADOS SOBRE PULVERIZAÇÃO')
print('Não Pulverizar %d' % npulverizar, 'linhas', '= %0.2f%%' % nqtd )
print('Pulverizar %d' % spulverizar, 'linhas', '= %0.2f%%' % sqtd)
print('')
print('TEMPO DE EXECUÇÃO')
print("--- %s segundo ---" % (time.time() - hora_inicial))
