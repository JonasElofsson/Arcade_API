#ifndef SPRITE
#define SPRITE

#include "VideoHW.h"

class SpriteShape
{
public:
  
  typedef struct BH
  {
    unsigned int FileSize;
    unsigned int Reserved;
    unsigned int FileOffsetToPixelArray;
    unsigned int DIBHeaderSize;
    unsigned int ImageWidth;
    unsigned int ImageHeight;
    unsigned int Planes_BitsPerPixel;
    unsigned int Compression;
    unsigned int ImageSize;
    unsigned int XPixelsPerMeter;
    unsigned int YPixelsPerMeter;
    unsigned int ColorsInColorTable;
    unsigned int ImportantColorCount;
    unsigned int RedBitmask;
    unsigned int GreenBitmask;
    unsigned int BlueBitmask;
    unsigned int AlphaBitmask;
    unsigned int ColorSpaceType;
    unsigned int ColorSpaceEndpoints;
    unsigned int GammaRed;
    unsigned int GammaGreen;
    unsigned int GammaBlue;
    unsigned int Intent;
    unsigned int ICCProfileData;
    unsigned int ICCProfileSize;
    unsigned int _Reserved;
  }BMP_Header;
  
  VideoHW *HW;
  
  BMP_Header BMP_H;
  
  unsigned int Color[256];  
  
  int NrOfShapes;
  unsigned char *SD[1024];
  
  SpriteShape(char* filename, VideoHW* vHW);
  ~SpriteShape();
  
  void UploadShape(int myShapeNr, int HWShapeNr);
  void Rotate(int Rot);
  
  void UploadColor(void);
  
};




#endif
