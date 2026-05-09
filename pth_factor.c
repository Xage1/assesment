#include <stdio.h>
#include <math.h>

long pthfactor(long n, long p) {
    long factors[100000];
    long count = 0;

    long limit = (long)sqrt((double)n);
    for (long i = 1; i <= limit; i++) {
        if (n % i == 0) {
            factors[count++] = i;
            if (i != n / i) {
                factors[count++] = n / i;
            }
        }
    }

    for (long i = 0; i < count - 1; i++) {
        for (long j = i + 1; j < count; j++) {
            if (factors[i] > factors[j]) {
                long temp = factors[i];
                factors[i] = factors[j];
                factors[j] = temp;
            }
        }
    }

    if (p <= count) {
        return factors[p - 1];
    }
    return 0;
}

int main () {
    long n, p;
    scanf("%ld %ld", &n, &p);
    printf("%ld\n", pthfactor(n, p));
    return 0;
}