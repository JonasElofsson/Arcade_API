#ifndef VIDEOHW
#define VIDEOHW

#include <stdio.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/spi/spidev.h>
#include <stdint.h>
#include "Sound.h"

const unsigned int BitmapHWAdress[3] = {0x60000,0x40000,0x20000};

class VideoHW
{
public:
  
  int SPIDescriptor;
  unsigned char spiBufTx [130000];
  unsigned char spiBufRx [130000];
  
  unsigned char SplitBuf[4096];
  
  SoundHandler *SH;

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
  VideoHW(void);
  ~VideoHW(void);
};

#endif
