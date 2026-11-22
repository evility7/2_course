// ex_1
let a1 = 5;         
let name = "Name";   
let i = 0;            
let double = 0.23;   
let result = 1 / 0;    
let answer = true;    
let no = null;  

// ex_2
// Answer: 36 (height = 9, width = 4)

// ex_3
let j = 2;
let a = --j; 
let b = j++;

// ex_4
console.log('Котик' < 'котик' ? 'Правда' : 'Ложь');
console.log('Котик' < 'китик' ? 'Правда' : 'Ложь');
console.log('Кот' < 'Котик' ? 'Правда' : 'Ложь');
console.log('Привет' > 'Пока' ? 'Правда' : 'Ложь');
console.log(73 > '53' ? 'Правда' : 'Ложь');
console.log(false == 0 ? 'Правда' : 'Ложь');
console.log(54 > true ? 'Правда' : 'Ложь');
console.log(123 > false ? 'Правда' : 'Ложь');
console.log(true < '3' ? 'Правда' : 'Ложь');
console.log(3 < '5мм' ? 'Правда' : 'Ложь');
console.log(8 > '-2' ? 'Правда' : 'Ложь');
console.log('Привет' > 'Пока' ? 'Правда' : 'Ложь');
console.log(34 == '34' ? 'Правда' : 'Ложь');
console.log(null == undefined ? 'Правда' : 'Ложь');

/* 
"Котик" < "котик" 
"Котик" < "китик"   
"Кот" < "Котик" 
"Привет" > "Пока"   
73 > "53"     
false == 0        
54 > true          
123 > false         
true < "3"          
3 < "5мм"         
8 > "-2"            
34 == "34"          
null == undefined  
*/

// ex_5
let teacherName = 'Марина';
let name1 = prompt('Введите имя:');
(name1.toUpperCase().includes(teacherName.toUpperCase())) ? alert('Данные верны!\n') : alert('Неверные данные!\n');

// ex_6
let firstExam = false;
let secondExam = false;
let thirdExam = false;

if (firstExam && secondExam && thirdExam) {
  console.log('Студент переведен на следующий курс.\n');
} else if (firstExam || secondExam || thirdExam) {
  console.log('У студента есть пересдачи\n');
} else {
  console.log('Студент отчислен\n');
}

// ex_7
true + true;  
0 + "5";      
8 / Infinity; 
9 * "\n9";     
null - 1;     
"5" - 2;      
"5px" - 3;    
true - 3;    
7 || 0;       

// ex_8
for (let i = 1; i < 11; i++) {
  (i % 2 === 0) ? console.log(i + 2) : console.log(i + "мм");
}

// ex_9
// Вариант 1: Через объект
const daysOfWeekObj = {
  1: 'Понедельник',
  2: 'Вторник',
  3: 'Среда',
  4: 'Четверг',
  5: 'Пятница',
  6: 'Суббота',
  7: 'Воскресенье'
};

const userDayObj = Number(prompt('Введите номер дня недели: '));

if (daysOfWeekObj[userDayObj]) {
  alert(daysOfWeekObj[userDayObj]);
} else {
  alert('Номер дня недели введен неверно!');
}

// Вариант 2: Через массив
const daysOfWeekArr = [
  'Понедельник',
  'Вторник',
  'Среда',
  'Четверг',
  'Пятница',
  'Суббота',
  'Воскресенье'
];

const userDayArr = Number(prompt('Введите номер дня недели: '));

if (userDayArr >= 1 && userDayArr <= 7) {
  for (let i = userDayArr; i < daysOfWeekArr.length; i++) {
    alert(daysOfWeekArr[i]);
  }
  // alert(daysOfWeekArr[userDayArr - 1]);
} else {
  alert('Номер дня недели введен неверно!');
}

// ex_10
function fun(x = 1, y, z) {
    if (y == undefined || y == null) {
      y = prompt('Введите второй параметр: ');
    }
return x + " " + y + " " + z;
}

alert(fun(undefined, undefined, 3));

// ex_11
// Function Declaration
function params(a, b) {
    if (a === b) {
        return 4 * a;
    }
    return a * b;
}

// Function Expression
const par = function (a, b) {
    if (a === b) {
        return 4 * a;
    }
    return a * b;
}

// функция стрелка
const param = (a, b) => {
    if (a === b) {
        return 4 * a;
    }
    return a * b;
}