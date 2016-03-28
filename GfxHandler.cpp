#include "GfxHandler.h"


GfxHandler::GfxHandler(VideoHW* vHW)
{
  NrOfShapes = 0;
  NrOfBitmaps = 0;
  NrOfColors = 1;
  NrOfFonts = 0;
  
  Color[0] = 0;
  
  HW = vHW;
}

SpriteShape* GfxHandler::AddSpriteShape(char* filename)
{
  SpriteShape *aShape = new SpriteShape(filename, HW);
  
  myShapes[NrOfShapes] = aShape;
  NrOfShapes++;
  
  //Now go through all sprite shape pixels and find out which colors are used and if they already exist in the handler.
  
  for(int Shape = 0; Shape < aShape->NrOfShapes; Shape++)
  {
    NormalizeColors(aShape->SD[Shape], 1024, aShape->Color, true);
  }
  
  for(int i = 0; i < 255; i++)
  {
    aShape->Color[i] = Color[i];
  }
  
  return aShape;
}

Bitmap* GfxHandler::AddBitmap(char* filename, bool UseTransparancy)
{
  Bitmap *aBitmap = new Bitmap(filename, HW);
  
  myBitmaps[NrOfBitmaps] = aBitmap;
  NrOfBitmaps++;
  
  //Now go through all bitmap pixels and find out which colors are used and if they already exist in the handler.
  
  NormalizeColors(aBitmap->BitmapData, aBitmap->Height * aBitmap->Width, aBitmap->Color, UseTransparancy);
  
  for(int i = 0; i < 255; i++)
  {
    aBitmap->Color[i] = Color[i];
  }
  
  return aBitmap;
}

Font* GfxHandler::AddFont(char* filename, int SizeX, int SizeY, char *UsedCharacters)
{
  Font *aFont = new Font(filename, HW, SizeX, SizeY, UsedCharacters);
  printf("Created font.\n");
  myFonts[NrOfFonts] = aFont;
  NrOfFonts++;
  
  //Now go through all bitmap pixels and find out which colors are used and if they already exist in the handler.
  for(int i = 0; i < 256; i++)
  {
    if(aFont->FD[i])
    {
      NormalizeColors(aFont->FD[i], aFont->Size_X * aFont->Size_Y, aFont->Color, true);
    }
  }
  
  for(int i = 0; i < 255; i++)
  {
    aFont->Color[i] = Color[i];
  }
  
  return aFont;
}

void GfxHandler::NormalizeColors(unsigned char* Pixels, int NrOfPixels, unsigned int* Colors, bool UseTransparancy)
{
  bool ColorUpdated;

  for(int i = 0; i < NrOfPixels; i++)
  {
  	if((Pixels[i] != 0) || (UseTransparancy == false))
  	{
  		ColorUpdated = false;
  		unsigned int color = Colors[Pixels[i]];
	
  		for(int j = 1; j < NrOfColors; j++)
  		{
  			if(color == Color[j])
  			{
  				Pixels[i] = j;
  				ColorUpdated = true;
  				break;
  			}
  		}
	
  		if(!ColorUpdated)
  		{
  			if(NrOfColors < 255)
  			{
  				Color[NrOfColors] = color;
  				Pixels[i] = NrOfColors;
  				NrOfColors++;
  			}
  			else
  			{
  				printf("Out of colors!");
  			}
  		}
  	}
  }

  //printf("Colors used:%d\n", NrOfColors);
}

void GfxHandler::UploadColor(void)
{
#ifdef JEATII
  HW->write_data(0x80000, (unsigned char*)Color, 1024, 0);
#else
  HW->write_data(0x82000, (unsigned char*)Color, 1024, 0);
#endif

}

void GfxHandler::UploadDimmedColor(unsigned char Value)
{
	unsigned char DC[1024];
	for(int i = 0; i <= 1023; i++)
	{
		DC[i] = (unsigned char)((((unsigned int)(((unsigned char*)Color)[i])) * (unsigned int)Value) / 256);
	}
#ifdef JEATII
	HW->write_data(0x80000, DC, 1024, 0);
#else
	HW->write_data(0x82000, DC, 1024, 0);
#endif
}

unsigned char GfxHandler::AddColor(unsigned char R, unsigned char G, unsigned char B)
{
	unsigned int color = R;
	color = (color << 8) | G;
	color = (color << 8) | B;

	printf("Color: %08X\n", color);

	for(int j = 1; j < NrOfColors; j++)
	{
	  if(color == Color[j])
	  {
	    return j;
	  }
	}

	Color[NrOfColors] = color;
	NrOfColors++;
	return NrOfColors - 1;
}

GfxHandler::~GfxHandler(void)
{
  for(int i = 0; i < NrOfShapes; i++) delete myShapes[i];
  for(int i = 0; i < NrOfBitmaps; i++) delete myBitmaps[i];
}
  
