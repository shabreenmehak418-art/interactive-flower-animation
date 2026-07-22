#include "raylib.h"
#include <math.h>

#define WIDTH 900
#define HEIGHT 600

#define PETALS 12


float bloom = 1.0f;
float time = 0;

bool flying = false;
bool closing = false;


typedef struct
{
    Vector2 pos;
    Vector2 speed;
    float size;
} Petal;


Petal petals[PETALS];



void ResetPetals(Vector2 center)
{
    for(int i=0;i<PETALS;i++)
    {
        float angle = i * 30;

        petals[i].pos = center;

        petals[i].speed.x = cos(angle*DEG2RAD) * 2;
        petals[i].speed.y = sin(angle*DEG2RAD) * 2 - 3;

        petals[i].size = 18;
    }
}




void DrawFlower(Vector2 pos)
{

    float sway = sin(time*2)*5;


    // stem
    DrawLineEx(
        pos,
        (Vector2){
            pos.x+sway,
            pos.y+250
        },
        8,
        DARKGREEN
    );


    // leaves

    DrawEllipse(
        pos.x-40,
        pos.y+130,
        45,
        18,
        GREEN
    );


    DrawEllipse(
        pos.x+40,
        pos.y+170,
        45,
        18,
        GREEN
    );



    Vector2 center =
    {
        pos.x+sway,
        pos.y
    };



    if(!flying)
    {

        for(int i=0;i<PETALS;i++)
        {

            float angle=i*30;

            float radius=bloom*90;


            Vector2 p =
            {
                center.x+
                cos(angle*DEG2RAD)*radius,

                center.y+
                sin(angle*DEG2RAD)*radius
            };


            DrawCircle(
                p.x,
                p.y,
                18*bloom,
                PINK
            );


            DrawLineEx(
                center,
                p,
                18*bloom,
                PINK
            );

        }


        DrawCircle(
            center.x,
            center.y,
            25,
            YELLOW
        );

    }

}



int main()
{

    InitWindow(
        WIDTH,
        HEIGHT,
        "Flower Animation Raylib"
    );


    SetTargetFPS(60);



    Vector2 flower =
    {
        WIDTH/2,
        220
    };


    ResetPetals(flower);



    while(!WindowShouldClose())
    {


        time += GetFrameTime();



        // SPACE : petals fly away

        if(IsKeyPressed(KEY_SPACE))
        {
            flying=true;
            ResetPetals(flower);
        }



        // C : close flower

        if(IsKeyPressed(KEY_C))
        {
            closing=true;
        }



        // B : bloom again

        if(IsKeyPressed(KEY_B))
        {
            closing=false;
            flying=false;
            bloom=0;
        }




        // closing animation

        if(closing && bloom>0)
        {
            bloom-=0.8*GetFrameTime();
        }



        // opening animation

        if(!closing && !flying && bloom<1)
        {
            bloom+=0.5*GetFrameTime();
        }



        // flying petals

        if(flying)
        {

            for(int i=0;i<PETALS;i++)
            {

                petals[i].pos.x += petals[i].speed.x;

                petals[i].pos.y += petals[i].speed.y;


                petals[i].speed.y +=0.05;


                DrawCircle(
                    petals[i].pos.x,
                    petals[i].pos.y,
                    petals[i].size,
                    PINK
                );

            }

        }



        BeginDrawing();


        ClearBackground(SKYBLUE);



        // sun

        DrawCircle(
            100,
            100,
            50,
            YELLOW
        );



        // grass

        DrawRectangle(
            0,
            450,
            WIDTH,
            150,
            LIME
        );



        DrawFlower(flower);



        DrawText(
            "SPACE = petals fly     C = close     B = bloom",
            20,
            20,
            20,
            DARKGREEN
        );



        EndDrawing();

    }



    CloseWindow();


    return 0;
}