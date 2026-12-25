#pragma once
#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// wav mp3 asset collection
struct WaveCollection 
{
    Wave *waves;
    unsigned int count;
};

struct ImageCollection
{
    Image *images;
    unsigned int count;
};

struct TextCollection 
{
    char *texts;
    unsigned int *lenghts;
    unsigned int count;
};

struct AssetCollection 
{
    struct WaveCollection* swaves;
    struct ImageCollection* simages;
};
struct AssetCollection* init_AssetCollection();
struct AssetCollection* add_AssetCollection(struct AssetCollection* ac,const char* path);
Wave* getWave_AssetCollection(struct AssetCollection* ac, unsigned int id);
Texture2D getTexture_AssetCollection(struct AssetCollection* ac,unsigned int id);
bool save_AssetCollection(const char* path,struct AssetCollection* ac);
struct AssetCollection* load_AssetCollection(const char* path);
void unload_AssetCollection(struct AssetCollection* ac);

// Structure pour regrouper plusieurs Wave


