let var1 = 1;
let var2 = 2;
if (var1 == 1)
    console.log("var1 igual a 1");
else
    if (var1 != 1 && var2 == 2)
        console.log("var1 diferente de 1 e var2 igual a 2");
    else
        if (var1 >= 1000 || var2 <= -1000)
            console.log("var1 maior que 1000 ou var2 menor que -1000");
        else
            console.log("nenhuma das alternativas anteriores");

const calc = 2 + 2;
let svalor = '237';
console.log('Resultado: ', calc);
console.log('Resultado: ', calc.toString());
console.log('Resultado: ', parseInt(svalor));
console.log(!(calc > 3), Math.abs(-7.5), 2+(3-5*(2**3-3)-8));
