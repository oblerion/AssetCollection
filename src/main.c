#include "raylib.h"
#include "AssetCollection.h"
int main(void)
{

    // Initialization
    //--------------------------------------------------------------------------------------
   // float fraq = GetMonitorWidth(0)/GetMonitorHeight(0);
    const int screenWidth = 1000; //GetMonitorWidth(0);
    const int screenHeight = 600;//GetMonitorHeight(0);
    InitWindow(screenWidth, screenHeight, "raylib [core] example - basic window");
    SetTargetFPS(60);   // Set our game to run at 60 frames-per-second

    struct AssetCollection* ac = init_AssetCollection();
    //ac = add_AssetCollection(ac,"asset/boop.mp3");
    //ac = add_AssetCollection(ac,"asset/wafb_fill_acoustic.mp3");
    //save_AssetCollection("test.asset",ac);
    // ac = load_AssetCollection("test.asset");
    // Wave* w = getWave_AssetCollection(ac,0);

    // printf("valid %d",IsWaveValid(*w));
    // printf("\n\n count : %u",ac->swaves->count);
    // printf("\n\n %u %u %u",w->frameCount,w->sampleRate,w->sampleSize);

    //struct ImageCollection* ic = init_ImageCollection();
    //ic = add_ImageCollection(ic,"asset/comand_ship.png");
    //ac = add_AssetCollection(ac,"asset/comand_ship.png");
    //printf("\n--- %u",ac->simages->count);
    //save_AssetCollection("test.asset",ac);
    ac = load_AssetCollection("test.asset");
    Texture2D t = getTexture_AssetCollection(ac,0);
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        //if(IsKeyDown(KEY_S))
       
        BeginDrawing();
        ClearBackground(BLUE);
        DrawTexture(t,23,23,WHITE);

        EndDrawing();
    }
   // unload_ImageCollection(ic);
    unload_AssetCollection(ac);
    UnloadTexture(t);
   // UnloadModel(model);
    CloseWindow();        // Close window and OpenGL
    return 0;
}

