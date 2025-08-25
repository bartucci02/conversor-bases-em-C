// file: conversor_de_base_fracoes.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define PRECISION 5

//============================
// Funções Decimal -> outras bases
//============================
void dec_to_bin(double n) {
    long long int_part = (long long)n;
    double frac_part = n - int_part;

    // parte inteira
    if (int_part == 0) printf("0");
    else {
        int bin[64], i = 0;
        while (int_part > 0) {
            bin[i++] = int_part % 2;
            int_part /= 2;
        }
        for (int j = i - 1; j >= 0; j--)
            printf("%d", bin[j]);
    }

    // parte fracionária
    if (frac_part > 0) {
        printf(".");
        for (int i = 0; i < PRECISION && frac_part > 0; i++) {
            frac_part *= 2;
            int bit = (int)frac_part;
            printf("%d", bit);
            frac_part -= bit;
        }
    }
}

void dec_to_octal(double n) {
    long long int_part = (long long)n;
    double frac_part = n - int_part;

    if (int_part == 0) printf("0");
    else {
        int oct[64], i = 0;
        while (int_part > 0) {
            oct[i++] = int_part % 8;
            int_part /= 8;
        }
        for (int j = i - 1; j >= 0; j--)
            printf("%d", oct[j]);
    }

    if (frac_part > 0) {
        printf(".");
        for (int i = 0; i < PRECISION && frac_part > 0; i++) {
            frac_part *= 8;
            int digit = (int)frac_part;
            printf("%d", digit);
            frac_part -= digit;
        }
    }
}

void dec_to_hex(double n) {
    long long int_part = (long long)n;
    double frac_part = n - int_part;

    char hexchars[] = "0123456789ABCDEF";

    if (int_part == 0) printf("0");
    else {
        char hex[64];
        int i = 0;
        while (int_part > 0) {
            hex[i++] = hexchars[int_part % 16];
            int_part /= 16;
        }
        for (int j = i - 1; j >= 0; j--)
            printf("%c", hex[j]);
    }

    if (frac_part > 0) {
        printf(".");
        for (int i = 0; i < PRECISION && frac_part > 0; i++) {
            frac_part *= 16;
            int digit = (int)frac_part;
            printf("%c", hexchars[digit]);
            frac_part -= digit;
        }
    }
}

//============================
// Funções outras bases -> Decimal
//============================
double bin_to_dec(const char *bin) {
    double result = 0.0;
    const char *p = strchr(bin, '.');

    int len_int = (p ? p - bin : strlen(bin));

    // parte inteira
    for (int i = 0; i < len_int; i++)
        result = result * 2 + (bin[i] - '0');

    // parte fracionária
    if (p) {
        double base = 0.5;
        for (int i = 1; p[i]; i++) {
            if (p[i] == '1') result += base;
            base /= 2;
        }
    }
    return result;
}

double oct_to_dec(const char *oct) {
    double result = 0.0;
    const char *p = strchr(oct, '.');

    int len_int = (p ? p - oct : strlen(oct));
    for (int i = 0; i < len_int; i++)
        result = result * 8 + (oct[i] - '0');

    if (p) {
        double base = 1.0 / 8;
        for (int i = 1; p[i]; i++) {
            result += (oct[i] - '0') * base;
            base /= 8;
        }
    }
    return result;
}

double hex_to_dec(const char *hex) {
    double result = 0.0;
    const char *p = strchr(hex, '.');

    int len_int = (p ? p - hex : strlen(hex));
    for (int i = 0; i < len_int; i++) {
        char c = hex[i];
        int val = (c >= '0' && c <= '9') ? c - '0'
                  : (c >= 'A' && c <= 'F') ? c - 'A' + 16
                  : (c >= 'a' && c <= 'f') ? c - 'a' + 16 : 0;
        result = result * 16 + val;
    }

    if (p) {
        double base = 1.0 / 16;
        for (int i = 1; p[i]; i++) {
            char c = p[i];
            int val = (c >= '0' && c <= '9') ? c - '0'
                      : (c >= 'A' && c <= 'F') ? c - 'A' + 10
                      : (c >= 'a' && c <= 'f') ? c - 'a' + 10 : 0;
            result += val * base;
            base /= 16;
        }
    }
    return result;
}

//============================
// Menu
//============================
void menu() {
    char numero[64];
    int baseOrigem, baseDestino;

    printf("\n============================================\n");
    printf("Conversor de bases com fracao\n");
    printf("============================================\n");
    printf("Digite o numero: ");
    scanf("%s", numero);

    printf("Base do numero fornecido (1=Dec, 2=Bin, 3=Oct, 4=Hex): ");
    scanf("%d", &baseOrigem);

    printf("Converter para (1=Dec, 2=Bin, 3=Oct, 4=Hex): ");
    scanf("%d", &baseDestino);

    double decimal = 0.0;

    if (baseOrigem == 1) decimal = atof(numero);
    else if (baseOrigem == 2) decimal = bin_to_dec(numero);
    else if (baseOrigem == 3) decimal = oct_to_dec(numero);
    else if (baseOrigem == 4) decimal = hex_to_dec(numero);
    else {
        printf("Base invalida!\n");
        return;
    }

    printf("Resultado: ");
    if (baseDestino == 1) printf("%lf", decimal);
    else if (baseDestino == 2) dec_to_bin(decimal);
    else if (baseDestino == 3) dec_to_octal(decimal);
    else if (baseDestino == 4) dec_to_hex(decimal);
    else printf("Base invalida!");
    printf("\n");
}

int main() {
    char sair;
    do {
        menu();
        printf("\nDeseja sair? (s/n): ");
        scanf(" %c", &sair);
    } while (sair != 's' && sair != 'S');
    return 0;
}
