#include "Sprite.h"
#include <stdio.h>
#include <stdlib.h>
#include "VideoHW.h"

SpriteShape::SpriteShape(char* fileName, VideoHW* vHW)
{
    HW = vHW;
  
    FILE *file;
    int SpriteCounter;
    
    file = fopen(fileName, "rb");
    
    unsigned short Signature;
    
    fread((void*)&Signature, 2, 1, file);
    
    fread((void*)&BMP_H, sizeof(BMP_Header), 1, file);
    
    printf("File     :    %s\n", fileName);
    printf("File size:    %d\n", BMP_H.FileSize);
    printf("Offset   :    %d\n", BMP_H.FileOffsetToPixelArray);
    printf("Width    :    %d\n", BMP_H.ImageWidth);
    printf("Height   :    %d\n", BMP_H.ImageHeight);
    printf("No of colors: %d\n", BMP_H.ColorsInColorTable);
    printf("Bits p px:    %d\n", BMP_H.Planes_BitsPerPixel & 0x0000FFFF);
    printf("Planes   :    %d\n", BMP_H.Planes_BitsPerPixel >> 16);
    
    //Now read the color table 
    fseek(file, BMP_H.DIBHeaderSize + 14, SEEK_SET);
    
    fread((void*)&Color, sizeof(unsigned int), 256, file);
    
    NrOfShapes = BMP_H.ImageHeight / 32;
    
    printf("Reading %d shapes ", NrOfShapes);
    
    fseek(file, BMP_H.FileOffsetToPixelArray, SEEK_SET);
    
    //The damn BMP is upside-down!
    
    for(SpriteCounter = NrOfShapes - 1; SpriteCounter >= 0; SpriteCounter--)
    {
      unsigned char uc;
      SD[SpriteCounter] = (unsigned char*)malloc(1024);
      fread((void*)SD[SpriteCounter], 1, 1024, file);
      //...so now we have to FLIP them!
      
      for(int r = 0; r < 16; r++)
      {
	for(int p = 0; p < 32; p++)
	{
	  uc = SD[SpriteCounter][(r * 32) + p];
	  SD[SpriteCounter][(r * 32) + p] = SD[SpriteCounter][((31 - r) * 32) + p];
	  SD[SpriteCounter][((31 - r) * 32) + p] = uc;
	}
      }
	
/*      for(int y = 0; y < 32; y++)
      {
	printf("\n");
	
	for(int x = 0; x < 32; x++)
	{
	  if(SD[SpriteCounter][x + (y*32)]) printf("*");
	  else printf(" ");
	}
      }
*/      
      
//      printf(".");
    }
               
//    printf(" done!\n");
    
    fclose(file);
}

void SpriteShape::UploadShape(int myShapeNr, int HWShapeNr)
{
  //printf("Writing 1024 bytes to 0x%06X\n", 1024*HWShapeNr);
  HW->write_data(1024 * HWShapeNr, SD[myShapeNr], 1024, 0);
}

void SpriteShape::UploadColor(void)
{
  HW->write_data(0x82000, (unsigned char*)Color, 1024, 0);
}

SpriteShape::~SpriteShape()
{
  for(int i = 0; i < NrOfShapes; i++)
  {
    free((void*)SD[i]);
  }
}