#include <stdio.h>
#include <math.h>

int main(void) {
    double x1, y1, x2, y2, x3, y3, a2, b2, c2, sum, Kx, Ky;

    printf("Enter vertix A(x1, y1): ");
    scanf("%lf %lf", &x1, &y1);
    printf("Enter vertix B(x2, y2): ");
    scanf("%lf %lf", &x2, &y2);
    printf("Enter vertix C(x3, y3): ");
    scanf("%lf %lf", &x3, &y3);

    a2 = (x3 - x2) * (x3 - x2) + (y3 - y2) * (y3 - y2); 
    b2 = (x1 - x3) * (x1 - x3) + (y1 - y3) * (y1 - y3); 
    c2 = (x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1); 

    sum = a2 + b2 + c2;

    if (sum == 0.0) {
        printf("Error: A=B=C.\n");
        return -1;
    }
    Kx = (a2 * x1 + b2 * x2 + c2 * x3) / sum;
    Ky = (a2 * y1 + b2 * y2 + c2 * y3) / sum;

    printf("The Lemoine point of the triangle: (%.6f, %.6f)\n", Kx, Ky);

    return 0;
}