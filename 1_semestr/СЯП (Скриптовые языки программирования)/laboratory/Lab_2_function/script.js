// ex_1
function basicOperation (operation, value1, value2) {
    let result;

    switch(operation) {
        case '+':
            result = value1 + value2;
            break;
        case '-':
            result = value1 - value2;
            break;
        case '*':
            result = value1 * value2;
            break;
        case '/':
            result = value1 / value2;
            break;
        default:
            result = "Error: unknown operator";
    }

    return result;
}

// ex_2
let SumOfCubes = function (n) {
    let sum = 0;

    for(let i = 1; i <= n; i++) {
        sum += i**3;
    }

    return sum;
}

//ex_3
function AverageArray (numbers) {
    let sum = 0;

    for(let i = 0; i < numbers.length; i++) {
        sum += numbers[i];
    }

    return sum / numbers.length;
}

// ex_4
function Reverse (str) {
    let reversedStr = str.split('').reverse().join('');

    return reversedStr.replace(/[^a-zA-Z]/g, '');
}

// ex_5
function RepeatLine (n, str) {
    let result= '';
    
    for(let i = 0; i < n; i++) {
        result += str;
    }

    return result;
}

// ex_6
let getDifference = function(arr1, arr2) {
    let arr3 = [];

    for (let el of arr1) {
        if (!arr2.includes(el)) {
            arr3.push(el);
        }
    }
    
    return arr3;
}

console.log(basicOperation('+', 5, 3));
console.log(SumOfCubes(3));
console.log(AverageArray([1, 2, 3, 4, 5]));
console.log(Reverse("hello"));
console.log(RepeatLine(3, "Ha"));
console.log(getDifference([1, 2, 3], [3, 4, 5]));
