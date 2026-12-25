#include "AssetCollection.h"
#include <stdio.h>

struct WaveCollection* init_WaveCollection();
struct WaveCollection* add_WaveCollection(struct WaveCollection* pwc, const char* file);
bool save_WaveCollection(FILE* fic, const struct WaveCollection *collection);
struct WaveCollection* load_WaveCollection(FILE* fic,unsigned int count);
void unload_WaveCollection(struct WaveCollection *collection);

struct ImageCollection* init_ImageCollection();
struct ImageCollection* add_ImageCollection(struct ImageCollection* pic, const char* file);
bool save_ImageCollection(FILE* fic, const struct ImageCollection* pic);
struct ImageCollection* load_ImageCollection(FILE* fic,unsigned int count);
void unload_ImageCollection(struct ImageCollection* pic);

struct TextCollection* init_TextCollection();
void unload_TextCollection(struct TextCollection* tc);

// ---
// initialisation de la collection de musique
// ---
struct WaveCollection* init_WaveCollection()
{
    struct WaveCollection* wc = NULL;
    wc = (struct WaveCollection*)RL_MALLOC(sizeof(struct WaveCollection));
    /* allocation failure */
    if(wc!=NULL)
    {
        wc->waves = NULL;
        wc->count = 0;
    }
    return wc;
}
// ---
// ajout d'une musique dans la collection de musique
// ---
struct WaveCollection* add_WaveCollection(struct WaveCollection* pwc, const char* file)
{
    if (pwc == NULL)
    {
        pwc = init_WaveCollection();
        if (pwc == NULL)
            return NULL;
    }

    Wave* new_waves = (Wave*)RL_REALLOC(pwc->waves,
                                        (pwc->count + 1) * sizeof(Wave));
    if (new_waves == NULL)
        return pwc;                          /* or handle failure as preferred */
    
    pwc->waves = new_waves;
    pwc->waves[pwc->count] = LoadWave(file);
    pwc->count++;

    return pwc;
}

struct header_wave
{
    unsigned int frameCount;
    unsigned int sampleRate;
    unsigned int sampleSize;
    unsigned int channels;
    unsigned int dataSize;
};
// ---
// Écriture d’une collection de Wave dans un fichier binaire
// ---
bool save_WaveCollection(FILE* fic, const struct WaveCollection *collection)
{
    if (fic == NULL || collection == NULL || collection->count == 0)
        return false;

    // 2. Écrire chaque Wave
    for (unsigned int i = 0; i < collection->count; i++) {
        const Wave *w = &collection->waves[i];

        struct header_wave hw = {
            (unsigned int)w->frameCount,
            (unsigned int)w->sampleRate,
            (unsigned int)w->sampleSize,
            (unsigned int)w->channels,
            (unsigned int)(w->frameCount * w->channels * (w->sampleSize / 8))
        };
        int comp_size;
        unsigned char* cd = CompressData(w->data,w->frameCount * w->channels * (w->sampleSize / 8),&comp_size);
        hw.dataSize = (unsigned int)comp_size;
        if(fwrite(&hw, sizeof(struct header_wave),1,fic) !=1)
        {
            return false;
        }

        // Données brutes
        if (hw.dataSize > 0 && w->data != NULL) 
        {

            //DecompressData();
            if( fwrite(cd,comp_size,1,fic) != comp_size)
            //if (fwrite(w->data, 1, hw.dataSize, fic) != hw.dataSize) 
            {
                return false;
            }
            RL_FREE(cd);
        }
    }

   // fclose(file);
    return true;
}

// ---
// Lecture d’une collection de Wave depuis un fichier binaire
// ---
struct WaveCollection* load_WaveCollection(FILE* fic,unsigned int count)
{
    if (fic == NULL)
        return NULL;

    // Allouer le tableau de Wave
    struct WaveCollection *collection = init_WaveCollection();
    collection->waves = (Wave *)RL_CALLOC(count, sizeof(Wave));
    if (collection->waves == NULL) {
        return NULL;
    }

    // 2. Lire chaque Wave
    for (unsigned int i = 0; i < count; i++) {
        struct header_wave hw = {0};
        //unsigned int frameCount = 0, sampleRate = 0, sampleSize = 0, channels = 0, dataSize = 0;


        if (fread(&hw, sizeof(struct header_wave), 1, fic)!=1)
        {
            // Libérer ce qui a déjà été alloué
            for (unsigned int j = 0; j < i; j++) {
                if (collection->waves[j].data) RL_FREE(collection->waves[j].data);
            }
            RL_FREE(collection->waves);
            collection->waves = NULL;
            //fclose(fic);
            return NULL;
        }

        collection->waves[i].frameCount = hw.frameCount;
        collection->waves[i].sampleRate = hw.sampleRate;
        collection->waves[i].sampleSize = hw.sampleSize;
        collection->waves[i].channels   = hw.channels;
        collection->waves[i].data       = NULL;

        if (hw.dataSize > 0) {
            collection->waves[i].data = RL_MALLOC(hw.dataSize);
            if (collection->waves[i].data == NULL ||
                fread(collection->waves[i].data, hw.dataSize,1, fic) != hw.dataSize) {
                // Nettoyage en cas d’échec
                for (unsigned int j = 0; j <= i; j++) {
                    if (collection->waves[j].data) RL_FREE(collection->waves[j].data);
                }
                RL_FREE(collection->waves);
                collection->waves = NULL;
                //fclose(fic);
                return NULL;
            }
            int size;
            unsigned char* dd = DecompressData(collection->waves[i].data,hw.dataSize,&size);
            RL_FREE(collection->waves[i].data);
            //collection->waves[i].data = RL_MALLOC(size);
            collection->waves[i].data = dd;
        }
    
    
    }

    //collection->waves = waves;
    collection->count = count;
    return collection;
}

// ---
// Libération de la mémoire d’une collection
// ---
void unload_WaveCollection(struct WaveCollection *collection)
{
    if (collection == NULL) return;

    if (collection->waves != NULL) {
        for (unsigned int i = 0; i < collection->count; i++) {
            if (collection->waves[i].data != NULL) {
                RL_FREE(collection->waves[i].data);
            }
        }
        RL_FREE(collection->waves);
        RL_FREE(collection);
        collection = NULL;
    }
}

// ---
// initialisation de la collection d'image
// ---
struct ImageCollection* init_ImageCollection()
{
    struct ImageCollection* ic = (struct ImageCollection*)RL_MALLOC(sizeof(struct ImageCollection));
    if(ic != NULL)
    {
        ic->images = NULL;
        ic->count = 0;
    }
    return ic;
}

// ---
// ajout d'une image dans la collection d'image
// ---
struct ImageCollection* add_ImageCollection(struct ImageCollection* pic, const char* file)
{
    if(pic != NULL)
    {
        pic->images = (Image*)RL_REALLOC(pic->images,sizeof(Image)*pic->count+1);
        if(pic->images != NULL) 
        {
            pic->images[pic->count] = LoadImage(file);
            pic->count++;
        }
        return pic;
    }
    return NULL;
}

struct header_image{
    int width;
    int height;
    int mipmaps;
    int format;
    int data_lenght;
};

// ---
// Écriture d’une collection d'image dans un fichier binaire
// ---
bool save_ImageCollection(FILE* fic, const struct ImageCollection* pic)
{
    if(fic != NULL)
    {
        if(pic != NULL)
        {
            for(unsigned int i=0;i<pic->count;i++)
            {
                struct header_image hi = {0};
                Image img = pic->images[i];
                hi.width = img.width;
                hi.height = img.height;
                hi.mipmaps = img.mipmaps;
                hi.format = img.format;
                hi.data_lenght = GetPixelDataSize(img.width,img.height,img.format);
                
                int compsize;
                unsigned char* compdata = CompressData(img.data,hi.data_lenght,&compsize);
                hi.data_lenght = compsize;

                fwrite(&hi,sizeof(struct header_image),1,fic);
                
                fwrite(compdata,compsize,1,fic);
                RL_FREE(compdata);
            }
            return true;
        }
    }
    return false;
}

// ---
// Lecture d’une collection d'image depuis un fichier binaire
// ---
struct ImageCollection* load_ImageCollection(FILE* fic,unsigned int count)
{
    struct ImageCollection* si = init_ImageCollection();
    if(si != NULL)
    {
        si->images = (Image*) RL_REALLOC(si->images,sizeof(Image)*count);
        si->count = count;

        for(unsigned int i=0;i<count;i++)
        {
            struct header_image hi = {0};
            Image img = {0};
            fread(&hi,sizeof(struct header_image),1,fic);

            img.width = hi.width;
            img.height = hi.height;
            img.mipmaps = hi.mipmaps;
            img.format = hi.format;

            unsigned char* readdata = (unsigned char*) RL_MALLOC(hi.data_lenght);
            fread(readdata,hi.data_lenght,1,fic);

            int decsize;
            unsigned char* decdata = (unsigned char*)DecompressData(readdata,hi.data_lenght,&decsize);
            img.data = (unsigned char*)RL_MALLOC(decsize);
            img.data = decdata;
            RL_FREE(readdata);

            si->images[i] = img;
        }
    }
    return si;
}

// ---
// Libération de la mémoire d’une collection
// ---
void unload_ImageCollection(struct ImageCollection* pic)
{
    if(pic != NULL)
    {
        for(unsigned int i=0;i<pic->count;i++)
        {
            UnloadImage(pic->images[i]);
        }
        if(pic->images != NULL) RL_FREE(pic->images);
        RL_FREE(pic);
        pic = NULL;
    }
    return;
}

struct header_text 
{
    unsigned int lenght;
};

struct TextCollection* init_TextCollection()
{
    struct TextCollection* tc = (struct TextCollection*)RL_MALLOC(sizeof(struct TextCollection));
    if(tc != NULL)
    {
        tc->count=0;
        tc->lenghts=NULL;
        tc->texts=NULL;
    }
    return tc;
}

void unload_TextCollection(struct TextCollection* tc)
{
    if(tc!=NULL)
    {
        RL_FREE(tc->texts);
        RL_FREE(tc->lenghts);
        RL_FREE(tc);
        tc = NULL;
    }

}

struct header_asset
{
    unsigned int nb_wav;
    unsigned int nb_img;
};

// ---
// initialisation de la collection d'asset
// ---
struct AssetCollection *init_AssetCollection()
{
    struct AssetCollection* ac = (struct AssetCollection*)RL_MALLOC(sizeof(struct AssetCollection));
    if(ac!=NULL)
    {
        ac->swaves = init_WaveCollection();
        ac->simages = init_ImageCollection();
    }
    return ac;
}

// ---
// ajout d'un asset dans la collection
// ---
struct AssetCollection *add_AssetCollection(struct AssetCollection *ac, const char *path)
{
    const char* ext = GetFileExtension(path);
    if(ac==NULL)
    {
        ac = init_AssetCollection();
    }
 
    if(TextIsEqual(ext,".wav") || TextIsEqual(ext,".mp3"))
    {
        ac->swaves = add_WaveCollection(ac->swaves,path);
        printf("\n[AssetCollection] : load music %s\n",path);
        return ac;
    }

    if(TextIsEqual(ext,".png") || TextIsEqual(ext,".jpeg"))
    {
        ac->simages = add_ImageCollection(ac->simages,path);
        printf("\n[AssetCollection] : load image %s\n",path);
        return ac;
    }
    
    return NULL;
}

// ---
// récupèration d'une musique
// ---
Wave* getWave_AssetCollection(struct AssetCollection* ac, unsigned int id)
{
    Wave* w = (Wave*)RL_MALLOC(sizeof(Wave));
    if(ac != NULL)
    {
        if(ac->swaves->count > id)
        *w = ac->swaves->waves[id];
    }
    return w;
}

// ---
// récupèration d'une image
// ---
Texture2D getTexture_AssetCollection(struct AssetCollection* ac,unsigned int id)
{
    Texture2D texture;
    if(id<ac->simages->count)
    {
        texture = LoadTextureFromImage(ac->simages->images[id]);
    }
    return texture;
}

// ---
// Écriture de la collection d'asset dans un fichier binaire
// ---
bool save_AssetCollection(const char* path,struct AssetCollection* ac)
{
    FILE* fic = fopen(path,"wb");
    if(fic != NULL && ac != NULL)
    {
        struct header_asset ha = {
            ac->swaves->count,
            ac->simages->count
        };

        if(fwrite(&ha,sizeof(struct header_asset),1,fic) != 1)
        {
            fclose(fic);
            return false;
        }
        save_WaveCollection(fic,ac->swaves);
        save_ImageCollection(fic,ac->simages);
        fclose(fic);
        return true;
    }
    return false;

}

// ---
// Lecture de la collection d'asset depuis un fichier binaire
// ---
struct AssetCollection* load_AssetCollection(const char* path)
{
    if(IsPathFile(path))
    {
        FILE* fic = fopen(path,"rb");
        if(fic != NULL)
        {
            struct AssetCollection* ac = init_AssetCollection();
            struct header_asset ha = {0};

            if(fread(&ha,sizeof(struct header_asset),1,fic) != 1)
            {
                fclose(fic);
                return NULL;
            }

            ac->swaves = load_WaveCollection(fic,ha.nb_wav);
            ac->simages = load_ImageCollection(fic,ha.nb_img);
            fclose(fic);
            return ac;

        }
    }
    return NULL;
}

// ---
// Libération de la mémoire
// ---
void unload_AssetCollection(struct AssetCollection* ac)
{
    if(ac != NULL)
    {
        unload_WaveCollection(ac->swaves);
        unload_ImageCollection(ac->simages);
        RL_FREE(ac);
        ac = NULL;
    }
    return;
}