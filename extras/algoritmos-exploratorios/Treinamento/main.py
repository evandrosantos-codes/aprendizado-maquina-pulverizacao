# Univeridade Tecologica Federal do Paraná - Câmpus Medianeira
# Programa de pós-graduação em Tenologicas Computacionais ao Agronégocio (PPGTCA)
# Linha de pesquisa: Tecnologicas Computacionais para Agricultura
# Docente = Gilvan Moisés Bertollo
# Discente = Evandro da Silva dos Santos

# Início do Sofware

if __name__ == '__main__':
    print('')
    print('Machine Learning - Trabalho PPGTCA')
    print('')
    print('|-------------------MENU---------------------|')
    print('|1 - Códigos Machine Learning - Classificação|')
    print('|2 - Códigos Machine Learning - Regressão    |')
    print('|0 - Voltar                                  |')
    print('|00 - Sair                                   |')
    print('|--------------------------------------------|')
    opc = int(input('Opção: '))
    print('')

    if opc == 1:
        print('|---------------CLASSIFICAÇÃO----------------|')
        print('|1 - XGBClassifier                           |')
        print('|2 - KNN                                     |')
        print('|3 - Decision Tree Classifier                |')
        print('|4 - Decision Tree Regressor                 |')
        print('|5 - Random Forest Classifier                |')
        print('|6 - Perceptron                              |')
        print('|0 - Voltar                                  |')
        print('|00 - Encerrar                               |')
        print('|--------------------------------------------|')
        opcao = int(input('Opção: '))
        print('')

        if opcao == 1:
            print('Código XGBClassifier')
        if opcao == 2:
            print('KNN')
        if opcao == 3:
            print('Decision Tree Classifier')
        if opcao == 4:
            print('Decision Tree Regressor')
        if opcao == 0:
            opcao = 1
        if opcao == 00:
            print('Encerrando Aplicação!!!')
            exit()

    if opc == 2:
        print('|-----------------REGRESSÃO------------------|')
        print('|1 - Logistic Regression                     |')
        print('|2 - Gaussian NB                             |')
        print('|3 - Linear Regresion                        |')
        print('|4 - SVM                                     |')
        print('|5 - Analise Linear Quadratica               |')
        print('|6 - Análise Discriminante Linear            |')
        print('|7 - Regressão PLS                           |')
        print('|8 - Regressão PLS Partial Least Squares     |')
        print('|0 - Voltar                                  |')
        print('|00 - Encerrar                               |')
        print('|--------------------------------------------|')

    if opc == 00:
        print('Finalizando Programa')
        exit()








