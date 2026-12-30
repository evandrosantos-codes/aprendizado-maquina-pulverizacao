<?php

header("Refresh:5");
define ('HOST', 'localhost');
define ('USUARIO', 'admin');
define ('SENHA', 'admin');
define ('DB', 'iagrit23_DADOS_ESTACAO');

$cx = mysqli_connect(HOST, USUARIO, SENHA, DB) or die ('NÃO FOI POSSIVEL CONECTAR');

//selecionando o banco de dados 
$db = mysqli_select_db($cx);
 
//criando a query de consulta à tabela criada 
$sql = mysqli_query($cx, "SELECT SupportVectorClassifier FROM DADOS ORDER BY id DESC") or die(mysqli_error($cx));

//Lendo o último registro do banco de dados
$row = $sql->fetch_assoc();
$SupportVectorClassifier = $row[SupportVectorClassifier];

if($SupportVectorClassifier == 1){
    $pulverizacao = "SIM";
	echo "<b><font color='#FFFFFF' font size='5' style='text-align: left;'> $pulverizacao </font></b>" ;
}

if($SupportVectorClassifier== 0){
   $pulverizacao = "DESATIVADO";
   echo "<b><font color='#FFFFFF' font size='5' style='text-align: left;'> $pulverizacao</font></b>" ;
}

if($SupportVectorClassifier >1 or $SupportVectorClassifier<0){
   $pulverizacao = "ERROR!";
   echo "<b><font color='#FFFFFF' font size='5' style='text-align: left;'> $pulverizacao</font></b>" ;
}

 ?>