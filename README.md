[github assetcollection](https://github.com/oblerion/AssetCollection)

# AssetCollection
lib to package asset in one file, work with raylib

## install
add src/AssetCollection.c , src/AssetCollection.h in your project

## example
```c 
#include "raylib.h"
#include "AssetCollection.h"
// init 
struct AssetCollection* ac = init_AssetCollection();
// add image, music
ac = add_AssetCollection(ac,"asset/music.mp3");
ac = add_AssetCollection(ac,"asset/image.png");
// save to file
save_AssetCollection("test.asset",ac);
// load from file
ac = load_AssetCollection("test.asset");
// get asset
Texture2D t = getTexture_AssetCollection(ac,0);
Wave* w = getWave_AssetCollection(ac,0);
// unload
unload_AssetCollection(ac);
```

make by magnus oblerion