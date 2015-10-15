#include "Sprite.h"
#include <stdio.h>
#include <stdlib.h>
#include <cstring>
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
    printf("Planes   :    %d\n", BMP_H.Planes_BitsPerPixel & 0x0000FFFF);
    printf("Bits p px:    %d\n", BMP_H.Planes_BitsPerPixel >> 16);
    printf("HeaderSz :    %d\n", BMP_H.DIBHeaderSize);
    fflush(stdout);
    //Now read the color table 
    fseek(file, BMP_H.DIBHeaderSize + 14, SEEK_SET);
    
    fread((void*)&Color, sizeof(unsigned int), 256, file);
    
    NrOfShapes = BMP_H.ImageHeight / 32;
    
    printf("Reading %d shapes ", NrOfShapes);fflush(stdout);
    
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
    }
    fclose(file);
}

void SpriteShape::UploadShape(int myShapeNr, int HWShapeNr)
{
  HW->write_data(1024 * HWShapeNr, SD[myShapeNr], 1024, 0);
}

void SpriteShape::UploadColor(void)
{
  HW->write_data(0x82000, (unsigned char*)Color, 1024, 0);
}

void SpriteShape::Rotate(int Rot)
{
	unsigned char FlipData[1024];
	unsigned char *SpriteData;


	for(int s = 0; s < NrOfShapes; s++)
	{
		SpriteData = SD[s];
		for(int i = 0; i < 1024; i++)
		{
			FlipData[i] = SpriteData[i];
		}

		for(int a = 0; a < 32; a++)
		{
			for(int b = 0; b < 32; b++)
			{
				int newpos = (31 - a) + (32 * b);
				int oldpos = b + (a * 32);
				//printf("n: %d o: %d\n", newpos, oldpos);
				SpriteData[newpos] = FlipData[oldpos];
			}
		}
	}
}


SpriteShape::~SpriteShape()
{
  for(int i = 0; i < NrOfShapes; i++)
  {
    free((void*)SD[i]);
  }
}
