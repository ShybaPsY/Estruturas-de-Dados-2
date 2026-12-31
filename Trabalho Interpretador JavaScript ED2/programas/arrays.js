// operacoes com array
let array = ['oi', 2.0, 5, [10, 20]];
console.log(array[0]);
console.log(array[3]);
console.log(array[3][1]);

let frutas = ['laranja', 'banana', 'abacaxi'];
frutas.sort();
console.log(frutas);
console.log(frutas.length);
frutas.unshift('ameixa');
frutas.push('uva');
console.log(frutas);
let primeiro = frutas.shift();
let ultimo = frutas.pop();
console.log(primeiro, ultimo, frutas);

frutas.push([3, 2, 1]);
frutas.push([[9.9, ['a', 'b']]]);
console.log(frutas);
frutas[3].sort();
frutas[0] = 'kiwi';
console.log(frutas);
