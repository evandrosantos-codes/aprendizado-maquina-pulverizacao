<?php
header("Refresh:5");
include ('conexao.php');

define ('HOST', 'localhost');
define ('USUARIO', 'admin');
define ('SENHA', 'admin');
define ('DB', 'iagrit23_estacao');

$conexao = mysqli_connect(HOST, USUARIO, SENHA, DB); 

if($conexao == 1){
	$status = "Conectado";
	echo "<b><font color='#FFFFFF' font size='5' style='text-align: left;'> $status </font></b>" ;
}else{
	$status = "ERROR!";
	echo "<b><font color='#000000' font size='5' style='text-align: left;'> $status </font></b>" ;
}

