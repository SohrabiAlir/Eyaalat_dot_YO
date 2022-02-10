#include <stdio.h>
#include <stdlib.h>
#include <SDL.h>
#include "SDL2_gfxPrimitives.c"
#include <time.h>
#include <math.h>

#include <SDL_audio.h>



#define SCREEN_WIDTH 1000
#define SCREEN_HEIGHT 700
#define SCREEN_DEPTH 1000
#define FPS 30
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
#define ALI_SCOREBOARD 10

#define ALI_SELECTIONS_N 4
#define ALI_SELECTION_NEW_GAME 0
#define ALI_SELECTION_LOAD_GAME 1
#define ALI_SELECTION_ABOUT_US 2
#define ALI_SELECTION_EXIT 3

#define ALI_GAME_PLAY_MAX_SARBAAZ 120
#define ALI_GAME_PLAY_SARBAAZ_SPEED 5
#define ALI_GAME_PLAY_SARBAAZ_FERESTAADAN_NERKH 5
#define ALI_GAME_PLAY_SARBAAZ_PER_SAANIYE 1

#define ALI_AI_MINIMUM_SARBAAZ_FOR_ATTACK 20

#define ALI_ZAMAAN_ASAR_MAJOON 1000

#define ALI_MAJOON_AFZAAYESH_TONDI 0
#define ALI_MAJOON_SARBAAZ_VAHSHI 1

#define ALI_MAJOON_AFZAAYESH_SARBAAZ_NAMAHDOOD 2
#define ALI_MAJOON_AFZAAYESH_NERKH_TOLID_SARBAAZ 3

struct sarbaaz1
{
    int id;                              //id //0
    int keshvar_id;                           //1
    int shahr_maqsad_id;                      //2
    int vojood; // 1 if exists, 0 if doesn't  //3
    float x;                             //x  //4
    float y;                             //y  //5

    float vx;                           //vx  //6
    float vy;                           //vy  //7

    float v0;                           //v0  //8
};

int gsarbaazhaa_n = 0;
int gsarbaazhaa2_n = 0;
float sarbaazhaag[10000][9];
float sarbaazhaa2[10000][9];

struct sarbaaz1 sarbaazhaa[10000];
struct sarbaaz1 sarbaazhaa_temp[10000];

int isthereanymajoon = 0;
int majoon_no = 0;
int majoon_x = 0;
int majoon_y = 0;


struct shahr
{
    int id;
    int keshvar_id;

    int center_x; // in MY pixel units
    int center_y; // in MY pixel units

    int pixel_n;
    float x[1000]; // in MY pixel units
    float y[1000]; // in MY pixel units

    float vx[1000]; // in MY pixel units
    float vy[1000]; // in MY pixel units


    int r;
    int g;
    int b;

    int sarbaaz_n;

    int aayaa_sarbaazferest;
    int shahr_maqsad_id;
    int tedaad_sarbaaz_hamlavi;
};

struct keshvar
{
    int id;

    int r;
    int g;
    int b;

    int shahr_n;
    int vojood; // 1 if exists, 0 if doesn't.


    int potion;
    int starting_t;
};

void putpixel(SDL_Renderer* zaayande, int x, int y, int pixel_sze, int border, int r, int g, int b, int a)
{
    x -= x % pixel_sze;
    y -= y % pixel_sze;
    boxRGBA(zaayande, x + border, y + border, x + pixel_sze - border, y + pixel_sze - border, r, g, b, a);
}

float distance(float a, float b, float c, float d)
{
    float dis = 0;
    dis = sqrt((a - c) * (a - c) + (b - d) *(b - d));
    return dis;
}

void adadsaaz(char adad[10], int x)
{
    int ismanfi = 0;
    if(x < 0)
    {
        ismanfi = 1;
        x *= -1;
    }
    for(int i = 0; i < 10; i++)
    {
        adad[i] = '\0';
    }
    int n = 0;
    char c[10];
    while(x > 0)
    {
        c[n] = '0' + x % 10;
        x /= 10;
        n++;
    }
    for(int i = 0; i < n; i++)
    {
        adad[i] = c[n - i - 1];
    }
    if(ismanfi)
    for(int i = n - 1; i >= 0; i--)
    {
        adad[i + 1] = adad[i];
    }
    if(ismanfi) adad[0] = '-';
    if(n == 0)
    {
        adad[0] = '0';
    }
}

void sarbaazkhoonesaaz(int mapp[500][500], struct shahr* city, int x, int y, int i, int n, int taraakomdarsad)
{
    if(i == n - 1 || (*city).pixel_n >= 950)
    {
        int rndm = rand() % 100;
        if(rndm <= taraakomdarsad && mapp[x][y] == -1 && x >= 0 && y >= 0)
        {
            //putpixel(zaayande, x, y, PIXEL_SIZE, BORDER_THIC, r, g, b, a);
            mapp[x][y] = (*city).id;

            (*city).x[(*city).pixel_n] = x;
            (*city).y[(*city).pixel_n] = y;
            (*city).pixel_n++;
        }
    }
    else
    {
        int rndm = rand() % 100;

        if(rndm <= taraakomdarsad || i < 6)
        {
            if(mapp[x][y] == -1 && x >= 0 && y >= 0)
            {

                mapp[x][y] = (*city).id;

                (*city).x[(*city).pixel_n] = x;
                (*city).y[(*city).pixel_n] = y;
                (*city).pixel_n++;

                if(mapp[x - 1][y] == -1 || 1)sarbaazkhoonesaaz(mapp, city, x - 1, y, i + 1, n, 0.99 * taraakomdarsad);
                if(mapp[x][y + 1] == -1 || 1)sarbaazkhoonesaaz(mapp, city, x, y + 1, i + 1, n, 0.99 * taraakomdarsad);
                if(mapp[x + 1][y] == -1 || 1)sarbaazkhoonesaaz(mapp, city, x + 1, y, i + 1, n, 0.99 * taraakomdarsad);
                if(mapp[x][y - 1] == -1 || 1)sarbaazkhoonesaaz(mapp, city, x, y - 1, i + 1, n, 0.99 * taraakomdarsad);
            }
        }
        if(i < 2 && x >= 0 && y >= 0)
        {
            mapp[x][y] = (*city).id;

            (*city).x[(*city).pixel_n] = x;
            (*city).y[(*city).pixel_n] = y;
            (*city).pixel_n++;
        }
    }
}
int absv(int a)
{
    if(a >= 0) return a;
    return -a;
}

void naqshekesh(SDL_Renderer* zaayande, struct shahr shahrhaa[100], int shahr_n, int mapp[500][500])
{
    for(int i = 0; i < 500; i++)
    {
        for(int j = 0; j < 500; j++)
        {
            if(mapp[i][j] != -1)
            {
                int r = 255;
                int g = 0;
                int b = 0;
                int id = 1;
                for(int k = 0; k < shahr_n; k++)
                {
                    if(shahrhaa[k].id == mapp[i][j])
                    {
                        r = shahrhaa[k].r;
                        g = shahrhaa[k].g;
                        b = shahrhaa[k].b;
                        id = k;
                    }
                }
                if(r % 2 == 1) r++;
                if(g % 2 == 1) g++;
                if(b % 2 == 1) b++;
                putpixel(zaayande, i * PIXEL_SIZE, j * PIXEL_SIZE, PIXEL_SIZE, BORDER_THIC, r / 2, g / 2, b / 2, 255);

            }

        }
    }
    int temp_x;
    int temp_y;
    for(int i = 0; i < shahr_n; i++)
    {
        temp_x = shahrhaa[i].center_x;
        temp_y = shahrhaa[i].center_y;
        for(int x_plus = -3; x_plus <= 3; x_plus++)
        {
            for(int y_plus = -2; y_plus <= 2; y_plus++)
            {
                if(absv(x_plus) + absv(y_plus) < 4)
                    putpixel(zaayande, (temp_x + x_plus) * PIXEL_SIZE, (temp_y + y_plus) * PIXEL_SIZE, PIXEL_SIZE, BORDER_THIC, shahrhaa[i].r, shahrhaa[i].g, shahrhaa[i].b, 255);
            }
        }
    }
    for(int i = 0; i < shahr_n; i++)
    {
        putpixel(zaayande, (shahrhaa[i].center_x) * PIXEL_SIZE, (shahrhaa[i].center_y) * PIXEL_SIZE, PIXEL_SIZE, BORDER_THIC, 0, 0, 0, 255);
        char adad[10];
        adadsaaz(adad, shahrhaa[i].sarbaaz_n);
        //filledCircleRGBA(zaayande, shahrhaa[i].center_x * PIXEL_SIZE, shahrhaa[i].center_y * PIXEL_SIZE - 5*PIXEL_SIZE, 10, shahrhaa[i].r, shahrhaa[i].g, shahrhaa[i].b, 255);
        //putpixel(zaayande, shahrhaa[i].center_x * PIXEL_SIZE, shahrhaa[i].center_y * PIXEL_SIZE - 5*PIXEL_SIZE, PIXEL_SIZE, BORDER_THIC, shahrhaa[i].r, shahrhaa[i].g, shahrhaa[i].b, 255);
        //stringRGBA(zaayande, shahrhaa[i].center_x * PIXEL_SIZE - 5, shahrhaa[i].center_y * PIXEL_SIZE - 5*PIXEL_SIZE - 5, adad, 255 - shahrhaa[i].r, 255 - shahrhaa[i].g, 255 - shahrhaa[i].b, 255);
        stringRGBA(zaayande, shahrhaa[i].center_x * PIXEL_SIZE - 5, shahrhaa[i].center_y * PIXEL_SIZE - 3 * PIXEL_SIZE - 5, adad, 255, 255, 255, 255);
    }
}

float gravitation_x(float zaminx, float zaminy, float khorshidx, float khorshidy, float g)
{
    float d = distance(zaminx, zaminy, khorshidx, khorshidy);
    if(d <= 5) return 0;
    float saaye = distance(zaminx, 0, khorshidx, 0);
    float gravitationx = g / d / d;
    if(zaminx > khorshidx)
        return -1 * saaye / d * gravitationx;
    return saaye / d * gravitationx;
}

float gravitation_y(float zaminx, float zaminy, float khorshidx, float khorshidy, float g)
{
    float d = distance(zaminx, zaminy, khorshidx, khorshidy);
    if(d <= 5) return 0;
    float saaye = distance(zaminy, 0, khorshidy, 0);
    float gravitationy = g / d / d;
    if(zaminy > khorshidy)
        return -1 * saaye / d * gravitationy;
    return saaye / d * gravitationy;
}

void naamnevis(SDL_Renderer* zaayande, struct shahr shahrhaa[100])
{
    stringRGBA(zaayande, (shahrhaa[1].center_x - 7) * PIXEL_SIZE, (shahrhaa[1].center_y + 4) * PIXEL_SIZE, "NEW GAME", 255, 255, 255, 255);
    stringRGBA(zaayande, (shahrhaa[2].center_x - 8) * PIXEL_SIZE, (shahrhaa[2].center_y + 4) * PIXEL_SIZE, "SCOREBOARD", 255, 255, 255, 255);
    stringRGBA(zaayande, (shahrhaa[3].center_x - 7) * PIXEL_SIZE, (shahrhaa[3].center_y + 4) * PIXEL_SIZE, "ABOUT US", 255, 255, 255, 255);
    stringRGBA(zaayande, (shahrhaa[4].center_x - 4) * PIXEL_SIZE, (shahrhaa[4].center_y + 4) * PIXEL_SIZE, "EXIT", 255, 255, 255, 255);
}

void mappupdate(int mapp[500][500], struct shahr shahrhaa[100], int shahrhaa_n)
{
    for(int i = 0; i < 500; i++)
    {
        for(int j = 0; j < 500; j++)
        {
            mapp[i][j] = -1;
        }
    }
    for(int i = shahrhaa_n - 1; i >= 0; i--)
    {
        for(int j = 0; j < shahrhaa[i].pixel_n; j++)
        {
            mapp[(int)shahrhaa[i].x[j]][(int)shahrhaa[i].y[j]] = shahrhaa[i].keshvar_id;
        }
    }
}

void sarbaazkesh(SDL_Renderer* zaayande, struct keshvar jahaan[100], int keshvarhaa_n)
{
    for(int i = 0; i < gsarbaazhaa_n; i++)
    {
        int r = 255;
        int g = 0;
        int b = 0;
        for(int j = 0; j < keshvarhaa_n; j++)
        {
            if(sarbaazhaa[i].keshvar_id == jahaan[j].id)
            {
                r = jahaan[j].r;
                g = jahaan[j].g;
                b = jahaan[j].b;
            }
        }
        putpixel(zaayande, sarbaazhaa[i].x, sarbaazhaa[i].y, PIXEL_SIZE, BORDER_THIC, r, g, b, 255);

    }
}

void updatesarbaazhaa( struct shahr shahrhaa[100], int shahrhaa_n, struct keshvar jahaan[100], int keshvarhaa_n, long long t)
{
    for(int i = 0; i < gsarbaazhaa_n; i++)
    {

        for(int j = 0; j < gsarbaazhaa_n; j++)
        {
            if(distance(sarbaazhaa[i].x, sarbaazhaa[i].y, sarbaazhaa[j].x, sarbaazhaa[j].y) <= 10)
            {
                if(sarbaazhaa[i].keshvar_id != sarbaazhaa[j].keshvar_id)
                {
                    sarbaazhaa[i].x = 0;
                    sarbaazhaa[i].y = 0;
                    sarbaazhaa[i].vx = 0;
                    sarbaazhaa[i].vy = 0;

                    sarbaazhaa[j].x = 0;
                    sarbaazhaa[j].y = 0;
                    sarbaazhaa[j].vx = 0;
                    sarbaazhaa[j].vy = 0;
                }
            }
        }
        sarbaazhaa[i].x += sarbaazhaa[i].vx;
        sarbaazhaa[i].y += sarbaazhaa[i].vy;
        if(jahaan[sarbaazhaa[i].keshvar_id].potion == ALI_MAJOON_AFZAAYESH_TONDI)
        {
            sarbaazhaa[i].x += sarbaazhaa[i].vx;
            sarbaazhaa[i].y += sarbaazhaa[i].vy;
        }
        if(distance(shahrhaa[sarbaazhaa[i].shahr_maqsad_id].center_x * PIXEL_SIZE, shahrhaa[sarbaazhaa[i].shahr_maqsad_id].center_y * PIXEL_SIZE, sarbaazhaa[i].x, sarbaazhaa[i].y) < 10)
        {
            sarbaazhaa[i].x = 0;
            sarbaazhaa[i].y = 0;
            sarbaazhaa[i].vx = 0;
            sarbaazhaa[i].vy = 0;
            if(sarbaazhaa[i].keshvar_id != shahrhaa[sarbaazhaa[i].shahr_maqsad_id].keshvar_id)
            {
                if(shahrhaa[sarbaazhaa[i].shahr_maqsad_id].sarbaaz_n >= 1)
                {

                    shahrhaa[sarbaazhaa[i].shahr_maqsad_id].sarbaaz_n -= 1;
                    if(jahaan[sarbaazhaa[i].keshvar_id].potion == ALI_MAJOON_SARBAAZ_VAHSHI)
                    {
                        shahrhaa[sarbaazhaa[i].shahr_maqsad_id].sarbaaz_n -= 1;
                    }

                }
                else
                {
                    jahaan[shahrhaa[sarbaazhaa[i].shahr_maqsad_id].keshvar_id].shahr_n -= 1;
                    jahaan[sarbaazhaa[i].keshvar_id].shahr_n += 1;
                    shahrhaa[sarbaazhaa[i].shahr_maqsad_id].keshvar_id = sarbaazhaa[i].keshvar_id;
                    shahrhaa[sarbaazhaa[i].shahr_maqsad_id].r = jahaan[sarbaazhaa[i].keshvar_id].r;
                    shahrhaa[sarbaazhaa[i].shahr_maqsad_id].g = jahaan[sarbaazhaa[i].keshvar_id].g;
                    shahrhaa[sarbaazhaa[i].shahr_maqsad_id].b = jahaan[sarbaazhaa[i].keshvar_id].b;
                    shahrhaa[sarbaazhaa[i].shahr_maqsad_id].sarbaaz_n = 1;
                }
            }
            else
            {
                shahrhaa[sarbaazhaa[i].shahr_maqsad_id].sarbaaz_n += 1;
            }
        }
        if(isthereanymajoon == 1)
        {
            if(distance(sarbaazhaa[i].x, sarbaazhaa[i].y, majoon_x, majoon_y) <= 10 && jahaan[sarbaazhaa[i].keshvar_id].potion == -1)
            {
                isthereanymajoon = 0;
                jahaan[sarbaazhaa[i].keshvar_id].potion = majoon_no;
                jahaan[sarbaazhaa[i].keshvar_id].starting_t = t;
            }
        }
    }
}

int aayaa_mosaavi(char a[1000], char b[1000], int c)
{
    for(int i = 0; i < c; i++)
    {
        if(b[i] != a[i])
        {
            return 0;
        }
    }
    return 1;
}

void jenaazebar()
{
    for(int i = 0; i < 10000; i++)
    {
        sarbaazhaa_temp[i].id = 0;
        sarbaazhaa_temp[i].keshvar_id = 0;
        sarbaazhaa_temp[i].shahr_maqsad_id = 0;
        sarbaazhaa_temp[i].vojood = 0;
        sarbaazhaa_temp[i].x = 0;
        sarbaazhaa_temp[i].y = 0;
        sarbaazhaa_temp[i].vx = 0;
        sarbaazhaa_temp[i].vy = 0;
        sarbaazhaa_temp[i].v0 = 0;
    }
    gsarbaazhaa2_n = 0;


    for(int i = 0; i < gsarbaazhaa_n; i++)
    {
        if(sarbaazhaa[i].x != 0)
        {

            sarbaazhaa_temp[gsarbaazhaa2_n].id = sarbaazhaa[i].id;
            sarbaazhaa_temp[gsarbaazhaa2_n].keshvar_id = sarbaazhaa[i].keshvar_id;
            sarbaazhaa_temp[gsarbaazhaa2_n].shahr_maqsad_id = sarbaazhaa[i].shahr_maqsad_id;
            sarbaazhaa_temp[gsarbaazhaa2_n].vojood = sarbaazhaa[i].vojood;
            sarbaazhaa_temp[gsarbaazhaa2_n].x = sarbaazhaa[i].x;
            sarbaazhaa_temp[gsarbaazhaa2_n].y = sarbaazhaa[i].y;
            sarbaazhaa_temp[gsarbaazhaa2_n].vx = sarbaazhaa[i].vx;
            sarbaazhaa_temp[gsarbaazhaa2_n].vy = sarbaazhaa[i].vy;
            sarbaazhaa_temp[gsarbaazhaa2_n].v0 = sarbaazhaa[i].v0;


            gsarbaazhaa2_n += 1;
        }
    }
    for(int i = 0; i < 10000; i++)
    {
        sarbaazhaa[i].id = 0;
        sarbaazhaa[i].keshvar_id = 0;
        sarbaazhaa[i].shahr_maqsad_id = 0;
        sarbaazhaa[i].vojood = 0;
        sarbaazhaa[i].x = 0;
        sarbaazhaa[i].y = 0;
        sarbaazhaa[i].vx = 0;
        sarbaazhaa[i].vy = 0;
        sarbaazhaa[i].v0 = 0;
    }
    for(int i = 0; i < 10000; i++)
    {
        sarbaazhaa[i].id = sarbaazhaa_temp[i].id;
        sarbaazhaa[i].keshvar_id = sarbaazhaa_temp[i].keshvar_id;
        sarbaazhaa[i].shahr_maqsad_id = sarbaazhaa_temp[i].shahr_maqsad_id;
        sarbaazhaa[i].vojood = sarbaazhaa_temp[i].vojood;
        sarbaazhaa[i].x = sarbaazhaa_temp[i].x;
        sarbaazhaa[i].y = sarbaazhaa_temp[i].y;
        sarbaazhaa[i].vx = sarbaazhaa_temp[i].vx;
        sarbaazhaa[i].vy = sarbaazhaa_temp[i].vy;
        sarbaazhaa[i].v0 = sarbaazhaa_temp[i].v0;
    }
    gsarbaazhaa_n = gsarbaazhaa2_n;
}

int normalize(int x, int pixel_sze)
{
    return x - x % pixel_sze;
}

void showlog(SDL_Renderer* zaayande, char username[100], int score)
{
    for(int i = 0; i < SCREEN_WIDTH / PIXEL_SIZE; i += 1)
    {
        for(int j = 0; j < 5; j++)
        {
            putpixel(zaayande, i * PIXEL_SIZE, j * PIXEL_SIZE, PIXEL_SIZE, BORDER_THIC, 50, 50, 50, 100);
        }
    }
    stringRGBA(zaayande, 10, 7, "LOGGED IN AS: ", 255, 255, 255, 255);
    stringRGBA(zaayande, 120, 7, username, 255, 255, 255, 255);

    char t[10];
    adadsaaz(t, score);


    stringRGBA(zaayande, SCREEN_WIDTH - 150, 7, "SCORE: ", 255, 255, 255, 255);
    stringRGBA(zaayande, SCREEN_WIDTH - 100, 7, t, 255, 255, 255, 255);

}

void select_map_notes(SDL_Renderer* zaayande)
{
    for(int i = 0; i < SCREEN_WIDTH / PIXEL_SIZE; i += 1)
    {
        for(int j = 0; j < 5; j++)
        {
            putpixel(zaayande, i * PIXEL_SIZE, j * PIXEL_SIZE, PIXEL_SIZE, BORDER_THIC, 50, 50, 50, 100);
        }
    }
    stringRGBA(zaayande, 10, 7, "PRESS N TO CHANGE THE MAP    PRESS ENTER TO SELECT THE MAP    PRESS S TO REQUEST A CUSTUMIZABLE RANDOM MAP(RECOMMENDED)", 255, 255, 255, 255);
}

void yeksaansaaz(char a[100], char b[100], int c)
{
    for(int i = 0; i < c; i++)
    {
        a[i] = b[i];
    }
}

void maqsadkesh(SDL_Renderer* zaayande, int maqsad_id, int x, int y)
{
    if(maqsad_id != -1)
    {
        putpixel(zaayande, (x - 3) * PIXEL_SIZE, (y) * PIXEL_SIZE, PIXEL_SIZE, BORDER_THIC, 255, 255, 255, 255);
        putpixel(zaayande, (x - 2) * PIXEL_SIZE, (y) * PIXEL_SIZE, PIXEL_SIZE, BORDER_THIC, 255, 255, 255, 255);
        putpixel(zaayande, (x - 1) * PIXEL_SIZE, (y) * PIXEL_SIZE, PIXEL_SIZE, BORDER_THIC, 255, 255, 255, 255);
        putpixel(zaayande, (x + 1) * PIXEL_SIZE, (y) * PIXEL_SIZE, PIXEL_SIZE, BORDER_THIC, 255, 255, 255, 255);
        putpixel(zaayande, (x + 2) * PIXEL_SIZE, (y) * PIXEL_SIZE, PIXEL_SIZE, BORDER_THIC, 255, 255, 255, 255);
        putpixel(zaayande, (x + 3) * PIXEL_SIZE, (y) * PIXEL_SIZE, PIXEL_SIZE, BORDER_THIC, 255, 255, 255, 255);

        putpixel(zaayande, (x - 2) * PIXEL_SIZE, (y + 1) * PIXEL_SIZE, PIXEL_SIZE, BORDER_THIC, 255, 255, 255, 255);
        putpixel(zaayande, (x - 1) * PIXEL_SIZE, (y + 1) * PIXEL_SIZE, PIXEL_SIZE, BORDER_THIC, 255, 255, 255, 255);
        putpixel(zaayande, (x + 1) * PIXEL_SIZE, (y + 1) * PIXEL_SIZE, PIXEL_SIZE, BORDER_THIC, 255, 255, 255, 255);
        putpixel(zaayande, (x + 2) * PIXEL_SIZE, (y + 1) * PIXEL_SIZE, PIXEL_SIZE, BORDER_THIC, 255, 255, 255, 255);
    }
}
struct shahr shahrhaa[100];
int main (int argc, char **argv) // maaaaaaaaaaaaaaaaaaaaaaaaaaaaainnnnnnnnnnnnnnnnnnnn
{
    srand(time(0));

    if(SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        fprintf(stderr, "Could not initialize sdl2: %s\n", SDL_GetError());
        return EXIT_FAILURE;
    }
    SDL_Window *panjare = SDL_CreateWindow("Eyaalat dot YO", 150, 100, SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);
    if (panjare == NULL) {
        fprintf(stderr, "SDL_CreateWindow Error: %s\n", SDL_GetError());
        return EXIT_FAILURE;
    }


    SDL_Renderer *zaayande = SDL_CreateRenderer(panjare, -1,
                                                SDL_RENDERER_ACCELERATED |
                                                SDL_RENDERER_PRESENTVSYNC);
    SDL_SetRenderDrawColor(zaayande, 0x55, 0x55, 0x55, 0x00);
    SDL_RenderClear(zaayande);

    if (zaayande == NULL) {
        SDL_DestroyWindow(panjare);
        fprintf(stderr, "SDL_CreateRenderer Error: %s\n", SDL_GetError());
        return EXIT_FAILURE;
    }
//+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=




    //menu map
    /*int menu_mapp[500][500];
    for(int i = 0; i < 500; i++)
    {
        for(int j = 0; j < 500; j++)
        {
            menu_mapp[i][j] = 0;
        }
    }*/




    // making a game map
    int mapp[500][500];
    for(int i = 0; i < 500; i++)
    {
        for(int j = 0; j < 500; j++)
        {
            mapp[i][j] = -1;
        }
    }

    int keshvarhaa_n = 0;
    struct keshvar jahaan[100];

    int shahrhaa_n = 0;


    int first_time_in_game_play_loop = 1;
    int first_time_in_main_menu_loop = 1;
    int first_time_in_login_loop = 1;
    int first_time_in_select_map_loop = 1;
    int first_time_in_make_map_loop = 1;
    int first_time_in_after_win_menu_loop = 1;
    int first_time_in_after_loose_menu_loop = 1;
    //struct sarbaaz sarbaazhaa[1000];



    int montakhab = 0;
    int tedaad_keshvar = 2;
    int tedaad_shahr_bisaaheb = 5;
    int tedaad_shahr_khodi = 1;
    int tedaad_shahr_doshmanhaa = 1;


    int mabda_x = 0;
    int mabda_y = 0;
    int maqsad_x = 0;
    int maqsad_y = 0;

    int maqsad_id = -1;


    int score = 0;


    float wx[50];
    float wy[50];
    float wvx[50];
    float wvy[50];





    //naqshekesh(zaayande, jahaan, keshvar_n, mapp);
    int current_mapp = 1;

    int game_state = ALI_LOGIN;
    int menu_selection = 0;
    long long first_t_in_game_play = 0;

    char username[1000];
    int username_length = 0;
    int user_id = -1;

    int users_n = 0;
    char usernames[100][100];
    int users_scores[1000];


    long long t = 0;
    long long first_t = -1;

    while(t > -1)  // <----  main loop
    {
        SDL_SetRenderDrawColor(zaayande, 0x00, 0x15, 0x15, 0x00);
        SDL_RenderClear(zaayande);

        if(game_state == ALI_WELCOME){}
        else if(game_state == ALI_LOGIN)
        {
            if(first_time_in_login_loop == 1)
            {
                char username[1000];
                int username_length = 0;

                first_time_in_login_loop = 0;
            }


            stringRGBA(zaayande, 300, SCREEN_HEIGHT / 2, "USERNAME: ", 255, 255, 255, 255);
            stringRGBA(zaayande, 380, SCREEN_HEIGHT / 2, username, 255, 255, 255, 255);

            SDL_Event event;
            while(SDL_PollEvent(&event))
            {
                if(event.type == SDL_QUIT)
                {
                    t = -5;
                }
                else if(event.type == SDL_KEYDOWN)
                {
                    if(event.key.keysym.scancode == SDL_SCANCODE_A)
                    {
                        username[username_length] = 'A';
                        username_length += 1;
                    }
                    else if(event.key.keysym.scancode == SDL_SCANCODE_B)
                    {
                        username[username_length] = 'B';
                        username_length += 1;
                    }
                    else if(event.key.keysym.scancode == SDL_SCANCODE_C)
                    {
                        username[username_length] = 'C';
                        username_length += 1;
                    }
                    else if(event.key.keysym.scancode == SDL_SCANCODE_D)
                    {
                        username[username_length] = 'D';
                        username_length += 1;
                    }
                    else if(event.key.keysym.scancode == SDL_SCANCODE_E)
                    {
                        username[username_length] = 'E';
                        username_length += 1;
                    }
                    else if(event.key.keysym.scancode == SDL_SCANCODE_F)
                    {
                        username[username_length] = 'F';
                        username_length += 1;
                    }
                    else if(event.key.keysym.scancode == SDL_SCANCODE_G)
                    {
                        username[username_length] = 'G';
                        username_length += 1;
                    }
                    else if(event.key.keysym.scancode == SDL_SCANCODE_H)
                    {
                        username[username_length] = 'H';
                        username_length += 1;
                    }
                    else if(event.key.keysym.scancode == SDL_SCANCODE_I)
                    {
                        username[username_length] = 'I';
                        username_length += 1;
                    }
                    else if(event.key.keysym.scancode == SDL_SCANCODE_J)
                    {
                        username[username_length] = 'J';
                        username_length += 1;
                    }
                    else if(event.key.keysym.scancode == SDL_SCANCODE_K)
                    {
                        username[username_length] = 'K';
                        username_length += 1;
                    }
                    else if(event.key.keysym.scancode == SDL_SCANCODE_L)
                    {
                        username[username_length] = 'L';
                        username_length += 1;
                    }
                    else if(event.key.keysym.scancode == SDL_SCANCODE_M)
                    {
                        username[username_length] = 'M';
                        username_length += 1;
                    }
                    else if(event.key.keysym.scancode == SDL_SCANCODE_N)
                    {
                        username[username_length] = 'N';
                        username_length += 1;
                    }
                    else if(event.key.keysym.scancode == SDL_SCANCODE_O)
                    {
                        username[username_length] = 'O';
                        username_length += 1;
                    }
                    else if(event.key.keysym.scancode == SDL_SCANCODE_P)
                    {
                        username[username_length] = 'P';
                        username_length += 1;
                    }
                    else if(event.key.keysym.scancode == SDL_SCANCODE_Q)
                    {
                        username[username_length] = 'Q';
                        username_length += 1;
                    }
                    else if(event.key.keysym.scancode == SDL_SCANCODE_R)
                    {
                        username[username_length] = 'R';
                        username_length += 1;
                    }
                    else if(event.key.keysym.scancode == SDL_SCANCODE_S)
                    {
                        username[username_length] = 'S';
                        username_length += 1;
                    }
                    else if(event.key.keysym.scancode == SDL_SCANCODE_T)
                    {
                        username[username_length] = 'T';
                        username_length += 1;
                    }
                    else if(event.key.keysym.scancode == SDL_SCANCODE_U)
                    {
                        username[username_length] = 'U';
                        username_length += 1;
                    }
                    else if(event.key.keysym.scancode == SDL_SCANCODE_V)
                    {
                        username[username_length] = 'V';
                        username_length += 1;
                    }
                    else if(event.key.keysym.scancode == SDL_SCANCODE_W)
                    {
                        username[username_length] = 'W';
                        username_length += 1;
                    }
                    else if(event.key.keysym.scancode == SDL_SCANCODE_X)
                    {
                        username[username_length] = 'X';
                        username_length += 1;
                    }
                    else if(event.key.keysym.scancode == SDL_SCANCODE_Y)
                    {
                        username[username_length] = 'Y';
                        username_length += 1;
                    }
                    else if(event.key.keysym.scancode == SDL_SCANCODE_Z)
                    {
                        username[username_length] = 'Z';
                        username_length += 1;
                    }
                    else if(event.key.keysym.scancode == SDL_SCANCODE_BACKSPACE && username_length > 0)
                    {

                        username[username_length - 1] = '\0';
                        username_length -= 1;
                    }

                    else if(event.key.keysym.scancode == SDL_SCANCODE_RETURN)
                    {
                        if(username_length >= 1)
                        {
                            game_state = ALI_MAIN_MENU;
                            FILE *users_file;
                            users_file = fopen("users.txt", "r");

                            fscanf(users_file, "%d\n", &users_n);
                            for(int i = 0; i < users_n; i++)
                            {
                                fscanf(users_file, "%s %d\n", usernames[i], &users_scores[i]);
                                printf("%s %d\n", usernames[i], users_scores[i]);
                            }
                            fclose(users_file);
                            for(int i = 0; i < users_n; i++)
                            {
                                if(aayaa_mosaavi(usernames[i], username, 100))
                                {
                                    user_id = i;
                                }
                            }
                            if(user_id == -1)
                            {
                                yeksaansaaz(usernames[users_n], username, 100);
                                users_scores[users_n] = rand() % 1000;
                                user_id = users_n;
                                users_n++;
                            }
                        }
                    }
                }
            }
        }
        else if(game_state == ALI_MAIN_MENU)
        {
            if(first_time_in_main_menu_loop == 1)
            {
                menu_selection = 0;
                for(int i = 0; i < 500; i++)
                {
                    for(int j = 0; j < 500; j++)
                    {
                        mapp[i][j] = -1;
                    }
                }

                shahrhaa_n = 0;
                keshvarhaa_n = 0;
                gsarbaazhaa_n = 0;
                for(int i = 0; i < 5; i++)
                {
                    jahaan[i].id = i;
                    jahaan[i].r = rand() % 256;
                    jahaan[i].g = rand() % 256;
                    jahaan[i].b = rand() % 256;
                    int rang = i;
                    if(rang == 0) {jahaan[i].r = 255; jahaan[i].g = 148; jahaan[i].b = 103;}
                    else if(rang == 1) {jahaan[i].r = 101; jahaan[i].g = 208; jahaan[i].b = 255;}
                    else if(rang == 2) {jahaan[i].r = 69; jahaan[i].g = 255; jahaan[i].b = 197;}
                    else if(rang == 3) {jahaan[i].r = 255; jahaan[i].g = 255; jahaan[i].b = 12;}
                    else if(rang == 4) {jahaan[i].r = 250; jahaan[i].g = 23; jahaan[i].b = 100;}
                    jahaan[i].shahr_n = 0;
                    jahaan[i].vojood = 1;


                    for(int j = 0; j < 1; j++)
                    {
                        int temp_x = rand() % (SCREEN_WIDTH / PIXEL_SIZE - 20) + 10;
                        int temp_y = rand() % (SCREEN_HEIGHT / PIXEL_SIZE - 20) + 10;
                        if(i == 0){temp_x = SCREEN_WIDTH / PIXEL_SIZE / 2; temp_y = SCREEN_HEIGHT / PIXEL_SIZE / 2;}
                        if(i == 1){temp_x = SCREEN_WIDTH / PIXEL_SIZE / 4; temp_y = SCREEN_HEIGHT / PIXEL_SIZE / 2;}
                        if(i == 2){temp_x = SCREEN_WIDTH / PIXEL_SIZE / 2; temp_y = SCREEN_HEIGHT / PIXEL_SIZE / 4;}
                        if(i == 3){temp_x = 3 * SCREEN_WIDTH / PIXEL_SIZE / 4; temp_y = SCREEN_HEIGHT / PIXEL_SIZE / 2;}
                        if(i == 4){temp_x = SCREEN_WIDTH / PIXEL_SIZE / 2; temp_y = 3 * SCREEN_HEIGHT / PIXEL_SIZE / 4;}
                        int temp_fulag = 1;
                        for(int k = -4; k <= 4; k++)
                            for(int h = -4; h <= 4; h++)
                                if(mapp[temp_x + k][temp_y + h] != -1)
                                    temp_fulag = 0;
                        while(1 - temp_fulag)
                        {
                            temp_x = rand() % (SCREEN_WIDTH / PIXEL_SIZE - 20) + 10;
                            temp_y = rand() % (SCREEN_HEIGHT / PIXEL_SIZE - 20) + 10;
                            temp_fulag = 1;
                            for(int k = -4; k <= 4; k++)
                                for(int h = -4; h <= 4; h++)
                                    if(mapp[temp_x + k][temp_y + h] != -1)
                                        temp_fulag = 0;
                        }

                        shahrhaa[shahrhaa_n].id = shahrhaa_n;
                        shahrhaa[shahrhaa_n].keshvar_id = i;
                        shahrhaa[shahrhaa_n].pixel_n = 0;
                        shahrhaa[shahrhaa_n].r = jahaan[shahrhaa[shahrhaa_n].keshvar_id].r;
                        shahrhaa[shahrhaa_n].g = jahaan[shahrhaa[shahrhaa_n].keshvar_id].g;
                        shahrhaa[shahrhaa_n].b = jahaan[shahrhaa[shahrhaa_n].keshvar_id].b;

                        shahrhaa[shahrhaa_n].center_x = temp_x;
                        shahrhaa[shahrhaa_n].center_y = temp_y;
                        if(i == 0)shahrhaa[shahrhaa_n].sarbaaz_n = 401;
                        else shahrhaa[shahrhaa_n].sarbaaz_n = 100;

                        shahrhaa[shahrhaa_n].aayaa_sarbaazferest = 0;

                        sarbaazkhoonesaaz(mapp, &shahrhaa[shahrhaa_n], shahrhaa[shahrhaa_n].center_x, shahrhaa[shahrhaa_n].center_y, 0, 40, 100);

                        shahrhaa_n++;
                        jahaan[i].shahr_n +=1;
                    }
                    keshvarhaa_n++;
                }
                first_time_in_main_menu_loop = 0;
            }





            SDL_Event event;
            while(SDL_PollEvent(&event))
            {
                if(event.type == SDL_QUIT)
                {
                    t = -5;
                }
                else if(event.type == SDL_KEYDOWN)
                {
                    if(event.key.keysym.scancode == SDL_SCANCODE_A && menu_selection == 0)
                    {
                        int mouse_x = SCREEN_WIDTH / 2;
                        int mouse_y = SCREEN_HEIGHT / 2;
                        SDL_PumpEvents();
                        SDL_GetMouseState(&mouse_x, &mouse_y);

                        for(int i = 0; i < shahrhaa_n; i++)
                        {

                            if(distance(mouse_x, mouse_y, (shahrhaa[i].center_x) * PIXEL_SIZE, (shahrhaa[i].center_y) * PIXEL_SIZE) <= 20)
                            {
                                if(shahrhaa[i].keshvar_id == 0 && shahrhaa[i].id != maqsad_id)
                                {
                                    for(int j = 0; j < 5; j++)
                                    {
                                        shahrhaa[i].aayaa_sarbaazferest = 1;
                                        shahrhaa[i].shahr_maqsad_id = maqsad_id;
                                        shahrhaa[i].tedaad_sarbaaz_hamlavi = shahrhaa[i].sarbaaz_n;
                                    }
                                }

                            }

                        }
                    }
                    else if(event.key.keysym.scancode == SDL_SCANCODE_S && menu_selection == 0)
                    {
                        int mouse_x = SCREEN_WIDTH / 2;
                        int mouse_y = SCREEN_HEIGHT / 2;
                        SDL_PumpEvents();
                        SDL_GetMouseState(&mouse_x, &mouse_y);
                        maqsad_x = mouse_x;
                        maqsad_y = mouse_y;
                        for(int i = 0; i < shahrhaa_n; i++)
                        {
                            if(distance(mouse_x, mouse_y, shahrhaa[i].center_x * PIXEL_SIZE, shahrhaa[i].center_y * PIXEL_SIZE) <= 20)
                            {
                                maqsad_id = i;
                            }
                        }
                    }
                }
            }


            if(t % 5 == 0)
            {
                for(int i = 0; i < shahrhaa_n; i++)
                {
                    if(shahrhaa[i].aayaa_sarbaazferest == 1)
                    {
                        if(shahrhaa[i].tedaad_sarbaaz_hamlavi > 5 && shahrhaa[i].sarbaaz_n > 5)
                        {
                            for(int j = 0; j < ALI_GAME_PLAY_SARBAAZ_FERESTAADAN_NERKH; j++)
                            {
                                sarbaazhaa[gsarbaazhaa_n].id = 0;
                                sarbaazhaa[gsarbaazhaa_n].keshvar_id = shahrhaa[i].keshvar_id;
                                sarbaazhaa[gsarbaazhaa_n].shahr_maqsad_id = shahrhaa[i].shahr_maqsad_id;
                                sarbaazhaa[gsarbaazhaa_n].vojood = 1;
                                sarbaazhaa[gsarbaazhaa_n].x = shahrhaa[i].center_x * PIXEL_SIZE + rand() % 50 - 25;
                                sarbaazhaa[gsarbaazhaa_n].y = shahrhaa[i].center_y * PIXEL_SIZE + rand() % 50 - 25;
                                sarbaazhaa[gsarbaazhaa_n].vx = (shahrhaa[shahrhaa[i].shahr_maqsad_id].center_x * PIXEL_SIZE - sarbaazhaa[gsarbaazhaa_n].x);
                                sarbaazhaa[gsarbaazhaa_n].vy = (shahrhaa[shahrhaa[i].shahr_maqsad_id].center_y * PIXEL_SIZE - sarbaazhaa[gsarbaazhaa_n].y);
                                sarbaazhaa[gsarbaazhaa_n].v0 = ALI_GAME_PLAY_SARBAAZ_SPEED / sqrt(sarbaazhaa[gsarbaazhaa_n].vx * sarbaazhaa[gsarbaazhaa_n].vx + sarbaazhaa[gsarbaazhaa_n].vy * sarbaazhaa[gsarbaazhaa_n].vy);

                                sarbaazhaa[gsarbaazhaa_n].vx *= sarbaazhaa[gsarbaazhaa_n].v0;
                                sarbaazhaa[gsarbaazhaa_n].vy *= sarbaazhaa[gsarbaazhaa_n].v0;

                                gsarbaazhaa_n++;

                                shahrhaa[i].sarbaaz_n--;
                                shahrhaa[i].tedaad_sarbaaz_hamlavi--;
                            }

                        }
                        else
                        {
                            shahrhaa[i].aayaa_sarbaazferest = 0;
                        }
                    }
                }
            }


            if(jahaan[0].shahr_n > 1 && menu_selection == 0)
            {
                if(shahrhaa[1].keshvar_id == 0)
                {
                    menu_selection = 1;
                }
                if(shahrhaa[2].keshvar_id == 0)
                {
                    menu_selection = 2;
                }
                if(shahrhaa[3].keshvar_id == 0)
                {
                    menu_selection = 3;
                }
                if(shahrhaa[4].keshvar_id == 0)
                {
                    menu_selection = 4;
                }
                for(int i = 0; i < shahrhaa_n; i++)
                {
                    if(shahrhaa[i].keshvar_id != 0)
                    {
                        for(int j = 0; j < shahrhaa[i].pixel_n; j++)
                        {
                            shahrhaa[i].vx[j] = rand() % 1000;
                            shahrhaa[i].vy[j] = rand() % 1000;
                            shahrhaa[i].vx[j] = shahrhaa[i].vx[j] / 2000;
                            shahrhaa[i].vy[j] = shahrhaa[i].vy[j] / 2000;
                            shahrhaa[i].vx[j] -= 0.25;
                            shahrhaa[i].vy[j] -= 0.25;

                            //shahrhaa[i].vx[j] = 0;
                            //shahrhaa[i].vy[j] = 0;
                        }
                    }
                }
            }
            float zaribdamp = -0.5;
            //updating shahrhaa from here
            if(menu_selection != 0)
            for(int i = 0; i < shahrhaa_n; i++)
            {
                if(shahrhaa[i].keshvar_id != 0)
                {
                    shahrhaa[i].center_x = shahrhaa[i].x[0];
                    shahrhaa[i].center_y = shahrhaa[i].y[0];
                    for(int j = 0; j < shahrhaa[i].pixel_n; j++)
                    {
                        shahrhaa[i].x[j] += shahrhaa[i].vx[j];
                        shahrhaa[i].y[j] += shahrhaa[i].vy[j];

                        //shahrhaa[i].vx[j] += gravitation_x(shahrhaa[i].x[j], shahrhaa[i].y[j], shahrhaa[0].center_x, shahrhaa[0].center_y, 100);
                        //shahrhaa[i].vy[j] += gravitation_y(shahrhaa[i].x[j], shahrhaa[i].y[j], shahrhaa[0].center_x, shahrhaa[0].center_y, 100);

                        //shahrhaa[i].vy[j] += 0.1;   //gravitation

                        if(shahrhaa[i].x[j] > SCREEN_WIDTH / PIXEL_SIZE)
                        {
                            shahrhaa[i].x[j] = SCREEN_WIDTH / PIXEL_SIZE - 1;
                            shahrhaa[i].vx[j] *= zaribdamp;
                        }
                        if(shahrhaa[i].x[j] < 0)
                        {
                            shahrhaa[i].x[j] = 0;
                            shahrhaa[i].vx[j] *= zaribdamp;
                        }
                        if(shahrhaa[i].y[j] > SCREEN_HEIGHT / PIXEL_SIZE)
                        {
                            shahrhaa[i].y[j] = SCREEN_HEIGHT / PIXEL_SIZE - 1;
                            shahrhaa[i].vy[j] *= zaribdamp;
                        }
                        if(shahrhaa[i].y[j] < 0)
                        {
                            shahrhaa[i].y[j] = 0;
                            shahrhaa[i].vy[j] *= zaribdamp;
                        }
                    }
                }
            }

            //updating sahhrhaa till here
            mappupdate(mapp, shahrhaa, shahrhaa_n);
            naqshekesh(zaayande, shahrhaa, shahrhaa_n, mapp);
            sarbaazkesh(zaayande, jahaan, keshvarhaa_n);
            updatesarbaazhaa(shahrhaa, shahrhaa_n, jahaan, keshvarhaa_n, 0);
            naamnevis(zaayande, shahrhaa);
            if(maqsad_id != -1 && menu_selection == 0)
            {
                maqsadkesh(zaayande, maqsad_id, shahrhaa[maqsad_id].center_x, shahrhaa[maqsad_id].center_y);
            }
            showlog(zaayande, username, users_scores[user_id]);
            if(menu_selection != 0 && shahrhaa[0].aayaa_sarbaazferest == 0)
            {
                if(menu_selection == 1)
                {
                    game_state = ALI_SELECT_MAP;
                    menu_selection = 0;
                    first_time_in_make_map_loop = 1;
                }
                else if(menu_selection == 2)
                {
                    game_state = ALI_SCOREBOARD;
                }
                else if(menu_selection == 4)
                {
                    t = -5;
                }
                gsarbaazhaa_n = 0;
            }

        }
        else if(game_state == ALI_GAME_PLAY)
        {
            if(first_time_in_game_play_loop == 1)
            {
                first_t_in_game_play = t;

                first_time_in_game_play_loop = 0;
            }

            SDL_Event event;
            while(SDL_PollEvent(&event))
            {
                if(event.type == SDL_QUIT)
                {
                    t = -5;
                }
                else if(event.type == SDL_KEYDOWN)
                {
                    if(event.key.keysym.scancode == SDL_SCANCODE_A)
                    {
                        int mouse_x = SCREEN_WIDTH / 2;
                        int mouse_y = SCREEN_HEIGHT / 2;
                        SDL_PumpEvents();
                        SDL_GetMouseState(&mouse_x, &mouse_y);

                        for(int i = 0; i < shahrhaa_n; i++)
                        {

                            if(distance(mouse_x, mouse_y, (shahrhaa[i].center_x) * PIXEL_SIZE, (shahrhaa[i].center_y) * PIXEL_SIZE) <= 20)
                            {
                                if(shahrhaa[i].keshvar_id == 1 && shahrhaa[i].id != maqsad_id) //--------------------------------------------------------warning------------------------------------
                                {
                                    for(int j = 0; j < 5; j++)
                                    {
                                        shahrhaa[i].aayaa_sarbaazferest = 1;
                                        shahrhaa[i].shahr_maqsad_id = maqsad_id;
                                        shahrhaa[i].tedaad_sarbaaz_hamlavi = shahrhaa[i].sarbaaz_n;
                                    }
                                }

                            }

                        }
                    }
                    else if(event.key.keysym.scancode == SDL_SCANCODE_S)
                    {
                        int mouse_x = SCREEN_WIDTH / 2;
                        int mouse_y = SCREEN_HEIGHT / 2;
                        SDL_PumpEvents();
                        SDL_GetMouseState(&mouse_x, &mouse_y);
                        maqsad_x = mouse_x;
                        maqsad_y = mouse_y;
                        for(int i = 0; i < shahrhaa_n; i++)
                        {
                            if(distance(mouse_x, mouse_y, shahrhaa[i].center_x * PIXEL_SIZE, shahrhaa[i].center_y * PIXEL_SIZE) <= 20)
                            {
                                maqsad_id = i;
                            }
                        }
                    }
                }
                else if(event.type == SDL_MOUSEBUTTONDOWN)
                {
                    if(event.button.button == SDL_BUTTON_LEFT)
                    {

                    }
                }
            }
            if(t % 1 == 0)
            {
                jenaazebar();
            }
            if(t % 2 == 0)
            {
                for(int i = 0; i < shahrhaa_n; i++)
                {
                    if((shahrhaa[i].sarbaaz_n < ALI_GAME_PLAY_MAX_SARBAAZ && shahrhaa[i].keshvar_id != 0) || jahaan[shahrhaa[i].keshvar_id].potion == ALI_MAJOON_AFZAAYESH_SARBAAZ_NAMAHDOOD)
                    {
                        shahrhaa[i].sarbaaz_n += ALI_GAME_PLAY_SARBAAZ_PER_SAANIYE;
                        if(jahaan[shahrhaa[i].keshvar_id].potion == ALI_MAJOON_AFZAAYESH_NERKH_TOLID_SARBAAZ)
                        {
                            shahrhaa[i].sarbaaz_n += ALI_GAME_PLAY_SARBAAZ_PER_SAANIYE;
                        }
                    }


                }
            }
            //UPDATE E TOLIDE SARBAAZ:
            if(t % 5 == 0)
            {
                for(int i = 0; i < shahrhaa_n; i++)
                {
                    if(shahrhaa[i].aayaa_sarbaazferest == 1)
                    {
                        if(shahrhaa[i].tedaad_sarbaaz_hamlavi > 5 && shahrhaa[i].sarbaaz_n > 5)
                        {
                            for(int j = 0; j < ALI_GAME_PLAY_SARBAAZ_FERESTAADAN_NERKH; j++)
                            {
                                sarbaazhaa[gsarbaazhaa_n].id = 0;
                                sarbaazhaa[gsarbaazhaa_n].keshvar_id = shahrhaa[i].keshvar_id;
                                sarbaazhaa[gsarbaazhaa_n].shahr_maqsad_id = shahrhaa[i].shahr_maqsad_id;
                                sarbaazhaa[gsarbaazhaa_n].vojood = 1;
                                sarbaazhaa[gsarbaazhaa_n].x = shahrhaa[i].center_x * PIXEL_SIZE + rand() % 50 - 25;
                                sarbaazhaa[gsarbaazhaa_n].y = shahrhaa[i].center_y * PIXEL_SIZE + rand() % 50 - 25;
                                sarbaazhaa[gsarbaazhaa_n].vx = (shahrhaa[shahrhaa[i].shahr_maqsad_id].center_x * PIXEL_SIZE - sarbaazhaa[gsarbaazhaa_n].x);
                                sarbaazhaa[gsarbaazhaa_n].vy = (shahrhaa[shahrhaa[i].shahr_maqsad_id].center_y * PIXEL_SIZE - sarbaazhaa[gsarbaazhaa_n].y);
                                sarbaazhaa[gsarbaazhaa_n].v0 = ALI_GAME_PLAY_SARBAAZ_SPEED / sqrt(sarbaazhaa[gsarbaazhaa_n].vx * sarbaazhaa[gsarbaazhaa_n].vx + sarbaazhaa[gsarbaazhaa_n].vy * sarbaazhaa[gsarbaazhaa_n].vy);

                                sarbaazhaa[gsarbaazhaa_n].vx *= sarbaazhaa[gsarbaazhaa_n].v0;
                                sarbaazhaa[gsarbaazhaa_n].vy *= sarbaazhaa[gsarbaazhaa_n].v0;

                                gsarbaazhaa_n++;

                                shahrhaa[i].sarbaaz_n--;
                                shahrhaa[i].tedaad_sarbaaz_hamlavi--;
                            }

                        }
                        else
                        {
                            shahrhaa[i].aayaa_sarbaazferest = 0;
                        }
                    }
                }
            }
            if((t - first_t_in_game_play) > 100)
            {
                // AI department till the next comment
                for(int i = 0; i < shahrhaa_n; i++)
                {
                    if(shahrhaa[i].keshvar_id >= 2)
                    {
                        int min_dis = 1351313;
                        int min_dis_id = -1;
                        for(int j = 0; j < shahrhaa_n; j++)
                        {
                            if(shahrhaa[j].keshvar_id != shahrhaa[i].keshvar_id)
                            {
                                int diss = distance(shahrhaa[i].center_x, shahrhaa[i].center_y, shahrhaa[j].center_x, shahrhaa[j].center_y);
                                if(diss < min_dis)
                                {
                                    min_dis = diss;
                                    min_dis_id = j;
                                }
                            }
                        }
                        if(min_dis_id != -1)
                        {
                            if(shahrhaa[i].aayaa_sarbaazferest == 0 && shahrhaa[i].sarbaaz_n >= ALI_AI_MINIMUM_SARBAAZ_FOR_ATTACK)
                            {
                                shahrhaa[i].aayaa_sarbaazferest = 1;
                                shahrhaa[i].shahr_maqsad_id = min_dis_id;//rand() % shahrhaa_n;
                                shahrhaa[i].tedaad_sarbaaz_hamlavi = shahrhaa[i].sarbaaz_n;
                            }
                        }
                    }
                }
                // AI department from the previous comment
            }
            if(isthereanymajoon == 0 && rand() % 100 == 4)
            {
                isthereanymajoon = 1;
                majoon_no = rand() % 4;
                int shahr1_id = rand() % shahrhaa_n;
                int shahr2_id = rand() % shahrhaa_n;
                while(shahr1_id == shahr2_id)
                {
                    shahr2_id = rand() % shahrhaa_n;
                }
                majoon_x = shahrhaa[shahr2_id].center_x / 2 * PIXEL_SIZE + shahrhaa[shahr1_id].center_x / 2 * PIXEL_SIZE;
                majoon_y = shahrhaa[shahr2_id].center_y / 2 * PIXEL_SIZE + shahrhaa[shahr1_id].center_y / 2 * PIXEL_SIZE;
            }


            naqshekesh(zaayande, shahrhaa, shahrhaa_n, mapp);
            updatesarbaazhaa(shahrhaa, shahrhaa_n, jahaan, keshvarhaa_n, t);
            sarbaazkesh(zaayande, jahaan, keshvarhaa_n);
            if(isthereanymajoon == 1)
            {
                if(majoon_no == 0)
                    stringRGBA(zaayande, majoon_x, majoon_y, "P", 255, 255, 0, 255);
                if(majoon_no == 1)
                    stringRGBA(zaayande, majoon_x, majoon_y, "P", 255, 0, 255, 255);
                if(majoon_no == 2)
                    stringRGBA(zaayande, majoon_x, majoon_y, "P", 0, 255, 255, 255);
                if(majoon_no == 3)
                    stringRGBA(zaayande, majoon_x, majoon_y, "P", 255, 0, 0, 255);
            }

            if(maqsad_id != -1)
            {
                maqsadkesh(zaayande, maqsad_id, shahrhaa[maqsad_id].center_x, shahrhaa[maqsad_id].center_y);
            }
            //neshan daadane asare majoon rooye shahrhaa
            for(int i = 0; i < keshvarhaa_n; i++)
            {
                if(jahaan[i].potion != -1)
                {
                    if(t - jahaan[i].starting_t >= ALI_ZAMAAN_ASAR_MAJOON)
                    {
                        jahaan[i].potion = -1;
                    }
                }
            }
            for(int i = 0; i < shahrhaa_n; i++)
            {
                if(jahaan[shahrhaa[i].keshvar_id].potion != -1)
                {
                    float aa = t - jahaan[shahrhaa[i].keshvar_id].starting_t;
                    aa *= 255;
                    aa /= ALI_ZAMAAN_ASAR_MAJOON;
                    if(jahaan[shahrhaa[i].keshvar_id].potion == 0)
                        stringRGBA(zaayande, shahrhaa[i].center_x * PIXEL_SIZE - 4 * PIXEL_SIZE, shahrhaa[i].center_y * PIXEL_SIZE + 3 * PIXEL_SIZE, "MAJOONED", 255, 255, 0, 255 - aa);
                    if(jahaan[shahrhaa[i].keshvar_id].potion == 1)
                        stringRGBA(zaayande, shahrhaa[i].center_x * PIXEL_SIZE - 4 * PIXEL_SIZE, shahrhaa[i].center_y * PIXEL_SIZE + 3 * PIXEL_SIZE, "MAJOONED", 255, 0, 255, 255 - aa);
                    if(jahaan[shahrhaa[i].keshvar_id].potion == 2)
                        stringRGBA(zaayande, shahrhaa[i].center_x * PIXEL_SIZE - 4 * PIXEL_SIZE, shahrhaa[i].center_y * PIXEL_SIZE + 3 * PIXEL_SIZE, "MAJOONED", 0, 255, 255, 255 - aa);
                    if(jahaan[shahrhaa[i].keshvar_id].potion == 3)
                        stringRGBA(zaayande, shahrhaa[i].center_x * PIXEL_SIZE - 4 * PIXEL_SIZE, shahrhaa[i].center_y * PIXEL_SIZE + 3 * PIXEL_SIZE, "MAJOONED", 255, 0, 0, 255 - aa);
                }
            }
            if(jahaan[1].shahr_n == 0)
                game_state = ALI_AFTER_LOOSE_MENU;
            int has_won = 1;
            for(int i = 2; i < keshvarhaa_n; i++)
            {
                if(jahaan[i].shahr_n != 0)
                {
                    has_won = 0;
                }
            }
            if(has_won == 1)
            {
                game_state = ALI_AFTER_WIN_MENU;
                first_time_in_after_win_menu_loop = 1;
            }
        }
        else if(game_state == ALI_AFTER_WIN_MENU)
        {
            if(first_time_in_after_win_menu_loop == 1)
            {

                for(int i = 0; i < 50; i++)
                {
                    wx[i] = rand() % SCREEN_WIDTH;
                    wy[i] = rand() % SCREEN_HEIGHT;
                    wvx[i] = rand() % 1000 - 500;
                    wvy[i] = rand() % 1000 - 500;
                    wvx[i] /= 100;
                    wvy[i] /= 100;
                    users_scores[user_id] += 111;
                }
                first_time_in_after_win_menu_loop = 0;
            }


            for(int i = 0; i < 50; i++)
            {
                if(i < 25)
                    stringRGBA(zaayande, wx[i], wy[i], "YOU WON!", rand() % 256, rand() % 256, rand() % 256, 255);
                else
                    stringRGBA(zaayande, wx[i], wy[i], "PRESS ENTER TO CONTINUE.", 255, 255, 255, 150);
                wx[i] += wvx[i];
                wy[i] += wvy[i];
                if(wx[i] < 0){wx[i] = 0; wvx[i] *= -1;}
                if(wy[i] < 0){wy[i] = 0; wvy[i] *= -1;}
                if(wx[i] >= SCREEN_WIDTH){wx[i] = SCREEN_WIDTH - 1; wvx[i] *= -1;}
                if(wy[i] >= SCREEN_HEIGHT){wy[i] = SCREEN_HEIGHT - 1; wvy[i] *= -1;}
            }




            first_time_in_main_menu_loop = 1;
            maqsad_id = -1;

            SDL_Event event;
            while(SDL_PollEvent(&event))
            {
                if(event.type == SDL_QUIT)
                {
                    t = -5;
                }
                else if(event.type == SDL_KEYDOWN)
                {
                    if(event.key.keysym.scancode == SDL_SCANCODE_RETURN)
                    {
                        game_state = ALI_MAIN_MENU;
                    }
                }
            }
        }
        else if(game_state == ALI_AFTER_LOOSE_MENU)
        {
            if(first_time_in_after_loose_menu_loop == 1)
            {
                for(int i = 0; i < 50; i++)
                {
                    wx[i] = rand() % SCREEN_WIDTH;
                    wy[i] = rand() % SCREEN_HEIGHT;
                    wvx[i] = rand() % 1000 - 500;
                    wvy[i] = rand() % 1000 - 500;
                    wvx[i] /= 100;
                    wvy[i] /= 100;
                    users_scores[user_id] -= 111;
                }
                first_time_in_after_loose_menu_loop = 0;
            }


            for(int i = 0; i < 50; i++)
            {
                if(i < 15)
                    stringRGBA(zaayande, wx[i], wy[i], "BOOOOOOOO!", rand() % 256, rand() % 256, rand() % 256, 255);
                else if(i < 35)
                    stringRGBA(zaayande, wx[i], wy[i], "LOOOOOSER!", rand() % 256, rand() % 256, rand() % 256, 255);
                else if(i < 45)
                    stringRGBA(zaayande, wx[i], wy[i], "YOU LOST AS MOST OF THE TIMES", 255, 255, 255, 200);
                else
                    stringRGBA(zaayande, wx[i], wy[i], "PRESS ENTER TO CONTINUE.", 255, 255, 255, 100);
                wx[i] += wvx[i];
                wy[i] += wvy[i];
                if(wx[i] < 0){wx[i] = 0; wvx[i] *= -1;}
                if(wy[i] < 0){wy[i] = 0; wvy[i] *= -1;}
                if(wx[i] >= SCREEN_WIDTH){wx[i] = SCREEN_WIDTH - 1; wvx[i] *= -1;}
                if(wy[i] >= SCREEN_HEIGHT){wy[i] = SCREEN_HEIGHT - 1; wvy[i] *= -1;}
            }




            first_time_in_main_menu_loop = 1;
            maqsad_id = -1;

            SDL_Event event;
            while(SDL_PollEvent(&event))
            {
                if(event.type == SDL_QUIT)
                {
                    t = -5;
                }
                else if(event.type == SDL_KEYDOWN)
                {
                    if(event.key.keysym.scancode == SDL_SCANCODE_RETURN)
                    {
                        game_state = ALI_MAIN_MENU;
                        first_time_in_main_menu_loop = 1;
                    }
                }
            }
        }
        else if(game_state == ALI_SELECT_MAP)
        {
            if(first_time_in_select_map_loop == 1)
            {
                FILE* map_file;
                if(current_mapp == 1)
                {
                    map_file = fopen("mapp1.txt", "r");
                }
                else
                {
                    map_file = fopen("mapp2.txt", "r");
                }
                int xs[100];
                int ys[100];
                for(int i = 0; i < 8; i++)
                {
                    fscanf(map_file, "%d %d\n", &xs[i], &ys[i]);

                }
                fclose(map_file);
                shahrhaa_n = 0;
                keshvarhaa_n = 0;
                for(int i = 0; i < 500; i++)
                {
                    for(int j = 0; j < 500; j++)
                    {
                        mapp[i][j] = -1;
                    }
                }
                for(int i = 0; i < 4; i++)
                {
                    jahaan[i].id = keshvarhaa_n;
                    jahaan[i].id = i;
                    jahaan[i].r = rand() % 256;
                    jahaan[i].g = rand() % 256;
                    jahaan[i].b = rand() % 256;
                    int rang = i;
                    if(rang == 0) {jahaan[i].r = 100; jahaan[i].g = 100; jahaan[i].b = 100;}
                    else if(rang == 1) {jahaan[i].r = 255; jahaan[i].g = 148; jahaan[i].b = 103;}
                    else if(rang == 2) {jahaan[i].r = 69; jahaan[i].g = 255; jahaan[i].b = 197;}
                    else if(rang == 3) {jahaan[i].r = 101; jahaan[i].g = 208; jahaan[i].b = 255;}
                    else if(rang == 4) {jahaan[i].r = 250; jahaan[i].g = 23; jahaan[i].b = 100;}
                    else if(rang % 3 == 0) jahaan[i].r = 255;
                    else if(rang % 3 == 1) jahaan[i].g = 255;
                    else if(rang % 3 == 2) jahaan[i].b = 255;
                    jahaan[i].shahr_n = 0;
                    jahaan[i].vojood = 1;
                    jahaan[i].potion = -1;
                    int sh;
                    if(jahaan[i].id == 0)
                        sh = 2;
                    else if(jahaan[i].id == 1)
                        sh = 2;
                    else
                        sh = 2;

                    for(int j = 0; j < sh; j++)
                    {
                        shahrhaa[shahrhaa_n].id = shahrhaa_n;
                        shahrhaa[shahrhaa_n].keshvar_id = i;
                        shahrhaa[shahrhaa_n].pixel_n = 0;
                        shahrhaa[shahrhaa_n].r = jahaan[shahrhaa[shahrhaa_n].keshvar_id].r;
                        shahrhaa[shahrhaa_n].g = jahaan[shahrhaa[shahrhaa_n].keshvar_id].g;
                        shahrhaa[shahrhaa_n].b = jahaan[shahrhaa[shahrhaa_n].keshvar_id].b;

                        shahrhaa[shahrhaa_n].center_x = xs[shahrhaa_n];
                        shahrhaa[shahrhaa_n].center_y = ys[shahrhaa_n];
                        shahrhaa[shahrhaa_n].sarbaaz_n = rand() % 100;

                        shahrhaa[shahrhaa_n].aayaa_sarbaazferest = 0;

                        sarbaazkhoonesaaz(mapp, &shahrhaa[shahrhaa_n], shahrhaa[shahrhaa_n].center_x, shahrhaa[shahrhaa_n].center_y, 0, 40, 100);

                        shahrhaa_n++;
                        jahaan[i].shahr_n +=1;
                    }
                    keshvarhaa_n++;
                }
                first_time_in_select_map_loop = 0;
            }

            SDL_Event event;
            while(SDL_PollEvent(&event))
            {
                if(event.type == SDL_QUIT)
                {
                    t = -5;
                }
                else if(event.type == SDL_KEYDOWN)
                {
                    if(event.key.keysym.scancode == SDL_SCANCODE_RETURN)
                    {
                        game_state = ALI_GAME_PLAY;
                    }
                    else if(event.key.keysym.scancode == SDL_SCANCODE_N)
                    {
                        if(current_mapp == 1)
                        {
                            current_mapp = 2;
                            first_time_in_select_map_loop = 1;
                        }
                        else
                        {
                            current_mapp = 1;
                            first_time_in_select_map_loop = 1;
                        }
                    }
                    else if(event.key.keysym.scancode == SDL_SCANCODE_S)
                    {
                        game_state = ALI_MAKE_MAP;
                    }
                }
            }


            naqshekesh(zaayande, shahrhaa, shahrhaa_n, mapp);
            select_map_notes(zaayande);

        }
        else if(game_state == ALI_MAKE_MAP)
        {
            if(first_time_in_make_map_loop == 1)
            {
                int montakhab = 0;
                int tedaad_keshvar = 2;
                int tedaad_shahr_bisaaheb = 5;
                int tedaad_shahr_khodi = 1;
                int tedaad_shahr_doshmanhaa = 1;
                first_time_in_make_map_loop = 0;
            }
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
                        if(montakhab == 0)
                        {
                            if(tedaad_keshvar < 6)
                            {
                                tedaad_keshvar++;
                            }
                        }
                        else if(montakhab == 1)
                        {
                            if(tedaad_shahr_bisaaheb < 10)
                            {
                                tedaad_shahr_bisaaheb++;
                            }
                        }
                        else if(montakhab == 2)
                        {
                            if(tedaad_shahr_khodi < 10)
                            {
                                tedaad_shahr_khodi++;
                            }
                        }
                        else if(montakhab == 3)
                        {
                            if(tedaad_shahr_doshmanhaa < 4)
                            {
                                tedaad_shahr_doshmanhaa++;
                            }
                        }
                    }
                    else if(event.key.keysym.scancode == SDL_SCANCODE_S)
                    {
                        if(montakhab == 0)
                        {
                            if(tedaad_keshvar > 2)
                            {
                                tedaad_keshvar--;
                            }
                        }
                        else if(montakhab == 1)
                        {
                            if(tedaad_shahr_bisaaheb > 0)
                            {
                                tedaad_shahr_bisaaheb--;
                            }
                        }
                        else if(montakhab == 2)
                        {
                            if(tedaad_shahr_khodi > 1)
                            {
                                tedaad_shahr_khodi--;
                            }
                        }
                        else if(montakhab == 3)
                        {
                            if(tedaad_shahr_doshmanhaa > 1)
                            {
                                tedaad_shahr_doshmanhaa--;
                            }
                        }
                    }
                    else if(event.key.keysym.scancode == SDL_SCANCODE_RETURN)
                    {
                        if(montakhab != 3)
                        {
                            montakhab++;
                        }
                        else
                        {
                            shahrhaa_n = 0;
                            keshvarhaa_n = 0;
                            for(int i = 0; i < 500; i++)
                            {
                                for(int j = 0; j < 500; j++)
                                {
                                    mapp[i][j] = -1;
                                }
                            }
                            for(int i = 0; i < tedaad_keshvar + 1; i++)
                            {
                                jahaan[i].id = keshvarhaa_n;
                                jahaan[i].id = i;
                                jahaan[i].r = rand() % 256;
                                jahaan[i].g = rand() % 256;
                                jahaan[i].b = rand() % 256;
                                int rang = i;
                                if(rang == 0) {jahaan[i].r = 100; jahaan[i].g = 100; jahaan[i].b = 100;}
                                else if(rang == 1) {jahaan[i].r = 255; jahaan[i].g = 148; jahaan[i].b = 103;}
                                else if(rang == 2) {jahaan[i].r = 69; jahaan[i].g = 255; jahaan[i].b = 197;}
                                else if(rang == 3) {jahaan[i].r = 101; jahaan[i].g = 208; jahaan[i].b = 255;}
                                else if(rang == 4) {jahaan[i].r = 250; jahaan[i].g = 23; jahaan[i].b = 100;}
                                else if(rang % 3 == 0) jahaan[i].r = 255;
                                else if(rang % 3 == 1) jahaan[i].g = 255;
                                else if(rang % 3 == 2) jahaan[i].b = 255;
                                jahaan[i].shahr_n = 0;
                                jahaan[i].vojood = 1;
                                jahaan[i].potion = -1;
                                int sh;
                                if(jahaan[i].id == 0)
                                    sh = tedaad_shahr_bisaaheb;
                                else if(jahaan[i].id == 1)
                                    sh = tedaad_shahr_khodi;
                                else
                                    sh = tedaad_shahr_doshmanhaa;

                                for(int j = 0; j < sh; j++)
                                {
                                    int temp_x = rand() % (SCREEN_WIDTH / PIXEL_SIZE - 20) + 10;
                                    int temp_y = rand() % (SCREEN_HEIGHT / PIXEL_SIZE - 20) + 10;
                                    int temp_fulag = 1;
                                    for(int k = -4; k <= 4; k++)
                                        for(int h = -4; h <= 4; h++)
                                            if(mapp[temp_x + k][temp_y + h] != -1)
                                                temp_fulag = 0;
                                    while(1 - temp_fulag)
                                    {
                                        temp_x = rand() % (SCREEN_WIDTH / PIXEL_SIZE - 20) + 10;
                                        temp_y = rand() % (SCREEN_HEIGHT / PIXEL_SIZE - 20) + 10;
                                        temp_fulag = 1;
                                        for(int k = -4; k <= 4; k++)
                                            for(int h = -4; h <= 4; h++)
                                                if(mapp[temp_x + k][temp_y + h] != -1)
                                                    temp_fulag = 0;
                                    }
                                    shahrhaa[shahrhaa_n].id = shahrhaa_n;
                                    shahrhaa[shahrhaa_n].keshvar_id = i;
                                    shahrhaa[shahrhaa_n].pixel_n = 0;
                                    shahrhaa[shahrhaa_n].r = jahaan[shahrhaa[shahrhaa_n].keshvar_id].r;
                                    shahrhaa[shahrhaa_n].g = jahaan[shahrhaa[shahrhaa_n].keshvar_id].g;
                                    shahrhaa[shahrhaa_n].b = jahaan[shahrhaa[shahrhaa_n].keshvar_id].b;

                                    shahrhaa[shahrhaa_n].center_x = temp_x;
                                    shahrhaa[shahrhaa_n].center_y = temp_y;
                                    shahrhaa[shahrhaa_n].sarbaaz_n = rand() % 100;

                                    shahrhaa[shahrhaa_n].aayaa_sarbaazferest = 0;

                                    sarbaazkhoonesaaz(mapp, &shahrhaa[shahrhaa_n], shahrhaa[shahrhaa_n].center_x, shahrhaa[shahrhaa_n].center_y, 0, 40, 100);

                                    shahrhaa_n++;
                                    jahaan[i].shahr_n +=1;
                                }
                                keshvarhaa_n++;
                            }
                            game_state = ALI_GAME_PLAY;
                        }
                    }
                }
            }
            char t[100];
            if(montakhab == 0)
            {
                stringRGBA(zaayande, 300, 100, "NUMBER OF COUNTRIES: ", 255, 0, 255, 255);
                adadsaaz(t, tedaad_keshvar);
                stringRGBA(zaayande, 550, 100, t, 255, 0, 255, 255);

                stringRGBA(zaayande, 300, 200, "NUMBER OF FREE STATES: ", 255, 255, 255, 100);
                adadsaaz(t, tedaad_shahr_bisaaheb);
                stringRGBA(zaayande, 550, 200, t, 255, 255, 255, 100);

                stringRGBA(zaayande, 300, 300, "NUMBER OF YOUR STATES: ", 255, 255, 255, 100);
                adadsaaz(t, tedaad_shahr_khodi);
                stringRGBA(zaayande, 550, 300, t, 255, 255, 255, 100);

                stringRGBA(zaayande, 300, 400, "NUMBER OF YOUR ENEMY'S STATES: ", 255, 255, 255, 100);
                adadsaaz(t, tedaad_shahr_doshmanhaa);
                stringRGBA(zaayande, 550, 400, t, 255, 255, 255, 100);

            }
            else if(montakhab == 1)
            {
                stringRGBA(zaayande, 300, 100, "NUMBER OF COUNTRIES: ", 255, 255, 255, 100);
                adadsaaz(t, tedaad_keshvar);
                stringRGBA(zaayande, 550, 100, t, 255, 255, 255, 100);

                stringRGBA(zaayande, 300, 200, "NUMBER OF FREE STATES: ", 0, 255, 255, 255);
                adadsaaz(t, tedaad_shahr_bisaaheb);
                stringRGBA(zaayande, 550, 200, t, 0, 255, 255, 255);

                stringRGBA(zaayande, 300, 300, "NUMBER OF YOUR STATES: ", 255, 255, 255, 100);
                adadsaaz(t, tedaad_shahr_khodi);
                stringRGBA(zaayande, 550, 300, t, 255, 255, 255, 100);

                stringRGBA(zaayande, 300, 400, "NUMBER OF YOUR ENEMY'S STATES: ", 255, 255, 255, 100);
                adadsaaz(t, tedaad_shahr_doshmanhaa);
                stringRGBA(zaayande, 550, 400, t, 255, 255, 255, 100);
            }
            else if(montakhab == 2)
            {
                stringRGBA(zaayande, 300, 100, "NUMBER OF COUNTRIES: ", 255, 255, 255, 100);
                adadsaaz(t, tedaad_keshvar);
                stringRGBA(zaayande, 550, 100, t, 255, 255, 255, 100);

                stringRGBA(zaayande, 300, 200, "NUMBER OF FREE STATES: ", 255, 255, 255, 100);
                adadsaaz(t, tedaad_shahr_bisaaheb);
                stringRGBA(zaayande, 550, 200, t, 255, 255, 255, 100);

                stringRGBA(zaayande, 300, 300, "NUMBER OF YOUR STATES: ", 255, 255, 0, 255);
                adadsaaz(t, tedaad_shahr_khodi);
                stringRGBA(zaayande, 550, 300, t, 255, 255, 0, 255);

                stringRGBA(zaayande, 300, 400, "NUMBER OF YOUR ENEMY'S STATES: ", 255, 255, 255, 100);
                adadsaaz(t, tedaad_shahr_doshmanhaa);
                stringRGBA(zaayande, 550, 400, t, 255, 255, 255, 100);
            }
            else if(montakhab == 3)
            {
                stringRGBA(zaayande, 300, 100, "NUMBER OF COUNTRIES: ", 255, 255, 255, 100);
                adadsaaz(t, tedaad_keshvar);
                stringRGBA(zaayande, 550, 100, t, 255, 255, 255, 100);

                stringRGBA(zaayande, 300, 200, "NUMBER OF FREE STATES: ", 255, 255, 255, 100);
                adadsaaz(t, tedaad_shahr_bisaaheb);
                stringRGBA(zaayande, 550, 200, t, 255, 255, 255, 100);

                stringRGBA(zaayande, 300, 300, "NUMBER OF YOUR STATES: ", 255, 255, 255, 100);
                adadsaaz(t, tedaad_shahr_khodi);
                stringRGBA(zaayande, 550, 300, t, 255, 255, 255, 100);

                stringRGBA(zaayande, 300, 400, "NUMBER OF YOUR ENEMY'S STATES: ", 10, 180, 255, 255);
                adadsaaz(t, tedaad_shahr_doshmanhaa);
                stringRGBA(zaayande, 550, 400, t, 10, 180, 255, 255);
            }
        }
        else if(game_state == ALI_SCOREBOARD)
        {
            int first_user_id = 0;
            int second_user_id = 0;
            int third_user_id = 0;
            for(int i = 0; i < users_n; i++)
            {
                if(users_scores[i] > users_scores[first_user_id])
                {
                    first_user_id = i;
                }
            }
            if(first_user_id == 0)
                second_user_id = 1;
            for(int i = 0; i < users_n; i++)
            {
                if(users_scores[i] > users_scores[second_user_id] && i != first_user_id)
                {
                    second_user_id = i;
                }
            }
            if(first_user_id == 0)
            {
                if(second_user_id == 1)
                {
                    third_user_id = 2;
                }
                else
                {
                    third_user_id = 1;
                }
            }
            else if(second_user_id == 0)
            {
                if(first_user_id == 1)
                {
                    third_user_id = 2;
                }
                else
                {
                    third_user_id = 1;
                }
            }
            for(int i = 0; i < users_n; i++)
            {
                if(users_scores[i] > users_scores[third_user_id] && i != first_user_id && i != second_user_id)
                {
                    third_user_id = i;
                }
            }

            SDL_Event event;
            while(SDL_PollEvent(&event))
            {
                if(event.type == SDL_QUIT)
                {
                    t = -5;
                }
                else if(event.type == SDL_KEYDOWN)
                {
                    if(event.key.keysym.scancode == SDL_SCANCODE_ESCAPE || event.key.keysym.scancode == SDL_SCANCODE_RETURN)
                    {
                        first_time_in_main_menu_loop = 1;
                        game_state = ALI_MAIN_MENU;
                    }
                }
            }

            stringRGBA(zaayande, 300, 300, "1.",255, 255, 255, 255);
            stringRGBA(zaayande, 320, 300, usernames[first_user_id],255, 255, 255, 255);

            stringRGBA(zaayande, 300, 350, "2.",255, 255, 255, 255);
            stringRGBA(zaayande, 320, 350, usernames[second_user_id],255, 255, 255, 255);

            stringRGBA(zaayande, 300, 400, "3.",255, 255, 255, 255);
            stringRGBA(zaayande, 320, 400, usernames[third_user_id],255, 255, 255, 255);

        }
        SDL_RenderPresent(zaayande);
        SDL_Delay(1000 / FPS);
        t++;
    }

    FILE* users_file;
    users_file = fopen("users.txt", "w");
    fprintf(users_file, "%d\n", users_n);
    for(int i = 0; i < users_n; i++)
    {
        fprintf(users_file, "%s %d\n", usernames[i], users_scores[i]);
    }
    fclose(users_file);
    SDL_DestroyWindow(panjare);


    return 0;
}
