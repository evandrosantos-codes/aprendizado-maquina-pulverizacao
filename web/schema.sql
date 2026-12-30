-- Montado a partir das consultas do firmware e do PHP (os tipos foram inferidos).
CREATE DATABASE IF NOT EXISTS `iagrit23_DADOS_ESTACAO`;
CREATE TABLE IF NOT EXISTS `iagrit23_DADOS_ESTACAO`.DADOS (
  id INT AUTO_INCREMENT PRIMARY KEY,
  Data DATETIME DEFAULT CURRENT_TIMESTAMP,
  `Temp` FLOAT,
  `Umid` FLOAT,
  `PresAtm` FLOAT,
  `SenTermica` FLOAT,
  `PontOrvalho` FLOAT,
  `PluvAcum` FLOAT,
  `VelVento` FLOAT,
  `DirVento` FLOAT,
  `FormNuvens` FLOAT,
  `UmidSolo` FLOAT,
  `DecisionTreeClassifier` FLOAT,
  `DecisionTreeRegressor` FLOAT,
  `ExtraTreeClassifier` FLOAT,
  `GaussianNB` FLOAT,
  `LinearRegressor` FLOAT,
  `LogisticRegression` FLOAT,
  `OneClassSVM` FLOAT,
  `RandomForestClassifier` FLOAT,
  `RandomForestRegressor` FLOAT,
  `SupportVectorClassifier` FLOAT,
  `PrevTemp` FLOAT,
  `LinearDiscriminantAnalysis` FLOAT,
  `Acertos` FLOAT,
  `Pulv` FLOAT,
  `OneClassSVM` FLOAT,
  `LogisticRegression` FLOAT,
  `SupportVectorClassifier` FLOAT
);
CREATE DATABASE IF NOT EXISTS `iagrit23_estacao`;
CREATE TABLE IF NOT EXISTS `iagrit23_estacao`.usuario (
  usuario_id INT AUTO_INCREMENT PRIMARY KEY,
  usuario VARCHAR(50) NOT NULL,
  senha CHAR(32) NOT NULL
);
INSERT INTO `iagrit23_estacao`.usuario (usuario, senha) VALUES ('admin', MD5('admin'));
-- Usuario do banco (senha de exemplo: troque fora do ambiente de testes)
CREATE USER IF NOT EXISTS 'admin'@'%' IDENTIFIED BY 'admin';
CREATE USER IF NOT EXISTS 'admin'@'localhost' IDENTIFIED BY 'admin';
GRANT ALL ON `iagrit23_DADOS_ESTACAO`.* TO 'admin'@'%';
GRANT ALL ON `iagrit23_DADOS_ESTACAO`.* TO 'admin'@'localhost';
GRANT ALL ON `iagrit23_estacao`.* TO 'admin'@'%';
GRANT ALL ON `iagrit23_estacao`.* TO 'admin'@'localhost';
