// Пременная изменения скорости .
unsigned long _move_time ;
// == Выбор действий
void move_case ( char bt_input ){
switch (bt_input){
// Вперед
case 'F' :
forward ( ) ;
break;
// Назад
case 'B' :
backward () ;
break;
// Влево
case 'L' :
left ( ) ;
break;
// Вправо
case 'R' :
right ();
break;
// Стоп
case 'S' :
_stop() ;
break;
// Скорость 0%
case '0' :
_move_time = 0;
break;
// Скорость 10%
case '1':
_move_time =50;
break;
// Скорость 20%
case '2' :
_move_time = 100;
break;
// Скорость 30%
case '3':
_move_time =150;
break;
// Скорость 40%
case '4' :
_move_time = 200;
break;
// Скорость 50%
case '5' :
_move_time =250;
break;
// Скорость 60%
case '6' :
_move_time = 300;
break;
// Скорость 70%
case '7':
_move_time =350 ;
break;
case '8':
// Скорость 80%
_move_time = 400;
break;
// Скорость 90%
case '9' :
_move_time =450;
break;
// Скорость 100%
case 'q' :
_move_time = 500;
break;
case 'Х' :
//switch_reJ 1rn 1;
break;
case 'X':
//switch rej irn О;
break;
case 'D':
_stop();
break;
}

}