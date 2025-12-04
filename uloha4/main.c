#include <stdio.h>

void nacitajHistogram(int histogram[], int n, int m);
void vykresliHistogram(int histogram[], int m, char typ);

int main() {
    char typ;
    int n, m;

    scanf(" %c", &typ);
    if (typ != 'h' && typ != 'v') {
        printf("Neplatny mod vykresleni\n");
        return 1;
    }

    scanf("%d %d", &n, &m);

    int histogram[10] = {0};
    nacitajHistogram(histogram, n, m);

    vykresliHistogram(histogram, m, typ);

    return 0;
}

void nacitajHistogram(int histogram[], int n, int m) {
    for (int i = 0; i < n; i++) {
        int cislo;
        scanf("%d", &cislo);
        if (cislo >= m && cislo <= m + 8)
            histogram[cislo - m]++;
        else
            histogram[9]++;
    }
}

void vykresliHistogram(int histogram[], int m, char typ) {
    if (typ == 'h') {
        int maxCislo = m + 8;
        int tmp = maxCislo, maxCifry = 0;
        do {
            maxCifry++;
            tmp /= 10;
        } while (tmp > 0);

        for (int i = 0; i < 9; i++) {
            printf("%*d", maxCifry, m + i);
            if(histogram[i] > 0) printf(" ");
            for (int j = 0; j < histogram[i]; j++)
                printf("#");
            printf("\n");
        }

        if (histogram[9] > 0) {
            printf("invalid: ");
            for (int i = 0; i < histogram[9]; i++)
                printf("#");
            printf("\n");
        }

    } else { // typ == 'v'
        int maxVyska = 0;
        for (int i = 0; i < 10; i++)
            if (histogram[i] > maxVyska)
                maxVyska = histogram[i];

        for (int level = maxVyska; level > 0; level--) {
            if (histogram[9] >= level)
                printf("#");
            else
                printf(" ");

            for (int i = 0; i < 9; i++) {
                if (histogram[i] >= level)
                    printf("#");
                else
                    printf(" ");
            }
            printf("\n");
        }

        printf("i");
        for (int i = 0; i < 9; i++)
            printf("%d", (m + i) % 10);
        printf("\n");
    }
}
