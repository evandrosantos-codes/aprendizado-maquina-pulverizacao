<?php

header("Refresh:5");
define ('HOST', 'localhost');
define ('USUARIO', 'admin');
define ('SENHA', 'admin');
define ('DB', 'iagrit23_DADOS_ESTACAO');

$cx = mysqli_connect(HOST, USUARIO, SENHA, DB) or die ('NÃO FOI POSSIVEL CONECTAR');

// Consulta ao banco de dados para contar as linhas da tabela
$resultado = mysqli_query($cx, "SELECT COUNT(*) FROM DADOS");
 
// Armazenando o resultado da consulta na variﾃ｡vel $total
$total = mysqli_fetch_row($resultado);
 
// Exibindo o total de linhas da tabela no banco de dados
echo "<b><font color='#000000' font size='5' style='text-align: left;'> Total de linhas:  $total[0]</font></b>" ;
echo "<br>";

$sql = "SELECT COUNT(*) FROM DADOS WHERE DecisionTreeClassifier='1'";  //Consulta SQL para contar quantas linhas possuem o valor igual na tabela. 
$result = $cx->query($sql);   //Executa a consulta SQL. 
 if ($result->num_rows > 0) {  //Verifica se houve resultados na consulta. 
    while($row = $result->fetch_assoc()) {   //Percorre todos os resultados da consulta. 
        echo "Decision Tree Classifier PULVERIZAR: ".$row["COUNT(*)"]; //Imprime a quantidade de linhas com o valor igual.
        $TotalSim;
        echo "<br>";
    }   
 }else{   //Caso não haja resultados na consulta. 
     echo "Nenhum resultado encontrado.";   //Imprime mensagem informando que não houve resultados da consulta. 
 }  
 
$sql = "SELECT COUNT(*) FROM DADOS WHERE DecisionTreeClassifier='0'";  //Consulta SQL para contar quantas linhas possuem o valor igual na tabela. 
$result = $cx->query($sql);   //Executa a consulta SQL. 
 if ($result->num_rows > 0) {  //Verifica se houve resultados na consulta. 
    while($row = $result->fetch_assoc()) {   //Percorre todos os resultados da consulta. 
        echo "Decision Tree Classifier NÃO PULVERIZAR: ".$row["COUNT(*)"]; //Imprime a quantidade de linhas com o valor igual.
        echo "<br>";
        $Porcent = $total/$Resultado;
        echo "$Porcent %";
    }   
 }else{   //Caso não haja resultados na consulta. 
     echo "Nenhum resultado encontrado.";   //Imprime mensagem informando que não houve resultados da consulta. 
 }

$porcentagem = $TotalSim / $total;
echo "$porcentagem";




?>