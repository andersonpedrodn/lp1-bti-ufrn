#include <stdio.h>

int main() {
 int n;
 int i;
 int resultado = 1;

 printf("Digite um numero:");
    scanf("%d", &n);

    for (i = 1; i <= n; i++) {
        resultado *= i;
    }
    printf("O fatorial de %d é: %d\n", n, resultado);
    return 0; 
}