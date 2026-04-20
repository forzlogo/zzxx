#include <iostream>
#include <limits>
#include "task.h"


void DisplayMenu(int exit_number) { 
  std::cout << "Введите номер задачи : \n\n" ; 
  std::cout<<"1)Создайте сущность Имя, которая описывается тремя параметрами: Фамилия, Личное имя, Отчество.\n" ; 
  std::cout<<"2)Объедините сущности Человек из задачи 1.2 и Имя из задачи 1.3 таким образом, чтобы имя человека задавалось с использованием сущности 1.3, а не строки.\n" ; 
  std::cout<<"3)Человек с родителем. Измените сущность Человек из задачи 2.2, добавив ему возможность задавать третий параметр: Отец, где Отец — это тоже Человек\n";
  std::cout<<"4-5)Создайте сущность Ломаная ,Ломаная может быть создана без указания каких-либо параметров , В любой момент к имеющимся Точкам можно добавить новые Точки , Может возвращать общую длину Ломаной.  .\n" ; 
 
  std::cout<<exit_number<<")Exit!\n>>" ;
}



int GetNumberTask(int min_number , int max_number) { 
  int task_number;



  while (true) {
    if (!(std::cin >> task_number)) {
      std::cin.clear();
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      std::cerr << "Ошибка! Введите число от " <<min_number << " до " <<max_number<<" :\n";
      std::cout<<"Чтобы выйти введите '"<<max_number + 1 <<"'\n>>"  ; 
      continue;
    }

    if (task_number == max_number+1) { 
      break;
    }
    if (task_number > max_number || task_number < min_number) { 
      std::cerr << "Ошибка! Введите число от " <<min_number << " до " <<max_number<<" :\n";
      std::cout<<"Чтобы выйти введите '"<<max_number + 1 <<"'\n>>"  ; 
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      continue;
    }
    
    break ;
  }
  return task_number ;
}



int main() { 




  
  
  
  int const min_task = 1 , max_task = 4; 
  DisplayMenu(max_task+1);

  int number_task = GetNumberTask(min_task , max_task) ;
  int exit_programm = false ;
  while (!exit_programm) { 
    
    switch (number_task) 
    {
    case 1:
      std::cout<<"Задача 1 : \n" ; 
      TaskOne() ; 
      exit_programm = true ;
      break ;
    
    case 2 :
      std::cout<<"Задача 2 : \n" ; 
      TaskTwo() ; 
      exit_programm = true ;
      break ; 
    case 3 :
      std::cout<<"Задача 3 : \n" ; 
      TaskThree() ; 
      exit_programm = true ;
      break;
    case 4:
      std::cout<<"Задача 4 : \n" ; 
      TaskFour() ; 
      exit_programm = true ;
      break;
    case max_task+1:
      std::cout<<"Выход : \n" ;
      // TaskFive() ; 
      // std::cout<<"ответ :" << TaskFour("4+2-2+3"); 
      exit_programm = true ;
      break;
      
    }

}
  return 0 ;
}