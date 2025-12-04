#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

//priprava na bonus
void reset_color() {
  printf("\x1b[0m");
  fflush(stdout);
}

void set_red_color() {
  printf("\x1b[41;1m");
  fflush(stdout);
}

void move_right() {
  printf("\x1b[1C");
  fflush(stdout);
}

int main(int argc, char *argv[]) {

    char *vstupny_subor = NULL;
    char *hladany_text = NULL;
    char *vystupny_subor = NULL;
    int flag_i = 0;
    int flag_o = 0;

    int pocet_povinnych = 0;

    
    for (int i = 1; i < argc; i++)
    {
        if(strcmp(argv[i], "-i") == 0)
        {
            if (flag_i == 1)
            {
                printf("Parameter -i provided multiple times\n");
                return 1;
            }
            
            flag_i = 1;
        }

        else if(strcmp(argv[i], "-o") == 0)
        {
            if (flag_o == 1)
            {
                printf("Parameter -o provided multiple times\n");
                return 1;
            }
            
            flag_o = 1;

            i++;

            if (i >= argc)
            {
                printf("Missing output path\n");
                return 1;
            }

            vystupny_subor = argv[i];
            
        }
        else
        {
            pocet_povinnych++;
            if(pocet_povinnych == 1)
            {
                vstupny_subor = argv[i];
            }
            else if (pocet_povinnych == 2)
            {
                hladany_text = argv[i];
            }
            else
            {
                printf("Too many parameters provided\n");
                return 1;
            }
        }
    }

    if (vstupny_subor == NULL)
    {
        printf("Input path not provided\n");
        return 1;
    }
    if (hladany_text == NULL)
    {
        printf("Needle not provided\n");
        return 1;
    }
    
    FILE *vstup = fopen(vstupny_subor, "r");
    FILE *vystup = NULL;
    if(flag_o == 1)
    {
        vystup = fopen(vystupny_subor, "w");
    }
    else
    {
        vystup = stdout; 
    }

    char riadok[101];

    while (fgets(riadok, 101, vstup) != NULL)
    {
        
        int nasiel = 0;
        char riadok_lower[101];
        char hladany_lower[101];
        int len_hladany = strlen(hladany_text);
        int len_riadok = strlen(riadok);
        
        if (flag_i == 1)
        {
            
            for (int j = 0; riadok[j] != '\0'; j++)
            {
                riadok_lower[j] = tolower(riadok[j]);
            }
            riadok_lower[len_riadok] = '\0';
            
            for (int j = 0; hladany_text[j] != '\0'; j++)
            {
                hladany_lower[j] = tolower(hladany_text[j]);
            }
            hladany_lower[len_hladany] = '\0';
            
            if (strstr(riadok_lower, hladany_lower) != NULL)
            {
                nasiel = 1;
            }
        }
        else
        {
            if (strstr(riadok, hladany_text) != NULL)
            {
                nasiel = 1;
            }
        }
        
        if (nasiel == 1)
        {
            int i = 0;
            while (riadok[i] != '\0')
            {
                int zhoda = 1;
                for (int j = 0; j < len_hladany; j++)
                {
                    char c1 = riadok[i + j];
                    char c2 = hladany_text[j];
                    if (flag_i == 1)
                    {
                        c1 = tolower(c1);
                        c2 = tolower(c2);
                    }
                    if (c1 != c2)
                    {
                        zhoda = 0;
                        break;
                    }
                }
                    
                if (zhoda == 1)
                {
                    set_red_color();
                    for (int j = 0; j < len_hladany; j++)
                    {
                        fprintf(vystup, "%c", riadok[i]);
                        i++;
                    }
                    reset_color();
                }
                else
                {
                    fprintf(vystup, "%c", riadok[i]);
                    i++;
                }
            }
        }
    }

    
    fclose(vstup);
    if (flag_o == 1)
    {
        fclose(vystup);
    }
    
    return 0;
}