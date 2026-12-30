<?php
define ('HOST', 'localhost');
define ('USUARIO', 'admin');
define ('SENHA', 'admin');
define ('DB', 'iagrit23_DADOS_ESTACAO');

$conexao_dados = mysqli_connect(HOST, USUARIO, SENHA, DB) or die ('NÃO FOI POSSIVEL CONECTAR');

if($conexao_dados== 1){
	$status = "Conectado";
	echo "<b><font color='#FFFFFF' font size='5' style='text-align: left;'> $status </font></b>" ;
}else{
	$status = "ERROR!";
	echo "<b><font color='#000000' font size='5' style='text-align: left;'> $status </font></b>" ;
}
