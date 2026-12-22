#include <stdio.h>
#include <stdlib.h>

typedef struct {
    double real;
    double imag;
} Complex;

Complex add(Complex *a, Complex *b, Complex *r) {
    r->real = a->real + b->real;
    r->imag = a->imag + b->imag;
    return *r;
}

Complex subtract(Complex *a, Complex *b, Complex *r) {
    r->real = a->real - b->real;
    r->imag = a->imag - b->imag;
    return *r;
}

Complex multiply(Complex *a, Complex *b, Complex *r) {
    r->real = a->real * b->real - a->imag * b->imag;
    r->imag = a->real * b->imag + a->imag * b->real;
    return *r;
}

int divide(Complex *a, Complex *b, Complex *r) {
    double denom = b->real * b->real + b->imag * b->imag;
    if (denom == 0)
        return 0;   // division by zero
    r->real = (a->real * b->real + a->imag * b->imag) / denom;
    r->imag = (a->imag * b->real - a->real * b->imag) / denom;
    return 1;
}

void display(const char *label, Complex *c) {
    if (c->imag >= 0)
        printf("%s: %.2f + %.2fi\n", label, c->real, c->imag);
    else
        printf("%s: %.2f - %.2fi\n", label, c->real, -c->imag);
}

int main() {
    Complex *c1 = (Complex *)malloc(sizeof(Complex));
    Complex *c2 = (Complex *)malloc(sizeof(Complex));
    Complex *res = (Complex *)malloc(sizeof(Complex));

    if (c1 == NULL || c2 == NULL || res == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    printf("Enter real and imaginary parts of first complex number: ");
    scanf("%lf %lf", &c1->real, &c1->imag);

    printf("Enter real and imaginary parts of second complex number: ");
    scanf("%lf %lf", &c2->real, &c2->imag);

    printf("\n");
    add(c1, c2, res);
    display("Sum", res);

    subtract(c1, c2, res);
    display("Difference", res);

    multiply(c1, c2, res);
    display("Product", res);

    if (divide(c1, c2, res))
        display("Quotient", res);
    else
        printf("Quotient: Error! Division by zero (second number is 0 + 0i).\n");

    free(c1);
    free(c2);
    free(res);

    return 0;
}
