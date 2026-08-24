/*
 * Q14: Complex Number Addition using Pointers to Structures
 * ---------------------------------------------------------------
 * Defines struct Complex (real and imaginary parts). The function
 * addComplex(struct Complex *c1, struct Complex *c2, struct Complex
 * *result) uses pointers to modify the result structure directly.
 * main() declares two complex numbers, passes their addresses to
 * the function, and displays the sum.
 */

#include <stdio.h>

struct Complex {
    float real;
    float imag;
};

/* Adds c1 and c2 (via pointers) and stores the sum in *result
 * (also via pointer), so no value is returned or copied. */
void addComplex(struct Complex *c1, struct Complex *c2, struct Complex *result) {
    result->real = c1->real + c2->real;
    result->imag = c1->imag + c2->imag;
}

void printComplex(struct Complex *c) {
    if (c->imag >= 0)
        printf("%.2f + %.2fi\n", c->real, c->imag);
    else
        printf("%.2f - %.2fi\n", c->real, -c->imag);
}

int main(void) {
    struct Complex c1, c2, result;

    printf("Enter real and imaginary parts of first complex number: ");
    scanf("%f %f", &c1.real, &c1.imag);

    printf("Enter real and imaginary parts of second complex number: ");
    scanf("%f %f", &c2.real, &c2.imag);

    /* Pass addresses of c1, c2, and result to the function */
    addComplex(&c1, &c2, &result);

    printf("\nFirst complex number : ");
    printComplex(&c1);
    printf("Second complex number: ");
    printComplex(&c2);
    printf("Sum                  : ");
    printComplex(&result);

    return 0;
}