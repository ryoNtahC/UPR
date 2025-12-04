#include <stdio.h>
#include <stdlib.h>


int medzeraSkip(char riadky[])
{
    int medzera_counter = 0;
    while (riadky[medzera_counter] == ' ') {
    medzera_counter++;
    }
    return medzera_counter;
}

void spocitaj(char riadky[], int *male, int *velke, int *medzery)
{
    *male = 0;
    *velke = 0;
    *medzery = 0;
        for (int i = 0; riadky[i] != '\0'; i++)
    {
        if(riadky[i] >= 'A' && riadky[i] <= 'Z')
        {
            (*velke)++;
        }
        else if(riadky[i] >= 'a' && riadky[i] <= 'z')
        {
            (*male)++;
        }
        else if (riadky[i] == ' ')
        {
            (*medzery)++;
        }
    }
}

int jednoSlovo(char riadky[], char slovo[], int start)
{
    int j = 0;
    while (riadky[start] != ' ' && riadky[start] != '\0' && riadky[start] != '\n') {
        slovo[j] = riadky[start];
        j++;
        start++;
    }
    slovo[j] = '\0';
    return start;

}

void normalizujSlovo(char slovo[])
{
    int velke_pismenko = 0;
    for(int i = 0; slovo[i] != '\0'; i++)
    {
        if(slovo[i] >= 'A' && slovo[i] <= 'Z')
        {
            velke_pismenko = 1;
            break;
        }
    }


    if(velke_pismenko == 1)
    {
        if(slovo[0] >= 'a' && slovo[0] <= 'z')
        {
            slovo[0] -= 32;
        }

        for (int i = 1; slovo[i] != '\0'; i++)
        {
            if(slovo[i] >= 'A' && slovo[i] <= 'Z')
            {
                slovo[i] += 32;
            }
        }
    }

    else
    {
        for (int i = 0; slovo[i] != '\0'; i++)
        {
            if(slovo[i] >= 'a' && slovo[i] <= 'z')
            {
                slovo[i] -= 32;
            }
        }
    }

    int opakovak = 0;
    for (int i = 0; slovo[i] != '\0'; i++)
    {
        if(i == 0 || slovo[i] != slovo[i-1])
        {
            slovo[opakovak] = slovo[i];
            opakovak++;
        }
    }
    slovo[opakovak] = '\0';
}

int moj_atoi(char *char_n)
{
    int i = 0;
    int navrat = 0;

    while (char_n[i] != '\0' && char_n[i] != '\n')
    {
        navrat = (char_n[i] - 48) + navrat * 10;
        i++;
    }

    return navrat;
}



int main() {
    char riadky[51];
    char slovo[51];
    char char_n[51];
    int n;
    int male = 0;
    int velke = 0;
    int medzery = 0;


    fgets(char_n, 51, stdin);
    n = moj_atoi(char_n);

    for(int i = 0; i < n; i++)
    {
        fgets(riadky, 51, stdin);
        spocitaj(riadky, &male, &velke, &medzery);

        int male_OG = male;
        int velke_OG = velke;
        int medzery_OG = medzery;

        int male_Normalizovany = 0;
        int velke_Normalizovany = 0;
        int medzery_Normalizovany = 0;


        int start = medzeraSkip(riadky);

        while (riadky[start] != '\0' && riadky[start] != '\n') 
        {
            start = jednoSlovo(riadky, slovo, start);
            normalizujSlovo(slovo);
            spocitaj(slovo, &male, &velke, &medzery);
            male_Normalizovany += male;
            velke_Normalizovany += velke;
            medzery_Normalizovany++;
            printf("%s", slovo);

            int docasik = start + medzeraSkip(&riadky[start]);
            if (riadky[docasik] != '\0' && riadky[docasik] != '\n')
            {
                printf(" ");
            }

            start = docasik;
        }

        if(medzery_Normalizovany > 0)
        {
            medzery_Normalizovany--;   
        }

        printf("\n");

        printf("lowercase: %d -> %d\n", male_OG, male_Normalizovany);
        printf("uppercase: %d -> %d\n", velke_OG, velke_Normalizovany);
        printf("spaces: %d -> %d\n", medzery_OG, medzery_Normalizovany);
        if(i != (n-1))
        {
            printf("\n");
        }
    }

}