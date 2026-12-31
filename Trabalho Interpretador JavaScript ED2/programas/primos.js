function ehPrimo(n)
{
    let i = 2;
    while (i <= Math.sqrt(n))
    {
        if (n % i == 0)
            return false;
        i++;
    }
    return n > 1;
}
let primos = [];
let num = 0;
do
{
    if (ehPrimo(num))
        primos.push(num);
    num++;
} while (primos.length < 10);
console.log("Os 10 primeiros primos:", primos);
