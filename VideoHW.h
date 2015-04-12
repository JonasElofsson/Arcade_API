#ifndef VIDEOHW
#define VIDEOHW

#include <stdio.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/spi/spidev.h>
#include <stdint.h>


class VideoHW
{
public:
  
  int SPIDescriptor;
  unsigned char spiBufTx [130000];
  unsigned char spiBufRx [130000];
  
  unsigned char SplitBuf[4096];
  
  unsigned char write_data(int Adr, unsigned char* Data, int length, int wrap);
  unsigned char w_data(int Adr, unsigned char* Data, int length, int wrap);
  void setSprite(int SpriteNr, int X, int Y, int Shape, int Visible, int Layer);
  void setBitmapXYOffset(int Bitmap, int x, int y);
  void setBGColor(unsigned char c);
  void BitmapEnable(unsigned char Bitmap);
  
  void Update();
  void WaitForVSync(void);
  VideoHW(void);
  ~VideoHW(void);
};

#endif