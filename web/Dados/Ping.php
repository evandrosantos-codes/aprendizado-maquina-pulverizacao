<?php

header("Refresh:5");

$ip = "177.12.245.5";
exec("ping -c 3 $ip", $output, $result);
 
if($result == 0){
	$status = "Conectado";
	echo "<b><font color='#FFFFFF' font size='5' style='text-align: left;'> $status </font></b>" ;
}else{
	$status = "ERROR!";
	echo "<b><font color='#000000' font size='5' style='text-align: left;'> $status </font></b>" ;
}

?>