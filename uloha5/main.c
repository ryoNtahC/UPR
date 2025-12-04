#include <stdio.h>
#include <stdlib.h>

#define MAX_ZELVICKY 3

enum Direction {
    RIGHT = 0,
    DOWN,
    LEFT,
    UP,
};

struct Turtle {
    int posY, posX;
    enum Direction smer;
    int ono_to_zije;
};

void rotate_right(struct  Turtle *t) 
{
    t->smer = (t->smer + 1) % 4;
}

void rotate_left(struct Turtle *t) 
{
    t->smer = (t->smer + 3) % 4;
}

void move_turtle(struct  Turtle *t, int rows, int cols) 
{
    if (t->smer == RIGHT) t->posX = (t->posX + 1) % cols;
    else if (t->smer == DOWN) t->posY = (t->posY + 1) % rows;
    else if (t->smer == LEFT) t->posX = (t->posX - 1 + cols) % cols;
    else if (t->smer == UP) t->posY = (t->posY - 1 + rows) % rows;
}

void toggle_pixel(char *area, int rows, int cols, int r, int c) 
{
    char *cell = &area[r * cols + c];

    if (*cell == 'o') 
    {
        *cell = '.';
    } 
    else 
    {
        *cell = 'o';
    }
}

void draw(struct Turtle zelvicky[], int zelvicka_count, char *area, int rows, int cols) 
{
    int i;
    for (i = 0; i < zelvicka_count; i++) 
    {
        if (zelvicky[i].ono_to_zije)
        {
            toggle_pixel(area, rows, cols, zelvicky[i].posY, zelvicky[i].posX);
        }
    }
}

void print_area(char *area, int rows, int cols) 
{
    for (int r = 0; r < rows; r++) 
    {
        for (int c = 0; c < cols; c++) 
        {
            printf("%c", area[r * cols + c]);
        }
        printf("\n");
    }
}

int main() {
    int rows, cols;
    scanf("%d %d", &rows, &cols);

    char *area = malloc(rows * cols * sizeof(char));

    for (int i = 0; i < rows * cols; i++)
        area[i] = '.';

    struct Turtle zelvicky[MAX_ZELVICKY];
    int zelvicka_count = 1;
    zelvicky[0] = (struct Turtle){0, 0, 0, 1};
    for (int i = 1; i < MAX_ZELVICKY; i++)
        zelvicky[i].ono_to_zije = 0;

    char cmd;
    while (scanf(" %c", &cmd) == 1) 
    {
        if (cmd == 'x') 
        {
            break;
        }
        else if(cmd == 'r')
        {
            for (int i = 0; i < zelvicka_count; i++)
            {
                if (zelvicky[i].ono_to_zije)
                {
                    rotate_right(&zelvicky[i]);
                }
            }
        }
        else if(cmd == 'l')
        {
            for (int i = 0; i < zelvicka_count; i++)
            {
                if (zelvicky[i].ono_to_zije)
                {
                    rotate_left(&zelvicky[i]);
                }
            }
        }
        else if(cmd == 'm')
        {
            for (int i = 0; i < zelvicka_count; i++)
            {
                if (zelvicky[i].ono_to_zije)
                {
                    move_turtle(&zelvicky[i], rows, cols);
                }
            }
        }
        else if(cmd == 'o')
        {
            draw(zelvicky, zelvicka_count, area, rows, cols);
        }
        else if(cmd == 'f')
        {
            if (zelvicka_count < MAX_ZELVICKY) 
            {
                zelvicky[zelvicka_count] = (struct Turtle){0, 0, 0, 1};
                zelvicka_count++;
            }
        }
    }

    print_area(area, rows, cols);
    free(area);
    return 0;
}