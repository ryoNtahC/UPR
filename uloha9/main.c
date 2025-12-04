#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <assert.h>
#include <ctype.h>
#include <time.h>

typedef unsigned char byte;

typedef struct {
    byte id_length;
    byte color_map_type;
    byte image_type;
    byte color_map[5];
    byte x_origin[2];
    byte y_origin[2];
    byte width[2];
    byte height[2];
    byte depth;
    byte descriptor;
} TGAHeader;

typedef struct
{
    byte blue;
    byte green;
    byte red;
} Pixel;

typedef struct {
    TGAHeader header;
    Pixel* pixels;
} Pismenecka;


Pixel* load_pixely(TGAHeader header, FILE* file) {
    int sirka = 0;
    int vyska = 0;

    memcpy(&sirka, header.width, 2);
    memcpy(&vyska, header.height, 2);

    Pixel* pixels = (Pixel*) malloc(sizeof(Pixel) * sirka * vyska);
    assert(fread(pixels, sizeof(Pixel) * sirka * vyska, 1, file) == 1);
    return pixels;
}

TGAHeader load_header(FILE* file) {
    TGAHeader header;
    assert(fread(&header, sizeof(TGAHeader), 1, file) == 1);
    return header;
}

Pixel* load_tga(const char* path, TGAHeader* header) {
    FILE* file = fopen(path, "rb");
    if (file == NULL) {
        return NULL;
    }
    
    *header = load_header(file);
    Pixel* pixels = load_pixely(*header, file);
    fclose(file);
    
    return pixels;
}

bool load_font(const char* fonts_path, Pismenecka* font) {
    memset(font, 0, sizeof(Pismenecka) * 26);
    
    for (int i = 0; i < 26; i++) {
        char filename[256];
        snprintf(filename, sizeof(filename), "%s/%c.tga", fonts_path, 'A' + i);
        
        font[i].pixels = load_tga(filename, &font[i].header);
        if (font[i].pixels == NULL) {
            return false;
        }
    }
    
    return true;
}

void save_tga(const char* path, TGAHeader header, Pixel* pixels) {
    int sirka = 0;
    int vyska = 0;
    
    memcpy(&sirka, header.width, 2);
    memcpy(&vyska, header.height, 2);
    
    FILE* file = fopen(path, "wb");
    assert(file != NULL);
    assert(fwrite(&header, sizeof(TGAHeader), 1, file) == 1);
    assert(fwrite(pixels, sizeof(Pixel) * sirka * vyska, 1, file) == 1);
    fclose(file);
}

void draw_pismenko(Pixel* img_pixels, TGAHeader img_header, Pixel* char_pixels, TGAHeader char_header, int x, int y) {
    int img_sirka = 0;
    int img_vyska = 0;
    int char_sirka = 0;
    int char_vyska = 0;
    
    memcpy(&img_sirka, img_header.width, 2);
    memcpy(&img_vyska, img_header.height, 2);
    memcpy(&char_sirka, char_header.width, 2);
    memcpy(&char_vyska, char_header.height, 2);
    
    Pixel random_farba;
    random_farba.red = rand() % 256;
    random_farba.green = rand() % 256;
    random_farba.blue = rand() % 256;
    
    for (int riadok = 0; riadok < char_vyska; riadok++) {
        for (int stlpec = 0; stlpec < char_sirka; stlpec++) {
            int img_x = x + stlpec;
            int img_y = y + riadok;
            
            if (img_x >= 0 && img_x < img_sirka && img_y >= 0 && img_y < img_vyska) {
                Pixel* char_pixel = char_pixels + (riadok * char_sirka + stlpec);
                
                if (char_pixel->red != 0 || char_pixel->green != 0 || char_pixel->blue != 0) {
                    Pixel* img_pixel = img_pixels + (img_y * img_sirka + img_x);
                    *img_pixel = random_farba;
                }
            }
        }
    }
}

int zisti_sirku_textu(const char* text, Pismenecka* font) {
    int text_sirka = 0;
    
    for (int i = 0; text[i] != '\0'; i++) {
        char pismenko = toupper(text[i]);
        
        if (pismenko == ' ') {
            text_sirka += 20;
        } else if (pismenko >= 'A' && pismenko <= 'Z') {
            int index = pismenko - 'A';
            int char_sirka = 0;
            memcpy(&char_sirka, font[index].header.width, 2);
            text_sirka += char_sirka;
        }
    }
    
    return text_sirka;
}

void draw_text(Pixel* img_pixels, TGAHeader img_header, Pismenecka* font, const char* text, int start_x, int y) {
    int x = start_x;
    
    for (int i = 0; text[i] != '\0'; i++) {
        char pismenko = toupper(text[i]);
        
        if (pismenko == ' ') {
            x += 20;
        } else if (pismenko >= 'A' && pismenko <= 'Z') {
            int index = pismenko - 'A';
            draw_pismenko(img_pixels, img_header, font[index].pixels, font[index].header, x, y);
            
            int char_sirka = 0;
            memcpy(&char_sirka, font[index].header.width, 2);
            x += char_sirka;
        }
    }
}

int main(int argc, char* argv[])
{
    srand(time(NULL));
    if (argc != 4) {
        printf("Wrong parameters\n");
        return 1;
    }

    char* input_path = argv[1];
    char* output_path = argv[2];
    char* fonts_path = argv[3];

    TGAHeader input_header;
    Pixel* input_pixels = load_tga(input_path, &input_header);
    
    if (input_pixels == NULL) {
        printf("Could not load image\n");
        return 1;
    }

    Pismenecka font[26];
    bool font_loaded = load_font(fonts_path, font);

    if (font_loaded != true) {
        return 1;
    }

    char riadok[101];
    int top = 0, bottom = 0;
    
    if (fgets(riadok, sizeof(riadok), stdin) == NULL) {
        return 1;
    }
    
    int medzera_pozicia = 0;
    for (int i = 0; i < 101; i++) {
        if (riadok[i] == ' ') {
            medzera_pozicia = i;
            break;
        }
    }
    
    top = atoi(riadok);
    bottom = atoi(riadok + medzera_pozicia + 1);

    int img_sirka = 0;
    int img_vyska = 0;
    memcpy(&img_sirka, input_header.width, 2);
    memcpy(&img_vyska, input_header.height, 2);

    for (int i = 0; i < top; i++) {
        if (fgets(riadok, sizeof(riadok), stdin) == NULL) {
            break;
        }
        
        riadok[strcspn(riadok, "\n")] = '\0';
        
        int text_sirka = zisti_sirku_textu(riadok, font);
        int x = (img_sirka - text_sirka) / 2;
        int y = 10 + i * 40;
        
        draw_text(input_pixels, input_header, font, riadok, x, y);
    }

    for (int i = 0; i < bottom; i++) {
        if (fgets(riadok, sizeof(riadok), stdin) == NULL) {
            break;
        }
        
        riadok[strcspn(riadok, "\n")] = '\0';
        
        int text_sirka = zisti_sirku_textu(riadok, font);
        int x = (img_sirka - text_sirka) / 2;
        int y = img_vyska - 50 - (bottom - 1 - i) * 40;
        
        draw_text(input_pixels, input_header, font, riadok, x, y);
    }

    save_tga(output_path, input_header, input_pixels);

    free(input_pixels);
    for (int i = 0; i < 26; i++) {
        free(font[i].pixels);
    }

    return 0;
}