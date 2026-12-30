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
$sql = mysqli_query($cx, "SELECT DirVento FROM DADOS ORDER BY id DESC") or die(mysqli_error($cx));

//Lendo o último registro do banco de dados
$row = $sql->fetch_assoc();
$DirVento = $row[DirVento];

if(($DirVento>337.5 and  $DirVento<=360) or ($DirVento>= 0 and $DirVento<=22.5)){
    $direcaodovento = "Norte";
	echo "<b><font color='#FFFFFF' font size='5' style='text-align: left;'> $direcaodovento </font></b>" ;
}

if($DirVento>22.5 and $DirVento<=67.5){
    $direcaodovento = "Nordeste";
	echo "<b><font color='#FFFFFF' font size='5' style='text-align: left;'> $direcaodovento </font></b>" ;
}

if($DirVento>67.5 and $DirVento<=112.5){
    $direcaodovento = "Leste";
	echo "<b><font color='#FFFFFF' font size='5' style='text-align: left;'> $direcaodovento </font></b>" ;
}

if($DirVento>112.5 and $DirVento<=135.5){
    $direcaodovento = "Sudeste";
	echo "<b><font color='#FFFFFF' font size='5' style='text-align: left;'> $direcaodovento </font></b>" ;
}

if($DirVento>135.5 and $DirVento<=200.5){
    $direcaodovento = "Sul";
	echo "<b><font color='#FFFFFF' font size='5' style='text-align: left;'> $direcaodovento </font></b>" ;
}

if($DirVento>200.5 and $DirVento<=247.5){
    $direcaodovento = "Sudoeste";
	echo "<b><font color='#FFFFFF' font size='5' style='text-align: left;'> $direcaodovento </font></b>" ;
}

if($DirVento>247.5 and $DirVento<=292.5){
    $direcaodovento = "Oeste";
	echo "<b><font color='#FFFFFF' font size='5' style='text-align: left;'> $direcaodovento </font></b>" ;
}

if($DirVento>292.5 and $DirVento<=337.5){
    $direcaodovento = "Noroeste";
	echo "<b><font color='#FFFFFF' font size='5' style='text-align: left;'> $direcaodovento </font></b>" ;
}

if($DirVento<0 or $DirVento>360){
    $direcaodovento = "ERRO!";
	echo "<b><font color='#000000' font size='5' style='text-align: left;'> $direcaodovento </font></b>" ;
}

?>