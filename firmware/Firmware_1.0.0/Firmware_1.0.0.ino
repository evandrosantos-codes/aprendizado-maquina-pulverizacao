/*Biblioteca do sensor BME280*/
#include <Adafruit_BME280.h>
#define PressaoaNivelDoMar_HPA (1013.25)
Adafruit_BME280 bme;

/*Biblioteca para conexão com MySQL*/
#include <MySQL_Cursor.h>
#include <MySQL_Connection.h>
#include <MySQL_Encrypt_Sha1.h>
#include <MySQL_Packet.h>

/*Bibliotecas Diversas*/
#include <Ethernet.h>
#include <Wire.h>

IPAddress server_addr(192, 168, 0, 100);
char user[] = "admin";
char password[] = "admin";

/*Conexão com banco de dados*/
char INSERT_DATA[] = "INSERT INTO iagrit23_DADOS_ESTACAO.DADOS(id,Temp,Umid,PresAtm,SenTermica,PontOrvalho,PluvAcum,VelVento,Acertos,DirVento,FormNuvens,UmidSolo,DecisionTreeClassifier,DecisionTreeRegressor,ExtraTreeClassifier,GaussianNB,LinearRegressor,RandomForestClassifier,RandomForestRegressor) VALUES (%d,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s)";

EthernetClient client;
MySQL_Connection conn(&client);
MySQL_Cursor* cursor;

/*Bibliotecas de Aprendizagem de Máquina*/
#include "DecisionTreeClassifier.h"
#include "DecisionTreeRegressor.h"
#include "ExtraTreeClassifier.h"
#include "LinearDiscriminantAnalysis.h"
#include "LinearRegression.h"
#include "GaussianNB.h"
#include "RandomForestClassifier.h"
#include "RandomForestRegressor.h"
//#include "OneClassSVM.h"
//#include "LogisticRegression.h"
//#include "SupportVectorClassifier.h"

ProjetoUTFPR::AM::Modelo::DecisionTreeClassifier DTC_classifier;
ProjetoUTFPR::AM::Modelo::DecisionTreeRegressor DTR_regressor;
ProjetoUTFPR::AM::Modelo::ExtraTreeClassifier ETC_classifier;
ProjetoUTFPR::AM::Modelo::GaussianNB GNB_regression;
ProjetoUTFPR::AM::Modelo::LinearDiscriminantAnalysis LDA_discriminant;
ProjetoUTFPR::AM::Modelo::LinearRegression LR_regression;
ProjetoUTFPR::AM::Modelo::RandomForestClassifier RF_classifier;
ProjetoUTFPR::AM::Modelo::RandomForestRegressor RFR_regressor;
//ProjetoUTFPR::AM::Modelo::LogisticRegression LogR_regression;
//ProjetoUTFPR::AM::Modelo::OneClassSVM ocsvm_classifier;
//ProjetoUTFPR::AM::Modelo::SupportVectorClassifier SVC_classifier;

/*Definições*/
#define SEALEVELPRESSURE_HPA (1013.25)
#define pino_sinal_analogico_a5  A5

/* defines - LED */
#define LED_PIN                      13
#define LED_THRESHOLD                3.58 //* V

/*Conexão com Internet*/
byte mac[] = {0xDE, 0xAD, 0xBE, 0xEF, 0xFE, 0xED};
IPAddress ip(192, 168, 0, 15);

/*Váriaveis para Flags de Aprendizagem de Máquina
    As flags irão enviar os valores 0 e 1 para o banco de dados.
    0 - Não Pulverizar, 1 - Pulverizar*/
float db_ExtraTreeClassifier, db_GaussianNB, db_LogisticRegression, db_LinearRegression, db_LinearDiscriminantAnalysis,
      db_DecisionTreeRegressor, db_DecisionTreeClassifier, db_OneClassSVM, db_RandomForestRegressor,
      db_RandomForestClassifier, db_SupportVectorClassifier;

/*Váriaveis Sensor BME280*/
float db_id, db_Temp, db_Umid, db_Pres, db_Pluv, db_PluvAcum, db_AnenKMH, db_Acertos;

/*Váriaveis Umudade do solo*/
float db_Umid_solo;

/*Ponto de Orvalho*/
float db_Orvalho;

/*Formação de Nuvens*/
float db_AltNuvens;

/*variáveis sensor de Umid do solo*/
float es_ValorAnalogicoSolo, db_UmidSolo;

/*Váriaveis Pluv*/
// Constantes:
const int REED = 6;             //The reed switch outputs to digital pin 9
int val = 0;                    //Current value of reed switch
int old_val = 0;                //Old value of reed switch
int REEDCOUNT = 0;              //This is the variable that hold the count of switching

/*Direção do vento*/
int pin = A1;  // Declara o pino analógico 0 como "pin"
float db_DirVento;

/*Váriaveis Sensação Térmica*/
float db_SenTermica;

/*Váriavel Cartão de Memória*/
#include <SPI.h>
#include <SD.h>

const int chipSelect = 4;
const char *sdcard;
File dataFile;

void setup() {
  Serial.begin(9600);
  Ethernet.init(10);

  bool status;
  bme.begin();
  status = bme.begin(0x76);

  if (!status) {
    Serial.print("Sensor inativo, verifique a conexão");
    while (1);
  }

  Ethernet.begin(mac, ip);
  analogReference(DEFAULT);
}

void loop() {

  db_Temp = bme.readTemperature();
  db_Umid = bme.readHumidity();
  db_Pres = bme.readPressure() / 100.0F;

  /*Devido a falha nos sensores
    foram atribuidos valores aleatórios para testes*/
  db_DirVento = random(0, 360);
  db_AnenKMH = random(0, 15);

  Leitura(&db_id, &db_Temp, &db_Umid, &db_Pres, &db_SenTermica, &db_Orvalho, &db_Pluv, &db_PluvAcum, &db_AnenKMH, &db_Acertos, &db_DirVento, &db_AltNuvens, &db_UmidSolo,
          &db_DecisionTreeClassifier, &db_DecisionTreeRegressor, &db_ExtraTreeClassifier, &db_GaussianNB, &db_LogisticRegression, &db_LinearRegression,
          &db_LinearDiscriminantAnalysis, &db_RandomForestClassifier, &db_RandomForestRegressor, &db_SupportVectorClassifier, &db_OneClassSVM);

  EnviaDados(db_id, db_Temp, db_Umid, db_Pres, db_SenTermica, db_Orvalho, db_Pluv, db_PluvAcum, db_AnenKMH, db_Acertos, db_DirVento, db_AltNuvens, db_UmidSolo,
             db_DecisionTreeClassifier, db_DecisionTreeRegressor, db_ExtraTreeClassifier, db_GaussianNB, db_LogisticRegression, db_LinearRegression, db_LinearDiscriminantAnalysis, db_RandomForestClassifier,
             db_RandomForestRegressor, db_SupportVectorClassifier, db_OneClassSVM);

  /*Ponto de Orvalho*/
  double es_constanteA = 17.271;
  double es_constanteB = 237.7;
  double es_ponto = (es_constanteA * db_Temp) / (es_constanteB + db_Temp) + log(db_Umid * 0.01);
  db_Orvalho = (es_constanteB * es_ponto) / (es_constanteA - es_ponto);

  /*Altura das Nuvens*/
  db_AltNuvens = 125 * (db_Temp - db_Orvalho);

  /*Sensação Térmica*/
  //db_SenTermica = 33 + (((10 * sqrt(db_AnenKMH)) + 10.45 - db_AnenKMH)) * ((db_Temp - 33) / 22);
  float db_AnenMS = db_AnenKMH / 3.6;
  db_SenTermica = 0.81 * db_Temp + 0.01 * db_Umid * (0.99 * db_AnenMS - 0.16) + 0.0038 * db_Temp * db_Umid;

  /*Umidade do Solo*/
  es_ValorAnalogicoSolo = analogRead(pino_sinal_analogico_a5);
  db_UmidSolo = es_ValorAnalogicoSolo / 10;
  if (db_Umid_solo > 100) {
    db_Umid_solo = 0;
  }

  /*Pluviometro*/
  val = digitalRead(REED);
  if ((val == LOW) && (old_val == HIGH)) {
    //delay(10);
    REEDCOUNT = REEDCOUNT + 1;
    old_val = val;
    db_Pluv = 1;
    db_PluvAcum = REEDCOUNT * 0.25;
    db_PluvAcum = db_PluvAcum + db_PluvAcum;
  } else {
    db_Pluv = 0;
    old_val = val;
  }

  /*Clacula taxa de acertos*/
  if ((db_Pluv == 0) && (db_Temp >= 15 && db_Temp <= 30) && (db_Umid >= 55) && (db_AnenKMH >= 3 && db_AnenKMH <= 10)) {
    db_Acertos = 1;
  } else {
    db_Acertos = 0;
  }

  /*Cálculos Aprendizagem de Máquina*/
  float x_sample[] = {db_Pluv, db_Temp, db_Umid, db_AnenKMH};

  /*Decision Tree Classifier*/
  if (DTC_classifier.predictLabel(x_sample) == "sim" ) {
    db_DecisionTreeClassifier = 1;
  }
  if (DTC_classifier.predictLabel(x_sample) == "nao" ) {
    db_DecisionTreeClassifier = 0;
  }

  /*Decision Tree Regressor*/
  if (DTR_regressor.predictLabel(x_sample) == "sim" ) {
    db_DecisionTreeRegressor = 1;
  }
  if (DTR_regressor.predictLabel(x_sample) == "nao" ) {
    db_DecisionTreeRegressor = 0;
  }

  /*Extra Tree Classifier*/
  if (ETC_classifier.predictLabel(x_sample) == "sim" ) {
    db_ExtraTreeClassifier = 1;
  }
  if (ETC_classifier.predictLabel(x_sample) == "nao" ) {
    db_ExtraTreeClassifier = 0;
  }

  /*GaussianNB*/
  if (GNB_regression.predictLabel(x_sample) == "sim" ) {
    db_GaussianNB = 1;
  }
  if (GNB_regression.predictLabel(x_sample) == "nao" ) {
    db_GaussianNB = 0;
  }

  /*One Class SVM*/
  //  if (ocsvm_classifier.predictLabel(x_sample) == "sim" ) {
  //    db_OneClassSVM = 1;
  //  }
  //  if (ocsvm_classifier.predictLabel(x_sample) == "nao" ) {
  //    db_OneClassSVM = 0;
  //  }

  /*Linear Discriminant Analysis*/
  if (LDA_discriminant.predictLabel(x_sample) == "sim" ) {
    db_LinearDiscriminantAnalysis = 1;
  }
  if (LDA_discriminant.predictLabel(x_sample) == "nao" ) {
    db_LinearDiscriminantAnalysis = 0;
  }

  //  /*Logistic Regression*/
  //  if (LogR_regression.predictLabel(x_sample) == "sim" ) {
  //    db_LogisticRegression = 1;
  //  }
  //  if (LogR_regression.predictLabel(x_sample) == "nao" ) {
  //    db_LogisticRegression = 0;
  // }

  /*Random Forest Classifier*/
  if (RF_classifier.predictLabel(x_sample) == "sim" ) {
    db_RandomForestClassifier = 1;
  }
  if (RF_classifier.predictLabel(x_sample) == "nao" ) {
    db_RandomForestClassifier = 0;
  }

  /*Random Forest Regressor*/
  if (RFR_regressor.predictLabel(x_sample) == "sim" ) {
    db_RandomForestRegressor = 1;
  }
  if (RFR_regressor.predictLabel(x_sample) == "nao" ) {
    db_RandomForestRegressor = 0;
  }

  //  /*Support Vector Classifier*/
  //  if (SVC_classifier.predictLabel(x_sample) == "sim" ) {
  //    db_RandomForestRegressor = 1;
  //  }
  //  if (SVC_classifier.predictLabel(x_sample) == "nao" ) {
  //    db_RandomForestRegressor = 0;
  //  }


  /*Mostra do Serial*/
  Serial.println("<-------------NOVA LEITURA----------------->");
  Serial.println("Temp: " + (String)db_Temp + "°C");
  Serial.println("Umid Relativa: " + (String)db_Umid + " %");
  Serial.println("Pressão Atmosferica: " + (String)db_Pres + " hPa");
  Serial.println("Sensação Térmica: " + (String)db_SenTermica + "°C");
  Serial.println("Ponto de Orvalho: " + (String)db_Orvalho + "°C");
  Serial.println("Formação de Nuvens: " + (String)db_AltNuvens + " m");
  Serial.println("Umid do Solo: " + (String)db_UmidSolo + " %");
  Serial.println("Indíce Pluviometrico: " + (String)db_Pluv + " mm");
  Serial.println("Indíce Pluviometrico Acum: " + (String)db_PluvAcum + " mm");
  Serial.println("Vento: " + (String)db_AnenKMH + " Km/h");
  Serial.println("Dir.Vento: " + (String)db_DirVento + "°");
  Serial.println();

  /*Print Decision Tree Classifier*/
  if (db_DecisionTreeClassifier == 1) {
    Serial.println("DecisionTreeClassifier: Pulverizar");
  } else {
    Serial.println("DecisionTreeClassifier: Não Pulverizar");
  }

  /*Print Decision Tree Regressor*/
  if (db_DecisionTreeRegressor == 1) {
    Serial.println("DecisionTreeRegressor: Pulverizar");
  } else {
    Serial.println("DecisionTreeRegressor: Não Pulverizar");
  }

  /*Print Extra Tree Classifierr*/
  if (db_ExtraTreeClassifier == 1) {
    Serial.println("ExtraTreeClassifier: Pulverizar");
  } else {
    Serial.println("ExtraTreeClassifier: Não Pulverizar");
  }

  /*Print Gaussian NB*/
  if (db_GaussianNB == 1) {
    Serial.println("GaussianNB: Pulverizar");
  } else {
    Serial.println("GaussianNB: Não Pulverizar");
  }

  /*Print One Class SVM*/
  if (db_OneClassSVM == 1) {
    Serial.println("OneClassSVM: Pulverizar");
  } else {
    Serial.println("OneClassSVM: Não Pulverizar");
  }

  /*Print Linear Discriminant Analysis*/
  if (db_LinearDiscriminantAnalysis == 1) {
    Serial.println("LinearDiscriminantAnalysis: Pulverizar");
  } else {
    Serial.println("LinearDiscriminantAnalysis: Não Pulverizar");
  }

  /*Print LogisticRegression*/
  if (db_LogisticRegression == 1) {
    Serial.println("LogisticRegression: Pulverizar");
  } else {
    Serial.println("LogisticRegression: Não Pulverizar");
  }

  /*Print Random Forest Classifier*/
  if (db_RandomForestClassifier == 1) {
    Serial.println("RandomForestClassifier: Pulverizar");
  } else {
    Serial.println("RandomForestClassifier: Não Pulverizar");
  }

  /*Print Random Forest Regressor*/
  if (db_RandomForestRegressor == 1) {
    Serial.println("RandomForestRegressor: Pulverizar");
  } else {
    Serial.println("RandomForestRegressor: Não Pulverizar");
  }

  /*Support Vector Classifier*/
  if (db_SupportVectorClassifier == 1) {
    Serial.println("SupportVectorClassifier: Pulverizar");
  } else {
    Serial.println("SupportVectorClassifier: Não Pulverizar");
  }

  Serial.println("<-------------FIM LEITURA----------------->");
  Serial.println("");

}
/*------------Envia para banco de dados--------------------- */
void Leitura(float * db_id, float * db_Temp, float * db_Umid, float * db_Pres, float * db_SenTermica, float * db_Orvalho, float * db_Pluv,
             float * db_PluvAcum, float * db_AnenKMH, float * db_Acertos, float * db_DirVento, float * db_AltNuvens, float * db_UmidSolo, float * db_DecisionTreeClassifier,
             float * db_DecisionTreeRegressor, float * db_ExtraTreeClassifier, float * db_GaussianNB, float * db_LogisticRegression, float * db_LinearRegression, float * db_LinearDiscriminantAnalysis,
             float * db_OneClassSVM, float * db_RandomForestClassifier, float * db_RandomForestRegressor, float * db_SupportVectorClassifier) {

  Serial.println("Iniciando Leituras para o Banco de Dados");
  char  mensagem[20];
  byte atual, i = 0;
  atual = 255;

  if (Serial.available() > 0) {
    while (atual != 10) {
      if (Serial.available() > 0) {
        atual = Serial.read();
        //Serial.print((char)leitura);
        mensagem[i] = (char)atual;
        i++;
      }
    }
    i = 0;
    *db_id = atoi(strtok(mensagem, "|"));
    *db_Temp = atof(strtok(NULL, "|"));
    *db_Umid = atof(strtok(NULL, "|"));
    *db_Pres = atof(strtok(NULL, "|"));
    *db_SenTermica = atof(strtok(NULL, "|"));
    *db_Orvalho = atof(strtok(NULL, "|"));
    *db_Pluv = atof(strtok(NULL, "|"));
    *db_PluvAcum = atof(strtok(NULL, "|"));
    *db_AnenKMH = atof(strtok(NULL, "|"));
    *db_Acertos = atof(strtok(NULL, "|"));
    *db_DirVento = atof(strtok(NULL, "|"));
    *db_AltNuvens = atof(strtok(NULL, "|"));
    *db_UmidSolo = atof(strtok(NULL, "|"));
    *db_DecisionTreeClassifier = atof(strtok(NULL, "|"));
    *db_DecisionTreeRegressor = atof(strtok(NULL, "|"));
    *db_ExtraTreeClassifier = atof(strtok(NULL, "|"));
    *db_GaussianNB = atof(strtok(NULL, "|"));
    *db_LinearRegression = atof(strtok(NULL, "|"));
    *db_LinearDiscriminantAnalysis = atof(strtok(NULL, "|"));
    *db_RandomForestClassifier = atof(strtok(NULL, "|"));
    *db_RandomForestRegressor = atof(strtok(NULL, "|"));

    //*db_OneClassSVM = atof(strtok(NULL, "|"));
    //*db_LogisticRegression = atof(strtok(NULL, "|"));
    //*db_SupportVectorClassifier = atof(strtok(NULL, "|"));

  }
}

void EnviaDados(float id, float db_Temp, float db_Umid, float db_Pres, float db_SenTermica, float db_Orvalho, float db_Pluv , float db_PluvAcum, float db_AnenKMH, float db_Acertos,
                float db_DirVento, float db_AltNuvens, float db_UmidSolo, float db_DecisionTreeClassifier, float db_DecisionTreeRegressor,
                float db_ExtraTreeClassifier, float db_GaussianNB, float db_LogisticRegression, float db_LinearRegression, float db_LinearDiscriminantAnalysis, float db_OneClassSVM,
                float db_RandomForestClassifier, float db_RandomForestRegressor, float db_SupportVectorClassifier) {

  char query[2048];
  char Temp[10];
  char Umid[10];
  char Pres[10];
  char SenTermica[10];
  char PontOrvalho[10];
  char Pluv[10];
  char PluvAcum[10];
  char VelVento[10];
  char Acertos[10];
  char DirVento[10];
  char FormNuvens[10];
  char UmidSolo[10];
  char DecisionTreeClassifier[10];
  char DecisionTreeRegressor[10];
  char ExtraTreeClassifier[10];
  char GaussianNB[10];
  char LinearDiscriminantAnalysis[10];
  char RandomForestClassifier[10];
  char RandomForestRegressor[10];
  char LinearRegression[10];
  //char OneClassSVM[10];
  //char LogisticRegression[10];
  //char SupportVectorClassifier[10];

  int cont = 0;

  Serial.println("Iniciando Conexão");
  if (conn.connect(server_addr, 3306, user, password)) {
    delay(2000);

    MySQL_Cursor *cur_mem = new MySQL_Cursor(&conn);
    Serial.println("Conectou ao Banco de Dados");

    dtostrf(db_Temp, 4, 2, Temp);
    dtostrf(db_Umid, 4, 2, Umid);
    dtostrf(db_Pres, 4, 2, Pres);
    dtostrf(db_SenTermica, 4, 2, SenTermica);
    dtostrf(db_Orvalho, 4, 2, PontOrvalho);
    dtostrf(db_Pluv, 4, 2, Pluv);
    dtostrf(db_PluvAcum, 4, 2, PluvAcum);
    dtostrf(db_AnenKMH, 4, 2, VelVento);
    dtostrf(db_DirVento, 4, 2, DirVento);
    dtostrf(db_Acertos, 4, 2, Acertos);
    dtostrf(db_AltNuvens, 4, 2, FormNuvens);
    dtostrf(db_UmidSolo, 4, 2, UmidSolo);
    dtostrf(db_DecisionTreeClassifier, 1, 1, DecisionTreeClassifier);
    dtostrf(db_DecisionTreeRegressor, 1, 1, DecisionTreeRegressor);
    dtostrf(db_ExtraTreeClassifier, 1, 1, ExtraTreeClassifier);
    dtostrf(db_GaussianNB, 1, 1, GaussianNB);
    dtostrf(db_LinearRegression, 1, 1, LinearRegression);
    dtostrf(db_LinearDiscriminantAnalysis, 1, 1, LinearDiscriminantAnalysis);
    dtostrf(db_RandomForestClassifier, 1, 1, RandomForestClassifier);
    dtostrf(db_RandomForestRegressor, 1, 1, RandomForestRegressor);
    //dtostrf(db_LogisticRegression, 1, 1, LogisticRegression);
    //dtostrf(db_OneClassSVM, 1, 1, OneClassSVM);
    //dtostrf(db_SupportVectorClassifier, 1, 1, SupportVectorClassifier);

    sprintf(query, INSERT_DATA, cont++, Temp, Umid, Pres, SenTermica, PontOrvalho, PluvAcum, VelVento, Acertos, DirVento, FormNuvens, UmidSolo,
            DecisionTreeClassifier, DecisionTreeRegressor, ExtraTreeClassifier, GaussianNB, LinearRegression, LinearDiscriminantAnalysis, RandomForestClassifier,
            RandomForestRegressor);

    Serial.println("Converteu dados e enviou");

    cur_mem->execute(query);
    delete cur_mem;
    Serial.println("Executou query");
    delay(10000);
    Serial.println("Delay de 10 Segundos"); Serial.println("Arquivo Salvo."); //
  } else {
    Serial.println(); Serial.println("Falha na Conexao."); //
    conn.close();
  }
}
