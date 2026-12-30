<?php
header("Refresh:5");
date_default_timezone_set('America/Sao_Paulo');
$data= date('d/m/Y');
$hora = date('H:i:s');

    echo "<b><font color='#FFFFFF' font size='3' style='text-align: left;'> Hora: $hora</font></b>" ;
    echo "\r\n";
    echo "<b><font color='#FFFFFF' font size='3' style='text-align: left;'> Data: $data\n</font></b>" ;
    
?>