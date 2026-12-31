function faz_uma_repeticao_for(X, n)
{
    let i;
    let result=1;
    for (i=1; i<=n; i++)
        result=result * X;
    return result;
}
s = faz_uma_repeticao_for(2,4);
console.log("Resultado = ", s);
