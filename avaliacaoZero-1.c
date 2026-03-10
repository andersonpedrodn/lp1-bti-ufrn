#include <stdio.h>

int main() {
 int n;
 int i = 1;

 printf("Digite um numero inteiro positivo:");
    scanf("%d", &n);

    while (i <= n) {
        printf("%d ", i);
        i++;
    }
    printf("\n Fim do programa");

    return 0; 
}