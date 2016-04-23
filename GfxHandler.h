#ifndef GFXHANDLER
#define GFXHANDLER

#include <stdio.h>

#include "VideoHW.h"
#include "Bitmap.h"
#include "Sprite.h"
#include "FontHandler.h"


class GfxHandler
{
public:
  Bitmap *myBitmaps[1024];
  SpriteShape *myShapes[1024];
  Font *myFonts[1024];
  
  VideoHW* HW;
  
  int NrOfShapes;
  int NrOfBitmaps;
  int NrOfFonts;
  
  unsigned int Color[256];
  
  int NrOfColors;
  
  SpriteShape* AddSpriteShape(char* filename);
  Bitmap* AddBitmap(char* filename, bool UseTransparancy);
  Font* AddFont(char* filename, int SizeX, int SizeY, char *UsedCharacters);
  
  void NormalizeColors(unsigned char* Pixels, int NrOfPixels, unsigned int* Colors, bool UseTransparancy);
  
  void UploadColor(void);
  void UploadDimmedColor(unsigned char Value);
  
  unsigned char AddColor(unsigned char R, unsigned char G, unsigned char B);

  GfxHandler(VideoHW* vHW);
  ~GfxHandler(void);
};

#endif
