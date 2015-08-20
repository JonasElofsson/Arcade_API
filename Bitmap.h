#ifndef BITMAP
#define BITMAP

#include "VideoHW.h"

//const unsigned int BitmapHWAdress[3] = {0x60000,0x40000,0x20000};
  

class Bitmap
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
  
  VideoHW* HW;
  
  BMP_Header BMP_H;
  
  unsigned int Color[256];  
 
  unsigned int Width, Height;
  
  unsigned char *BitmapData;
  
  Bitmap(void);
  Bitmap(char* filename, VideoHW* vHW);
  Bitmap(int SizeX, int SizeY, VideoHW* vHW);
  ~Bitmap();
  
  void UploadBitmap(int BitMap_X, int BitMap_Y, int HWBitmap, int Dest_X, int Dest_Y, int Size_X, int Size_Y);
  void FillHWBitmap(int HWBitmap, int Dest_X, int Dest_Y, int Width, int Height, unsigned char Value);
  void Rotate(int Rot);
  void UploadColor(void);
  
  void DrawLine(int X, int Y, int x, int y, unsigned char Color);
  void PlotPixel(unsigned int X, unsigned int Y, unsigned char Color);
  unsigned char GetPixel(unsigned int X, unsigned int Y);

};

#endif
