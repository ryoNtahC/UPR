#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <unistd.h>


int main() {
    int cislo = 250;
    int bankovky[] = {5000, 2000, 1000, 500, 200, 100};
    int pocet[7];

    for (int i = 0; i < 7; i++)
    {
        pocet[i] = 0;
    }
    
    while(100<= cislo)
    {
        for (int i = 0; i < 6; i++)
        {
            while(cislo >= bankovky[i])
            {
                pocet[i]++;
                cislo = cislo - bankovky[i];

            }
            printf("Bankovka %d: %d \n", bankovky[i], pocet[i]);
        }
        
        
    }


}
