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

#define ALI_SELECTIONS_N 4
#define ALI_SELECTION_NEW_GAME 0
#define ALI_SELECTION_LOAD_GAME 1
#define ALI_SELECTION_ABOUT_US 2
#define ALI_SELECTION_EXIT 3

#define ALI_GAME_PLAY_MAX_SARBAAZ 240
#define ALI_GAME_PLAY_SARBAAZ_SPEED 5
#define ALI_GAME_PLAY_SARBAAZ_FERESTAADAN_NERKH 5
#define ALI_GAME_PLAY_SARBAAZ_PER_SAANIYE 1

#define ALI_AI_MINIMUM_SARBAAZ_FOR_ATTACK 20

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

struct shahr
{
    int id;
    int keshvar_id;

    int center_x; // in my pixel units
    int center_y; // in my pixel units

    int pixel_n;
    int x[1000]; // in my pixel units
    int y[1000]; // in my pixel units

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

void updatesarbaazhaa( struct shahr shahrhaa[100], int shahrhaa_n, struct keshvar jahaan[100], int keshvarhaa_n)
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
    }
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
void motalaashimenu(SDL_Renderer* zaayande, int selection)
{
    if(selection % 4 != ALI_SELECTION_EXIT)
    {
        selection = -3;
    }
    int r = 0;
    int g = 0;
    int b = 0;

    float px[2000];
    float py[2000];

    float pr[2000];
    float pg[2000];
    float pb[2000];
    float pa[2000];

    float vx[2000];
    float vy[2000];
    float ax[2000];
    float ay[2000];
    int n = 0;

    float aayy = 0.1;

    for(int i = 10; i < 55; i++)
    {
        if(selection % ALI_SELECTIONS_N == ALI_SELECTION_NEW_GAME)
        {
            for(int j = 10; j < 15; j++)
            {
                r = 101;
                g = 208;
                b = 255;
                px[n] = i;
                py[n] = j;
                pr[n] = 101;
                pg[n] = 208;
                pb[n] = 255;
                pa[n] = 255;
                vx[n] = (SCREEN_WIDTH / PIXEL_SIZE / 2 - 33);
                vy[n] = (SCREEN_HEIGHT / PIXEL_SIZE / 2 - 12);

                vx[n] /= 100;
                vy[n] /= 100;

                ax[n] = 0;
                ay[n] = 0;
                n += 1;
                //putpixel(zaayande, i * PIXEL_SIZE, j * PIXEL_SIZE, PIXEL_SIZE, 2, 101, 208, 255, 255);
            }
        }
        else
        {
            for(int j = 10; j < 15; j++)
            {
                px[n] = i;
                py[n] = j;
                pr[n] = 101;
                pg[n] = 208;
                pb[n] = 255;
                pa[n] = 255;
                vx[n] = rand() % 30 - 15;
                vy[n] = rand() % 30 - 15;
                vx[n] /= 10;
                vy[n] /= 10;
                ax[n] = 0;
                ay[n] = aayy;
                n += 1;
                //putpixel(zaayande, i * PIXEL_SIZE, j * PIXEL_SIZE, PIXEL_SIZE, BORDER_THIC, 101, 208, 255, 100);
            }
        }

        if(selection % ALI_SELECTIONS_N == ALI_SELECTION_LOAD_GAME)
        {
            for(int j = 16; j < 21; j++)
            {
                r = 255;
                g = 148;
                b = 103;
                px[n] = i;
                py[n] = j;
                pr[n] = 255;
                pg[n] = 148;
                pb[n] = 103;
                pa[n] = 255;
                vx[n] = (SCREEN_WIDTH / PIXEL_SIZE / 2 - 33);
                vy[n] = (SCREEN_HEIGHT / PIXEL_SIZE / 2 - 18);

                vx[n] /= 100;
                vy[n] /= 100;
                ax[n] = 0;
                ay[n] = 0;
                n += 1;
                //putpixel(zaayande, i * PIXEL_SIZE, j * PIXEL_SIZE, PIXEL_SIZE, 2, 255, 148, 103, 255);
            }
        }
        else
        {
            for(int j = 16; j < 21; j++)
            {
                px[n] = i;
                py[n] = j;
                pr[n] = 255;
                pg[n] = 183;
                pb[n] = 103;
                pa[n] = 255;
                vx[n] = rand() % 30 - 15;
                vy[n] = rand() % 30 - 15;
                vx[n] /= 10;
                vy[n] /= 10;
                ax[n] = 0;
                ay[n] = aayy;
                n += 1;
                //putpixel(zaayande, i * PIXEL_SIZE, j * PIXEL_SIZE, PIXEL_SIZE, BORDER_THIC, 255, 148, 103, 100);
            }

        }

        if(selection % ALI_SELECTIONS_N == ALI_SELECTION_ABOUT_US)
        {
            for(int j = 22; j < 27; j++)
            {
                r = 69;
                g = 255;
                b = 197;
                px[n] = i;
                py[n] = j;
                pr[n] = 69;
                pg[n] = 255;
                pb[n] = 197;
                pa[n] = 255;
                vx[n] = (SCREEN_WIDTH / PIXEL_SIZE / 2 - 33);
                vy[n] = (SCREEN_HEIGHT / PIXEL_SIZE / 2 - 24);

                vx[n] /= 100;
                vy[n] /= 100;
                ax[n] = 0;
                ay[n] = 0;
                n += 1;
                //putpixel(zaayande, i * PIXEL_SIZE, j * PIXEL_SIZE, PIXEL_SIZE, 2, 69, 255, 197, 255);
            }
        }
        else
        {
            for(int j = 22; j < 27; j++)
            {
                px[n] = i;
                py[n] = j;
                pr[n] = 69;
                pg[n] = 255;
                pb[n] = 197;
                pa[n] = 255;
                vx[n] = rand() % 30 - 15;
                vy[n] = rand() % 30 - 15;
                vx[n] /= 10;
                vy[n] /= 10;
                ax[n] = 0;
                ay[n] = aayy;
                n += 1;
                //putpixel(zaayande, i * PIXEL_SIZE, j * PIXEL_SIZE, PIXEL_SIZE, BORDER_THIC, 69, 255, 197, 100);
            }
        }

        if(selection % ALI_SELECTIONS_N == ALI_SELECTION_EXIT)
        {
            for(int j = 28; j < 33; j++)
            {
                r = 183;
                g = 255;
                b = 75;

                px[n] = i;
                py[n] = j;
                pr[n] = 183;
                pg[n] = 255;
                pb[n] = 75;
                pa[n] = 255;
                vx[n] = (SCREEN_WIDTH / PIXEL_SIZE / 2 - 33);
                vy[n] = (SCREEN_HEIGHT / PIXEL_SIZE / 2 - 30);

                vx[n] /= 100;
                vy[n] /= 100;


                ax[n] = 0;
                ay[n] = 0;
                n += 1;
                //putpixel(zaayande, i * PIXEL_SIZE, j * PIXEL_SIZE, PIXEL_SIZE, 2, 183, 255, 75, 255);
            }
        }
        else
        {
            for(int j = 28; j < 33; j++)
            {
                px[n] = i;
                py[n] = j;
                pr[n] = 183;
                pg[n] = 255;
                pb[n] = 75;
                pa[n] = 255;
                vx[n] = rand() % 30 - 15;
                vy[n] = rand() % 30 - 15;

                vx[n] /= 10;
                vy[n] /= 10;


                ax[n] = 0;
                ay[n] = aayy;
                n += 1;
                //putpixel(zaayande, i * PIXEL_SIZE, j * PIXEL_SIZE, PIXEL_SIZE, BORDER_THIC, 183, 255, 75, 100);
            }
        }
    }

    int fulag = 0;
    float zaribetlaaf = -0.4;

    while(fulag <= 100)
    {
        if(fulag == 100)
        {
            for(int i = 0; i < n; i++)
            {
                if(r == pr[i])
                {
                    vx[i] = 0;
                    vy[i] = 0;
                }
            }
        }
        fulag += 1;
        SDL_SetRenderDrawColor(zaayande, 0x00, 0x25, 0x25, 0x00);
        SDL_RenderClear(zaayande);


        for(int i = 0; i < n; i += 1)
        {            putpixel(zaayande, px[i] * PIXEL_SIZE, py[i] * PIXEL_SIZE, PIXEL_SIZE, BORDER_THIC, pr[i], pg[i], pb[i], 255 / sqrt(sqrt(fulag)));
            px[i] += vx[i];
            py[i] += vy[i];
            vx[i] += ax[i];
            vy[i] += ay[i];
            if(px[i] > SCREEN_WIDTH / PIXEL_SIZE)
            {
                px[i] = SCREEN_WIDTH / PIXEL_SIZE - 1;
                vx[i] = vx[i] * -1;
            }
            if(py[i] > SCREEN_HEIGHT / PIXEL_SIZE)
            {
                py[i] = SCREEN_HEIGHT / PIXEL_SIZE - 1;
                vy[i] = vy[i] * zaribetlaaf;
            }
            if(px[i] < 0)
            {
                px[i] = 0;
                vx[i] *= -1;
            }
            if(py[i] < 0)
            {
                py[i] = 0;
                vy[i] *= zaribetlaaf;
            }
        }
        //putpixel(zaayande, rand() % SCREEN_WIDTH /*i * PIXEL_SIZE*/, rand() % SCREEN_HEIGHT /*j * PIXEL_SIZE*/, PIXEL_SIZE, BORDER_THIC, r, g, b, 255);
        SDL_RenderPresent(zaayande);
        SDL_Delay(1000 / FPS);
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

int main (int argc, char **argv) // maaaaaaaaaaaaaaaaaaaaaaaaaaaaainnnnnnnnnnnnnnnnnnnn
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
    struct shahr shahrhaa[100];



    //struct sarbaaz sarbaazhaa[1000];


    for(int i = 0; i < 8; i++)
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
        printf("r: %d - g: %d - b: %d\n", jahaan[i].r, jahaan[i].g, jahaan[i].b);
        int sh;
        if(jahaan[i].id == 0)
            sh = 10;
        else if(jahaan[i].id == 1)
            sh = 10;
        else
            sh = 3;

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

    int mabda_x = 0;
    int mabda_y = 0;
    int maqsad_x = 0;
    int maqsad_y = 0;

    int maqsad_id = -1;










    //naqshekesh(zaayande, jahaan, keshvar_n, mapp);


    int game_state = ALI_GAME_PLAY;
    int menu_selection = ALI_SELECTION_NEW_GAME;
    long long t = 0;
    long long first_t = -1;

    while(t > -1)  // <----  main loop
    {
        SDL_SetRenderDrawColor(zaayande, 0x00, 0x15, 0x15, 0x00);
        SDL_RenderClear(zaayande);

        if(game_state == ALI_WELCOME){}
        else if(game_state == ALI_LOGIN){}
        else if(game_state == ALI_MAIN_MENU)
        {
            if(menu_selection <= 0)
            {
                menu_selection += ALI_SELECTIONS_N;
            }
            if(first_t == -1)
            {
                for(int i = 10; i < 55; i++)
                {
                    if(menu_selection % ALI_SELECTIONS_N == ALI_SELECTION_NEW_GAME)
                    {
                        for(int j = 10; j < 15; j++)
                        {
                            putpixel(zaayande, i * PIXEL_SIZE, j * PIXEL_SIZE, PIXEL_SIZE, 2, 101, 208, 255, 255);
                        }
                    }
                    else
                    {
                        for(int j = 10; j < 15; j++)
                        {
                            putpixel(zaayande, i * PIXEL_SIZE, j * PIXEL_SIZE, PIXEL_SIZE, BORDER_THIC, 101, 208, 255, 100);
                        }
                    }
                    stringRGBA(zaayande, 28 * PIXEL_SIZE, 12 * PIXEL_SIZE, "NEW GAME", 255, 255, 255, 255);

                    if(menu_selection % ALI_SELECTIONS_N == ALI_SELECTION_LOAD_GAME)
                    {
                        for(int j = 16; j < 21; j++)
                        {
                            putpixel(zaayande, i * PIXEL_SIZE, j * PIXEL_SIZE, PIXEL_SIZE, 2, 255, 148, 103, 255);
                        }
                    }
                    else
                    {
                        for(int j = 16; j < 21; j++)
                        {
                            putpixel(zaayande, i * PIXEL_SIZE, j * PIXEL_SIZE, PIXEL_SIZE, BORDER_THIC, 255, 148, 103, 100);
                        }

                    }
                    stringRGBA(zaayande, 28 * PIXEL_SIZE, 18 * PIXEL_SIZE, "LOAD GAME", 250, 250, 250, 255);

                    if(menu_selection % ALI_SELECTIONS_N == ALI_SELECTION_ABOUT_US)
                    {
                        for(int j = 22; j < 27; j++)
                        {
                            putpixel(zaayande, i * PIXEL_SIZE, j * PIXEL_SIZE, PIXEL_SIZE, 2, 69, 255, 197, 255);
                        }
                    }
                    else
                    {
                        for(int j = 22; j < 27; j++)
                        {
                            putpixel(zaayande, i * PIXEL_SIZE, j * PIXEL_SIZE, PIXEL_SIZE, BORDER_THIC, 69, 255, 197, 100);
                        }
                    }
                    stringRGBA(zaayande, 26 * PIXEL_SIZE, 24 * PIXEL_SIZE, "ABOUT US(ME)", 250, 250, 250, 255);

                    if(menu_selection % ALI_SELECTIONS_N == ALI_SELECTION_EXIT)
                    {
                        for(int j = 28; j < 33; j++)
                        {
                            putpixel(zaayande, i * PIXEL_SIZE, j * PIXEL_SIZE, PIXEL_SIZE, 2, 183, 255, 75, 255);
                        }
                    }
                    else
                    {
                        for(int j = 28; j < 33; j++)
                        {
                            putpixel(zaayande, i * PIXEL_SIZE, j * PIXEL_SIZE, PIXEL_SIZE, BORDER_THIC, 183, 255, 75, 100);
                        }
                    }
                    stringRGBA(zaayande, 31 * PIXEL_SIZE, 30 * PIXEL_SIZE, "EXIT", 250, 250, 250, 255);
                }
            }
            else
            {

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
                        menu_selection -= 1;
                    }
                    else if(event.key.keysym.scancode == SDL_SCANCODE_S)
                    {
                        menu_selection += 1;
                    }
                    else if(event.key.keysym.scancode == SDL_SCANCODE_A)
                    {
                        if(first_t == -1)
                        {
                            first_t = t;

                            if(menu_selection % ALI_SELECTIONS_N == ALI_SELECTION_NEW_GAME)
                            {
                                motalaashimenu(zaayande, menu_selection);
                                game_state = ALI_GAME_PLAY;
                            }
                            else if(menu_selection % ALI_SELECTION_LOAD_GAME){}
                            else if(menu_selection % ALI_SELECTION_NEW_GAME == ALI_SELECTION_ABOUT_US){}
                            else if(menu_selection % ALI_SELECTIONS_N == ALI_SELECTION_EXIT){}

                        }
                    }
                }

            }
        }
        else if(game_state == ALI_GAME_PLAY)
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
                                if(shahrhaa[i].keshvar_id == 1)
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
                    if(shahrhaa[i].sarbaaz_n < ALI_GAME_PLAY_MAX_SARBAAZ && shahrhaa[i].keshvar_id != 0)
                        shahrhaa[i].sarbaaz_n += ALI_GAME_PLAY_SARBAAZ_PER_SAANIYE;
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

            naqshekesh(zaayande, shahrhaa, shahrhaa_n, mapp);
            updatesarbaazhaa(shahrhaa, shahrhaa_n, jahaan, keshvarhaa_n);
            sarbaazkesh(zaayande, jahaan, keshvarhaa_n);
            if(maqsad_id != -1)
            {
                maqsadkesh(zaayande, maqsad_id, shahrhaa[maqsad_id].center_x, shahrhaa[maqsad_id].center_y);
            }
            if(jahaan[1].shahr_n == 0);
                //game_state = ALI_AFTER_LOOSE_MENU;
            int has_won = 1;
            for(int i = 2; i < keshvarhaa_n; i++)
            {
                if(jahaan[i].shahr_n != 0)
                {
                    has_won = 0;
                }
            }
            /*if(has_won == 1)
            {
                game_state = ALI_AFTER_WIN_MENU;
            }*/
        }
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
                        //sarbaazkhoonesaaz(mapp, &shahrhaa[1], mouse_x / PIXEL_SIZE, mouse_y / PIXEL_SIZE, 0, 50, 100);


                    }
                    else if(event.key.keysym.scancode == SDL_SCANCODE_S)
                    {
                        int mouse_x = SCREEN_WIDTH / 2;
                        int mouse_y = SCREEN_HEIGHT / 2;
                        SDL_PumpEvents();
                        SDL_GetMouseState(&mouse_x, &mouse_y);
                        //sarbaazkhoonesaaz(zaayande, mapp, 2, normalize(mouse_x, PIXEL_SIZE), normalize(mouse_y, PIXEL_SIZE), 0, 90, 80, 0, 0, 0, 255);
                    }
                    else if(event.key.keysym.scancode == SDL_SCANCODE_D)
                    {
                        int mouse_x = SCREEN_WIDTH / 2;
                        int mouse_y = SCREEN_HEIGHT / 2;
                        SDL_PumpEvents();
                        SDL_GetMouseState(&mouse_x, &mouse_y);
                        //sarbaazkhoonesaaz(zaayande, mapp, 2, normalize(mouse_x, PIXEL_SIZE), normalize(mouse_y, PIXEL_SIZE), 0, 90, 80, 0, 200, 200, 255);
                    }
                    else if(event.key.keysym.scancode == SDL_SCANCODE_A)
                    {
                        int mouse_x = SCREEN_WIDTH / 2;
                        int mouse_y = SCREEN_HEIGHT / 2;
                        SDL_PumpEvents();
                        SDL_GetMouseState(&mouse_x, &mouse_y);
                        //sarbaazkhoonesaaz(zaayande, mapp, 2, normalize(mouse_x, PIXEL_SIZE), normalize(mouse_y, PIXEL_SIZE), 0, 90, 80, 30, 50, 250, 255);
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
            naqshekesh(zaayande, shahrhaa, shahrhaa_n, mapp);


        }
        SDL_RenderPresent(zaayande);
        SDL_Delay(1000 / FPS);
        t++;
    }
    SDL_DestroyWindow(panjare);


    return 0;
}
