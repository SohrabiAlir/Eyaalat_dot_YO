#include <stdio.h>
#include <stdlib.h>
#include <SDL.h>
#include "SDL2_gfxPrimitives.c"
#include <time.h>
#include <math.h>



#define SCREEN_WIDTH 1000
#define SCREEN_HEIGHT 700
#define SCREEN_DEPTH 1000
#define FPS 6
#define NN 19
#define PI 3.1415
#define PIXEL_SIZE 4
#define BORDER_THIC 1

#define ALI_WELCOME 0
#define ALI_LOGIN 1
#define ALI_MAIN_MENU 2
#define ALI_GAME_PLAY 3
#define ALI_WIN 4
#define ALI_LOOSE 5
#define ALI_AFTER_WIN_MENU 6
#define ALI_AFTER_LOOSE_MENU 7
#define ALI_SELECT_MAP 8
#define ALI_MAKE_MAP 9

struct sarbaaz
{
    float x;
    float y;
    float vx;
    float vy;
    float ax;
    float ay;
};

struct sarbaaz2
{
    float x;
    float y;
};

struct shahr
{
    int id;

    int r;
    int g;
    int b;

    int keshvar_id;
    int x;
    int y;
    int n;
};

struct keshvar
{
    int id;

    int r;
    int g;
    int b;



    int shahr_n;
    int shahr_id[1000];

    int vojood;

};

struct naqshe
{
    int rang[500][500];

};

void putpixel(SDL_Renderer* zaayande, int x, int y, int pixel_sze, int border, int r, int g, int b, int a)
{
    x -= x % pixel_sze;
    y -= y % pixel_sze;
    boxRGBA(zaayande, x + border, y + border, x + pixel_sze - border, y + pixel_sze - border, r, g, b, a);
}

void sarbaazkhoonesaaz(SDL_Renderer* zaayande, int mapp[500][500], int id, int x, int y, int i, int n, int taraakomdarsad, int r, int g, int b, int a)
{
    if(i == n - 1)
    {
        int rndm = rand() % 100;
        if(rndm <= taraakomdarsad && mapp[x / PIXEL_SIZE][y / PIXEL_SIZE] == 0 && x >= 0 && y >= 0)
        {
            putpixel(zaayande, x, y, PIXEL_SIZE, BORDER_THIC, r, g, b, a);
            mapp[x / PIXEL_SIZE][y / PIXEL_SIZE] = id;
        }
    }
    else
    {
        int rndm = rand() % 100;

        if(rndm <= taraakomdarsad || i < 6)
        {
            if(mapp[x / PIXEL_SIZE][y / PIXEL_SIZE] == 0 && x >= 0 && y >= 0)
            {

                putpixel(zaayande, x, y, PIXEL_SIZE, BORDER_THIC, r, g, b, a);
                mapp[x / PIXEL_SIZE][y / PIXEL_SIZE] = id;
                sarbaazkhoonesaaz(zaayande, mapp, id, x - PIXEL_SIZE, y, i + 1, n, 0.99*taraakomdarsad, r, g, b, a);
                sarbaazkhoonesaaz(zaayande, mapp, id, x, y + PIXEL_SIZE, i + 1, n, 0.99*taraakomdarsad, r, g, b, a);
                sarbaazkhoonesaaz(zaayande, mapp, id, x + PIXEL_SIZE, y, i + 1, n, 0.99*taraakomdarsad, r, g, b, a);
                sarbaazkhoonesaaz(zaayande, mapp, id, x, y - PIXEL_SIZE, i + 1, n, 0.99*taraakomdarsad, r, g, b, a);
            }
        }
        if(i < 2 && x >= 0 && y >= 0)
        {
            putpixel(zaayande, x, y, PIXEL_SIZE, BORDER_THIC, 255, 255 - g, 255 - b, 255);
            mapp[x / PIXEL_SIZE][y / PIXEL_SIZE] = -1; //kode -1 neshaan dahandeye markaze yek shahr
        }
    }
}

void naqshekesh(SDL_Renderer* zaayande, struct keshvar jahaan[100], int keshvar_n, int mapp[500][500])
{
    for(int i = 0; i < 500; i++)
    {
        for(int j = 0; j < 500; j++)
        {
            if(mapp[i][j] != 0)
            {
                int r = 255;
                int g = 0;
                int b = 0;
                for(int k = 0; k < keshvar_n; k++)
                {
                    if(jahaan[k].id == mapp[i][j])
                    {
                        r = jahaan[k].r;
                        g = jahaan[k].g;
                        b = jahaan[k].b;
                    }
                }
                putpixel(zaayande, i * PIXEL_SIZE, j * PIXEL_SIZE, PIXEL_SIZE, BORDER_THIC, r, g, b, 255);


            }
        }
    }
}

int normalize(int x, int pixel_sze)
{
    return x - x % pixel_sze;
}

int main (int argc, char **argv)
{

    srand(time(0));

    if(SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        fprintf(stderr, "Could not initialize sdl2: %s\n", SDL_GetError());
        return EXIT_FAILURE;
    }
    SDL_Window *panjare = SDL_CreateWindow("SDL Event Handle", 150, 100, SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);
    if (panjare == NULL) {
        fprintf(stderr, "SDL_CreateWindow Error: %s\n", SDL_GetError());
        return EXIT_FAILURE;
    }


    SDL_Renderer *zaayande = SDL_CreateRenderer(panjare, -1,
                                                SDL_RENDERER_ACCELERATED |
                                                SDL_RENDERER_PRESENTVSYNC);
    SDL_SetRenderDrawColor(zaayande, 0x00, 0x25, 0x25, 0x00);
    SDL_RenderClear(zaayande);

    if (zaayande == NULL) {
        SDL_DestroyWindow(panjare);
        fprintf(stderr, "SDL_CreateRenderer Error: %s\n", SDL_GetError());
        return EXIT_FAILURE;
    }
//+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=





    int mapp[500][500];
    for(int i = 0; i < 500; i++)
    {
        for(int j = 0; j < 500; j++)
        {
            mapp[i][j] = 0;
        }
    }

    //sarbaazkhoonesaaz(zaayande, mapp, 5,normalize(rand() % SCREEN_WIDTH, PIXEL_SIZE), normalize(rand() % SCREEN_HEIGHT, PIXEL_SIZE),0, 50, 45, 0, 0, 200, 255);
    //SDL_Delay(1000);
    int keshvar_n = 1;
    struct keshvar jahaan[100];

    int shahr_n = 1;
    struct shahr shahrhaa[100];



    //naqshekesh(zaayande, jahaan, keshvar_n, mapp);


    int game_state = 9;
    long long t = 0;

    while(t > -1)  // <----  main loop
    {
        if(game_state == ALI_WELCOME){}
        else if(game_state == ALI_LOGIN){}
        else if(game_state == ALI_MAIN_MENU){}
        else if(game_state == ALI_GAME_PLAY){}
        else if(game_state == ALI_WIN){}
        else if(game_state == ALI_LOOSE){}
        else if(game_state == ALI_AFTER_WIN_MENU){}
        else if(game_state == ALI_AFTER_LOOSE_MENU){}
        else if(game_state == ALI_SELECT_MAP){}
        else if(game_state == ALI_MAKE_MAP)
        {
            SDL_Event event;
            while(SDL_PollEvent(&event))
            {
                if(event.type == SDL_QUIT)
                {
                    t = -5;
                }
                else if(event.type == SDL_KEYDOWN)
                {
                    if(event.key.keysym.scancode == SDL_SCANCODE_W)
                    {
                        int mouse_x = SCREEN_WIDTH / 2;
                        int mouse_y = SCREEN_HEIGHT / 2;
                        SDL_PumpEvents();
                        SDL_GetMouseState(&mouse_x, &mouse_y);
                        sarbaazkhoonesaaz(zaayande, mapp, 2, normalize(mouse_x, PIXEL_SIZE), normalize(mouse_y, PIXEL_SIZE), 0, 90, 80, 100, 100, 0, 255);
                    }
                    else if(event.key.keysym.scancode == SDL_SCANCODE_S)
                    {
                        int mouse_x = SCREEN_WIDTH / 2;
                        int mouse_y = SCREEN_HEIGHT / 2;
                        SDL_PumpEvents();
                        SDL_GetMouseState(&mouse_x, &mouse_y);
                        sarbaazkhoonesaaz(zaayande, mapp, 2, normalize(mouse_x, PIXEL_SIZE), normalize(mouse_y, PIXEL_SIZE), 0, 90, 80, 0, 0, 0, 255);
                    }
                    else if(event.key.keysym.scancode == SDL_SCANCODE_D)
                    {
                        int mouse_x = SCREEN_WIDTH / 2;
                        int mouse_y = SCREEN_HEIGHT / 2;
                        SDL_PumpEvents();
                        SDL_GetMouseState(&mouse_x, &mouse_y);
                        sarbaazkhoonesaaz(zaayande, mapp, 2, normalize(mouse_x, PIXEL_SIZE), normalize(mouse_y, PIXEL_SIZE), 0, 90, 80, 0, 200, 200, 255);
                    }
                    else if(event.key.keysym.scancode == SDL_SCANCODE_A)
                    {
                        int mouse_x = SCREEN_WIDTH / 2;
                        int mouse_y = SCREEN_HEIGHT / 2;
                        SDL_PumpEvents();
                        SDL_GetMouseState(&mouse_x, &mouse_y);
                        sarbaazkhoonesaaz(zaayande, mapp, 2, normalize(mouse_x, PIXEL_SIZE), normalize(mouse_y, PIXEL_SIZE), 0, 90, 80, 30, 50, 250, 255);
                    }
                    else if(event.key.keysym.scancode == SDL_SCANCODE_X)
                    {
                        int mouse_x = SCREEN_WIDTH / 2;
                        int mouse_y = SCREEN_HEIGHT / 2;
                        SDL_PumpEvents();
                        SDL_GetMouseState(&mouse_x, &mouse_y);
                        boxRGBA(zaayande, mouse_x, mouse_y, mouse_x + 5, mouse_y + 5, 100, 100, 100, 255);
                    }
                }
                else if(event.type == SDL_MOUSEBUTTONDOWN)
                {
                    if(event.button.button == SDL_BUTTON_LEFT)
                    {

                    }
                }
            }
        }

        //SDL_RenderClear(zaayande);
        if(game_state == ALI_GAME_PLAY)
        {

        }

        SDL_RenderPresent(zaayande);
        SDL_Delay(1000 / FPS);
        t++;
    }
    SDL_DestroyWindow(panjare);


    return 0;
}
