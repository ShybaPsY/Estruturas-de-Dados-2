// funcao que chama ela mesma, bom para ver a pilha no F9
function fatorial(n)
{
    if (n <= 1)
        return 1;
    return n * fatorial(n-1);
}
for (let i=1; i<=5; i++)
    console.log(i + "! =", fatorial(i));
