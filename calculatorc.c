#include <stdio.h>
#include <stdlib.h>
#include <gmp.h>

mpf_t number1, number2, result;
char operation;

int read_input() {
    char input[256];
    char num1_str[128], num2_str[128];
    printf("\033[90m Enter an expression. Arithmetic operators:\033[0m\n +\033[90m addition\033[0m -\033[90m subtraction\033[0m *\033[90m multiplication\033[0m /\033[90m division\033[0m\n q\033[90m to quit:\033[0m\n");
    if (!fgets(input, sizeof(input), stdin)) {
        return 0;
    }

    if (input[0] == 'q' || input[0] == 'Q') {
        return 0;
    }

    if (sscanf(input, "%127s %c %127s", num1_str, &operation, num2_str) == 3) {
        mpf_set_str(number1, num1_str, 10);
        mpf_set_str(number2, num2_str, 10);
        return 1;
    } else {
        printf("\033[31m Input error!\033[0m\n");
        return 2;
    }
}

void calculate() {
    switch (operation) {
        case '+':
            mpf_add(result, number1, number2);
            break;
        case '-':
            mpf_sub(result, number1, number2);
            break;
        case '*':
            mpf_mul(result, number1, number2);
            break;
        case '/':
            if (mpf_cmp_ui(number2, 0) != 0)
                mpf_div(result, number1, number2);
            else {
                printf("\033[31m Error: Division by zero!\033[0m\n");
                mpf_set_ui(result, 0);
            }
            break;
        default:
            printf("\033[31m Unknown operation!\033[0m\n");
            mpf_set_ui(result, 0);
    }
}

void print_result() {
    gmp_printf("\033[90m You entered:\033[0m %Ff %c %Ff = %Ff\n", number1, operation, number2, result);
}

int main() {
    mpf_set_default_prec(1024); // высокая точность для больших чисел

    mpf_init(number1);
    mpf_init(number2);
    mpf_init(result);

    while (1) {
        int status = read_input();
        if (status == 0) {
            printf("\033[90m Exit\033[0m\n");
            break;
        }
        if (status == 1) {
            calculate();
            print_result();
        }
    }

    mpf_clear(number1);
    mpf_clear(number2);
    mpf_clear(result);

    return 0;
}
