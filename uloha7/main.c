#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>


typedef struct {
    int den;
    char *nazov_akcie;
    float start_hodnota;
    float end_hodnota;
    int obchod_count;

} Zaznam_akcie;


char* formatovanu_value(int obchod_count)
{
    char chytak[16];
    sprintf(chytak, "%d", obchod_count);

    int dlzka = strlen(chytak);
    int pocet_podtrznikov = (dlzka - 1) / 3;
    
    char *konecnik = malloc(dlzka + pocet_podtrznikov + 1);
    if (!konecnik) {
        fprintf(stderr, "Nealokoval si more\n");
        return NULL;
    }
    konecnik[dlzka + pocet_podtrznikov] = '\0';

    int y = 0;
    int pocitak = 0;
    
    for (int i = (dlzka + pocet_podtrznikov) - 1; i >= 0; i--) {
        if (pocitak == 3) {
            konecnik[i] = '_';
            pocitak = 0;
        } else {
            konecnik[i] = chytak[(dlzka - y) - 1];
            y++;
            pocitak++;
        }
    }

    return konecnik;
}


int main(int argc, char *argv[]) {
    
    if(argc < 3)
    {
        printf("Wrong parameters\n");
        exit(1) ;
    }

    char *nazov_akcie = argv[1];
    int n = atoi(argv[2]);


    Zaznam_akcie *zaznamy = malloc(sizeof(Zaznam_akcie) * n);
    char riadok[101];
    int maximus = 0;
    int index_maximus = -13;   //toto tu je random zaporne čislo len nech sa to nepokazi ked to je 0

    for (int i = 0; i < n; i++)
    {
        fgets(riadok, sizeof(riadok), stdin);
        riadok[strcspn(riadok, "\n")] = 0;
        zaznamy[i].den = atoi(strtok(riadok, ","));
        char *nazov = strtok(NULL, ",");
        zaznamy[i].nazov_akcie = malloc(strlen(nazov) + 1); //tu si dať pozor že tam treba \0
        strcpy(zaznamy[i].nazov_akcie, nazov);
        zaznamy[i].start_hodnota = atof(strtok(NULL, ","));
        zaznamy[i].end_hodnota = atof(strtok(NULL, ","));
        zaznamy[i].obchod_count = atoi(strtok(NULL, ","));

        if (strcmp(zaznamy[i].nazov_akcie, nazov_akcie) == 0) {

            if (zaznamy[i].obchod_count > maximus)
            {
                maximus = zaznamy[i].obchod_count;
                index_maximus = i;
            }
        }
    }

    printf("<html>\n<body>\n");
    printf("<div>\n");
    if (index_maximus == -13) {
        printf("Ticker %s was not found\n", nazov_akcie);
        printf("</div>\n");
    } else 
    {
        printf("<h1>%s: highest volume</h1>\n", nazov_akcie);
        printf("<div>Day: %d</div>\n", zaznamy[index_maximus].den);
        printf("<div>Start price: %.2f</div>\n", zaznamy[index_maximus].start_hodnota);
        printf("<div>End price: %.2f</div>\n", zaznamy[index_maximus].end_hodnota);
        char *sformatovany = formatovanu_value(zaznamy[index_maximus].obchod_count);
        printf("<div>Volume: %s</div>\n", sformatovany);
        free(sformatovany);
        printf("</div>\n");

    }

    printf("<table>\n");
    printf("<thead>\n");
    printf("<tr><th>Day</th><th>Ticker</th><th>Start</th><th>End</th><th>Diff</th><th>Volume</th></tr>\n");
    printf("</thead>\n");
    printf("<tbody>\n");

    for (int i = n - 1; i >= 0; i--) {
        printf("<tr>\n");
        float rozdiel = (zaznamy[i].end_hodnota - zaznamy[i].start_hodnota);

        if (strcmp(zaznamy[i].nazov_akcie, nazov_akcie) == 0){
            printf("\t<td><b>%d</b></td>\n", zaznamy[i].den);
            printf("\t<td><b>%s</b></td>\n", zaznamy[i].nazov_akcie);
            printf("\t<td><b>%.2f</b></td>\n", zaznamy[i].start_hodnota);
            printf("\t<td><b>%.2f</b></td>\n", zaznamy[i].end_hodnota);
            printf("\t<td><b>%.2f</b></td>\n", rozdiel);
            char *sformatovany = formatovanu_value(zaznamy[i].obchod_count);
            printf("\t<td><b>%s</b></td>\n", sformatovany);
            free(sformatovany);
        }
        else
        {
            printf("\t<td>%d</td>\n", zaznamy[i].den);
            printf("\t<td>%s</td>\n", zaznamy[i].nazov_akcie);
            printf("\t<td>%.2f</td>\n", zaznamy[i].start_hodnota);
            printf("\t<td>%.2f</td>\n", zaznamy[i].end_hodnota);
            printf("\t<td>%.2f</td>\n", rozdiel);
            char *sformatovany = formatovanu_value(zaznamy[i].obchod_count);
            printf("\t<td>%s</td>\n", sformatovany);
            free(sformatovany);
        }

        printf("</tr>\n");

    }

    printf("</tbody>\n</table>\n</body>\n</html>\n");

    for (int i = 0; i < n; i++)
    {
        free(zaznamy[i].nazov_akcie);
    }
    free(zaznamy);
    
    }