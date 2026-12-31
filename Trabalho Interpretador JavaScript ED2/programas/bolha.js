function ordena(vet)
{
    let i, j, aux;
    for (i=0; i<vet.length-1; i++)
    {
        for (j=0; j<vet.length-1-i; j++)
        {
            if (vet[j] > vet[j+1])
            {
                aux = vet[j];
                vet[j] = vet[j+1];
                vet[j+1] = aux;
            }
        }
    }
}
let vet = [42, 7, 19, 3, 88, 25];
console.log("Antes:", vet);
ordena(vet);
console.log("Depois:", vet);
