#include "drawing.h"


void draw_prerusovana_line(int dlzka) {
    for (int i = 0; i < dlzka; i++) {
        for (int j = 0; j < 1; j++) {
            draw_pixel();
            move_right();
        }

        for (int j = 0; j < 1; j++) {
            move_right();
        }
    }
}

void draw_schody(int steps, int vyska, int sirka) {
    for (int i = 0; i < steps; i++) {
        for (int j = 0; j < sirka; j++) {
            draw_pixel();
            move_right();
        }

        for (int y = 0; y < vyska; y++) {
            draw_pixel();
            move_down();
        }
    }
}


void draw_tulip(int sirka, int vyska) {
    set_red_color();
    draw_pixel();
    int vyska_stonky = vyska-3;

    for (int j = 0; j < (sirka/2); j++) {
        move_right();
    }
    draw_pixel();

    for (int j = 0; j < (sirka/2); j++) {
        move_right();
    }
    draw_pixel();
    move_down();

    for (int j = 0; j < (sirka-1); j++) {
        move_left();
    }
    for (int j = 0; j < sirka; j++) {
        draw_pixel();
        move_right();
    }

    for (int j = 0; j < (sirka-1); j++) {
        move_left();
    }
    move_down();

    for (int j = 0; j < sirka-2; j++) {
        draw_pixel();
        move_right();
    }

    for (int j = 0; j < (sirka/2); j++) {
        move_left();
    }
    set_green_color();

    for (int j = 0; j < vyska_stonky; j++) {
        move_down();
        draw_pixel();
    }

}

void draw_tulip_grid(int rows, int cols, int sirka, int vyska) {
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {

            draw_tulip(sirka, vyska);

            for (int j = 0; j < (vyska-1); j++) {
                move_up();
            }

            for (int j = 0; j < ((sirka / 2) + 2); j++) {
                move_right();
            }
        }

        for (int j = 0; j < (cols*(sirka+1))+1; j++) {
            move_left();
        }

        for (int j = 0; j < vyska+1; j++) {
            move_down();
        }
    }
}

void dusik()
{
    for (int j = 0; j < 6; j++) {
                move_right();
    }
    set_white_color();
    for (int j = 0; j < 7; j++) {
        draw_pixel();
        move_right();
    }
    move_down();
    for (int j = 0; j < 8; j++) {
        move_left();
    }
    for (int j = 0; j < 9; j++) {
        draw_pixel();
        move_right();
    }
    for (int j = 0; j < 10; j++) {
        move_left();
    }
    move_down();
    for (int j = 0; j < 11; j++) {
        draw_pixel();
        move_right();
    }
    move_down();
    for (int j = 0; j < 11; j++) {
        move_left();
    }
    for (int j = 0; j < 4; j++) {
        draw_pixel();
        move_right();
    }
    set_black_color();
    draw_pixel();
    move_right();
    set_white_color();
    for (int j = 0; j < 4; j++) {
        draw_pixel();
        move_right();
    }
    set_black_color();
    draw_pixel();
    move_right();
    set_white_color();
    draw_pixel();
    move_right();
    move_down();
    for (int j = 0; j < 11; j++) {
        move_left();
    }
    for (int j = 0; j < 6; j++) {
        draw_pixel();
        move_right();
    }
    set_black_color();
    draw_pixel();
    move_right();
    draw_pixel();
    move_right();
    set_white_color();
    for (int j = 0; j < 3; j++) {
        draw_pixel();
        move_right();
    }
    move_down();
    for (int j = 0; j < 12; j++) {
        move_left();
    }
    for (int j = 0; j < 7; j++) {
        draw_pixel();
        move_right();
    }
    set_black_color();
    draw_pixel();
    move_right();
    draw_pixel();
    move_right();
    set_white_color();
    for (int j = 0; j < 3; j++) {
        draw_pixel();
        move_right();
    }

    move_down();
    for (int j = 0; j < 12; j++) {
        move_left();
    }
    for (int j = 0; j < 12; j++) {
        draw_pixel();
        move_right();
    }
    move_down();
    for (int j = 0; j < 15; j++) {
        move_left();
    }

    draw_pixel();
    move_right();
    move_right();
    move_right();
    for (int j = 0; j < 12; j++) {
        draw_pixel();
        move_right();
    }
    move_down();
    for (int j = 0; j < 14; j++) {
        move_left();
    }
    for (int j = 0; j < 14; j++) {
        draw_pixel();
        move_right();
    }
    move_down();
    for (int j = 0; j < 14; j++) {
        move_left();
    }
    for (int j = 0; j < 13; j++) {
        draw_pixel();
        move_right();
    }
    for(int y = 0; y < 2; y++)
    {
        move_down();
        for (int j = 0; j < 12; j++) {
            move_left();
        }
        for (int j = 0; j < 12; j++) {
            draw_pixel();
            move_right();
        }
    }
    move_down();
    for (int j = 0; j < 11; j++) {
        move_left();
    }
    for (int j = 0; j < 10; j++) {
        draw_pixel();
        move_right();
    }
        move_down();
    for (int j = 0; j < 8; j++) {
        move_left();
    }
    for (int j = 0; j < 6; j++) {
        draw_pixel();
        move_right();
    }

}



int main() {
  clear_screen();

  int drawing = 0;
  scanf("%d", &drawing);

  if(drawing == 0)
  {
    set_blue_color();
    draw_prerusovana_line(4);
    move_to(4,2);
    set_red_color();
    draw_prerusovana_line(12);

  }
  else if(drawing == 1)
  {
    set_red_color();
    draw_schody(5, 3, 3);
    move_to(5, 30);
    set_green_color();
    draw_schody(3, 2, 10);

  }
  else if(drawing == 2)
  {
    draw_tulip(5, 10);
    move_to(4, 22);
    draw_tulip(7, 7);
    move_to(2, 32);
    draw_tulip(9, 9);
  }
  else if(drawing == 3)
  {
    draw_tulip_grid(2, 9, 5, 7);
  }
  else if(drawing == 4)
  {
    int x =1;
    while(1)
    {
    
    move_to(1,x);
    dusik();
    x++;
    animate();
    clear_screen();
    }

  }


  // Keep this line here
  end_drawing();

  return 0;
}