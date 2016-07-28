#ifndef VIDEOHW
#define VIDEOHW

#define JEATII

#include <stdio.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/spi/spidev.h>
#include <stdint.h>
#include "Sound.h"

#ifdef JEATII
const unsigned int BitmapHWAdress[3] = {0x60000,0x40000,0x20000};
#else
const unsigned int BitmapHWAdress[3] = {0x60000,0x40000,0x20000};
#endif

typedef struct Pos_
{
	int X;
	int Y;
}Pos;

class VideoHW
{
public:
  
  int SPIDescriptor;
  unsigned char* spiBufTx;// [130000];
  unsigned char* spiBufRx;// [130000];
  
  unsigned char* SplitBuf; //[4096];
  
  SoundHandler *SH;

  bool BufferSpriteData;

#ifdef JEATII
  unsigned char* SpriteDataBuffer;//[8 * 256];
#else
  unsigned char* SpriteDataBuffer;//[16 * 27];
#endif

  unsigned char write_data(int Adr, unsigned char* Data, int length, int wrap);
  unsigned char w_data(int Adr, unsigned char* Data, int length, int wrap);
  void setSprite(int SpriteNr, int X, int Y, int Shape, int Visible, int Layer);
  void setSpriteWindow(int SpriteNr, unsigned int X, unsigned int Y, unsigned int x, unsigned int y);
  void setBitmapXYOffset(int Bitmap, int x, int y);
  void setBGColor(unsigned char c);
  void BitmapEnable(unsigned char Bitmap);
  void SetBitmapWindow(int bitmap, unsigned int X, unsigned int Y, unsigned int x, unsigned int y);
  
  void WriteSoundData(int bytes);
  void SetSoundHandler(SoundHandler *Sh);
  void UpdateSound(void);
  void Update();
  void WaitForVSync(void);
  unsigned char ReadPlayer(int player);
  unsigned char ReadButtons(void);

  void WriteToSpriteBuffer(unsigned char *Data, int Address, int NrOfBytes);

  VideoHW(void);
  VideoHW(int argc, char** argv);
  ~VideoHW(void);
};

#define C_UP 0x80
#define C_DOWN 0x40
#define C_LEFT 0x20
#define C_RIGHT 0x10
#define C_B1 0x08
#define C_B2 0x04
#define C_B3 0x02
#define C_B4 0x01

#endif
