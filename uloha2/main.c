#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <unistd.h>


    int main(){
        int plnost;
        scanf("%d", &plnost);

        if(plnost == 1 || plnost == 0 || plnost == 2 || plnost == 3 || plnost == 4 || plnost == 5 || plnost == 6 || plnost == 7 || plnost == 9){
            int vyska;
            int sirka;
            scanf("%d", &vyska);
            scanf("%d", &sirka);
            int cislo = 0;


            if (plnost == 0)
            {
                for (int i= 1; i <= sirka; i++)
                {
                    for (int c= 1; c <= vyska; c++)
                    {
                        printf("x");
                    }
                    printf("\n");
                }


            }
            else if (plnost == 1)
            {
                for (int i= 1; i <= sirka; i++)
                {
                    if (i == 1 || i == sirka) 
                    {
                        for (int c= 1; c <= vyska; c++)
                        {
                            printf("x");
                        }
                        printf("\n");
                    }
                
                    else{
                        printf("x");
                        for (int c= 1; c <= (vyska-2); c++)
                            {
                                printf(" ");
                            }
                        printf("x\n");
                    }
                }
            }
            else if (plnost == 2)
            {

                for (int i= 1; i <= sirka; i++)
                {
                    if (i == 1 || i == sirka) 
                    {
                        for (int c= 1; c <= vyska; c++)
                        {
                            printf("x");
                        }
                        printf("\n");
                    }
                
                    else{
                        printf("x");
                        for (int c= 1; c <= (vyska-2); c++)
                            {

                                printf("%d", cislo);
                                if(cislo == 9)
                                {
                                    cislo=0;
                                }
                                else
                                cislo++;

                            }
                        printf("x\n");
                    }
                }
            }

            else if (plnost == 3)
            {
                for (int i= 1; i <= vyska; i++)
                {

                    for (int c= 1; c <= vyska; c++)
                    {
                        if( i == c){
                            printf("x");
                            break;
                        }
                        else
                            printf(" ");
                    }
                    printf("\n");
                }
                      
            }

            else if (plnost == 4)
            {
                for (int i= 1; i <= vyska; i++)
                {

                    for (int c= 1; c <= vyska; c++)
                    {
                        if( i + c == vyska + 1){
                            printf("x");
                        }
                        else
                            printf(" ");
                    }
                    printf("\n");
                }
                      
            }
            else if (plnost == 5)
            {
                for (int i= 1; i <= vyska; i++)
                {
                    for (int c= 1; c <= (2 * vyska) - 1; c++)
                    {
                        if (i == vyska)
                        {
                            printf("x");
                        }
                        else if(c == vyska -(i-1) || c == vyska + (i - 1))
                        {
                            printf("x");
                        }
                        else
                        {
                            printf(" ");
                        }
                    }
                    printf("\n");
                }


            }

            else if (plnost == 6)
            {
                for (int i= 1; i <= sirka; i++)
                {

                        for (int c= 1; c <= vyska; c++)
                        {
                            if( i == 1){
                                printf("x");
                            }
                            else if(c== ((vyska/2)+1))
                            {
                                printf("x");
                                break;
                            }
                            else
                            {
                                printf(" ");
                            }
                        }
                        printf("\n");
                      
            }

        }

            else if (plnost == 7)
            {
                for (int i = 1; i <= sirka; i++)
                {
                    if (i == 1 || i == ((sirka / 2) + 1))
                    {
                        for (int c = 1; c <= vyska; c++)
                        {
                            printf("x");
                        }
                        printf("\n");
                    }
                    else if (i > 1 && i < ((sirka / 2) + 1))
                    {
                        printf("x");
                        for (int c = 1; c <= (vyska - 2); c++)
                        {
                            printf(" ");
                        }
                        printf("x\n");
                    }
                    else
                    {
                        printf("x");
                        for (int c = 1; c <= (vyska - 1); c++)
                        {
                            printf(" ");
                        }
                        printf("\n");

                    }
                }
            }
            else if (plnost == 9)
            {

                for (int i= 1; i <= sirka; i++)
                {
                    if (i == 1 || i == sirka) 
                    {
                        for (int c= 1; c <= vyska; c++)
                        {
                            printf("x");
                        }
                        printf("\n");
                    }
                
                    else{
                        printf("x");
                        for (int c = 0; c < vyska - 2; c++)
                        {
                            int cislo = ((c * (sirka - 2) + (i - 1)) -1)% 10;
                            printf("%d", cislo);
                        }
                        printf("x\n");
                    }
                }
            }
        }
        else
        {
            printf("Neznamy obrazec\n");
        }
    }
