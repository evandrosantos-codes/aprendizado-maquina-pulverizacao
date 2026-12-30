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
$sql = mysqli_query($cx, "SELECT FormNuvens FROM DADOS ORDER BY id DESC") or die(mysqli_error($cx));

//Lendo o último registro do banco de dados
$row = $sql->fetch_assoc();
$FormNuvens = $row[FormNuvens];

    if($FormNuvens >= 1500){
        $previsaodotempo = "SOL";
    	echo "<b><font color='#FFFFFF' font size='5' style='text-align: left;'> $previsaodotempo </font></b>" ;
    }
    
    if($FormNuvens >= 1000 and $FormNuvens < 1500 ){
        $previsaodotempo = "NUVENS";
    	echo "<b><font color='#FFFFFF' font size='5' style='text-align: left;'> $previsaodotempo </font></b>" ;
    }
    
    if($FormNuvens < 1000 and $FormNuvens >= 600){
        $previsaodotempo = "PROB. CHUVA";
    	echo "<b><font color='#FFFFFF' font size='4' style='text-align: left;'> $previsaodotempo </font></b>" ;
    }
    
    if($FormNuvens >= 200 and $FormNuvens < 600){
        $previsaodotempo = "CHUVA";
    	echo "<b><font color='#FFFFFF' font size='5' style='text-align: left;'> $previsaodotempo </font></b>" ;
    }
    
    if($FormNuvens <200 ){
        $previsaodotempo = "NEBLINA";
    	echo "<b><font color='#FFFFFF' font size='5' style='text-align: left;'> $previsaodotempo </font></b>" ;
    }

?>
