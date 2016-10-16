
#include "VideoHW.h"
#include <stdlib.h>
#include <errno.h>
#include <cstring>
#include <wiringPi.h>

VideoHW::VideoHW(void)
{
  uint32_t mode = 0;
  
  spiBufTx = (unsigned char*)malloc(130000);
  spiBufRx = (unsigned char*)malloc(130000);
  SplitBuf = (unsigned char*)malloc(4096);

#ifdef JEATII
  SpriteDataBuffer = (unsigned char*)malloc(8 * 256);
#else
  SpriteDataBuffer = (unsigned char*)malloc(16 * 27);
#endif

  SPIDescriptor = open("/dev/spidev0.0", O_RDWR);
  
  int ret = ioctl(SPIDescriptor, SPI_IOC_WR_MODE, &mode);
  printf("ret:%d\n", ret);
  
  wiringPiSetupGpio();

  pinMode(2, INPUT);
  pinMode(3, INPUT);
  pinMode(14, INPUT);
  pinMode(15, INPUT);
  pinMode(4, INPUT);
  pinMode(17, INPUT);
  pinMode(18, INPUT);
  pinMode(27, INPUT);
  pinMode(22, INPUT);
  pinMode(23, INPUT);
  pinMode(24, INPUT);
  pinMode(25, INPUT);
  pinMode(5, INPUT);
  pinMode(6, INPUT);
  pinMode(12, INPUT);
  pinMode(13, INPUT);
  pinMode(19, INPUT);
  pinMode(16, INPUT);
  pinMode(26, INPUT);
  pinMode(20, INPUT);
  pinMode(21, INPUT);

  SH = (SoundHandler*)0;

#ifdef JEATII
  for(int i = 0; i < 8*256; i++)
#else
  for(int i = 0; i < 16*27; i++)
#endif
  {
		SpriteDataBuffer[i] = 0;
	}

 #ifdef JEATII
  for(int i = 0; i < 256; i++)
 #else   
  for(int i = 0; i < 27; i++)
#endif
  {
  	setSpriteWindow(i, 0, 0, 320, 240);
  	setSprite(i, 0, 0, 0, 0, 0);
  }

  BufferSpriteData = false;


}

VideoHW::~VideoHW(void)
{
  //close(SPIDescriptor);
}

void VideoHW::WriteToSpriteBuffer(unsigned char *Data, int Address, int NrOfBytes)
{
	for(int i = 0; i < NrOfBytes; i++)
	{
		SpriteDataBuffer[Address + i] = Data[i];
	}
}

unsigned char VideoHW::write_data(int Adr, unsigned char* Data, int length, int wrap)
{
  unsigned char byte_to_return;
  if(length < (4096 - 5))
  {
    return w_data(Adr, Data, length, wrap);
  }
  else
  {
    int WrapsPerBlock = (4096 - 5) / wrap;
    int MaximumBytesPerBlock = WrapsPerBlock * wrap;
    int CurrentAdr = Adr;
    int BytesSent = 0;
    
    while(BytesSent < length)
    {
      int LocalCount = 0;
      while((BytesSent < length) && (LocalCount < MaximumBytesPerBlock))
      {
        SplitBuf[LocalCount] = Data[BytesSent];
        LocalCount++;
        BytesSent++;
      }
      
      if(LocalCount > 0)
      {
        byte_to_return = w_data(CurrentAdr, SplitBuf, LocalCount, wrap);
        CurrentAdr += (512 * WrapsPerBlock);
      }
    }
  }
  return byte_to_return;
}

unsigned char VideoHW::w_data(int Adr, unsigned char* Data, int length, int wrap)
{
    int i, retVal;

    struct spi_ioc_transfer spi;
    //printf("Sending %d bytes...", length);
        
    spiBufTx [0] = Adr >> 16;
    spiBufTx [1] = Adr >> 8;
    spiBufTx [2] = Adr;
    spiBufTx [3] = wrap >> 8;
    spiBufTx [4] = wrap;
    
    for(i = 0; i < length; i++)
    {
      spiBufTx[5 + i] = Data[i];
    }

    memset (&spi, 0, sizeof(spi));

    spi.tx_buf = (unsigned long)spiBufTx;
    spi.rx_buf = (unsigned long)spiBufRx;
    spi.len = 5 + length;
    spi.delay_usecs = 0;
    spi.speed_hz = 20000000;
    spi.bits_per_word = 8;
    
    retVal = ioctl (SPIDescriptor, SPI_IOC_MESSAGE(1), &spi);
    
    if(retVal < 0)
      printf("Write to SPI Device failed! Error: %d Descr:%d Errno:%d\n", retVal, SPIDescriptor, errno);

    int SoundBytesLeft = spiBufRx[length];
    SoundBytesLeft *= 8;
    
    if((SoundBytesLeft < 1000) && SH)
    {
    	WriteSoundData(1000);
    	return spiBufRx[0] + (1500/8);
    }
    
    return spiBufRx[0];
}

void VideoHW::setSprite(int SpriteNr, int X, int Y, int Shape, int Visible, int Layer)
{
#ifdef JEATII
  int Oset = SpriteNr * 8;
  
  SpriteDataBuffer[Oset + 0] = X >> 1;
  SpriteDataBuffer[Oset + 1] = (X << 7) | ((Y >> 2) & 0x7F);
  SpriteDataBuffer[Oset + 2] &= 0x1F;
  SpriteDataBuffer[Oset + 2] |= (Y << 6) | ((Visible & 0x01) << 5);
  
  SpriteDataBuffer[Oset + 6] &= 0xF8;
  SpriteDataBuffer[Oset + 6] |= (Shape & 0x1C0) >> 6;

  SpriteDataBuffer[Oset + 7] = (Shape << 2) | (Layer & 0x03);
  
  if(!BufferSpriteData)
  {
  	write_data(0x81000 + Oset, &SpriteDataBuffer[Oset], 8, 0);
  }
#else
  unsigned char SPI_DATA[5];

  SPI_DATA[3] = Shape;
  SPI_DATA[0] = Y;
  SPI_DATA[1] = ((Y & 0x100) >> 7) | ((X & 0x100) >> 8) | (Visible << 7);
  SPI_DATA[2] = X;
  SPI_DATA[4] = Layer;
  
  if(!BufferSpriteData)
  {
  	write_data(0x81000 + (16 * SpriteNr), SPI_DATA, 5, 0);
  }

  WriteToSpriteBuffer(SPI_DATA, 16 * SpriteNr, 5);
#endif
}


void VideoHW::setSpriteWindow(int SpriteNr, unsigned int X, unsigned int Y, unsigned int x, unsigned int y)
{
#ifdef JEATII

  X &= 0x1FF;
  Y &= 0xFF;
  x &= 0x1FF;
  y &= 0xFF;

  int Oset = SpriteNr * 8;

  SpriteDataBuffer[Oset + 2] &= 0xE0;
  SpriteDataBuffer[Oset + 2] |= X >> 4;
  
  SpriteDataBuffer[Oset + 3] = (X << 4) | (Y >> 4);
  
  SpriteDataBuffer[Oset + 4] = (Y << 4) | (x >> 5);
  
  SpriteDataBuffer[Oset + 5] = x << 3 | y >> 5;
  
  SpriteDataBuffer[Oset + 6] &= 0x07;
  SpriteDataBuffer[Oset + 6] |= (y << 3);
  
  if(!BufferSpriteData)
  {
  	write_data(0x81000 + Oset, &SpriteDataBuffer[Oset], 8, 0);
  }
#else
  unsigned char SPI_DATA[6];

  SPI_DATA[0] = X;
  SPI_DATA[1] = X >> 8;
  SPI_DATA[2] = Y;
  SPI_DATA[3] = x;
  SPI_DATA[4] = x >> 8;
  SPI_DATA[5] = y;

  if(!BufferSpriteData)
  {
  	write_data(0x81008 + (16 * SpriteNr), SPI_DATA, 6, 0);
  }

  WriteToSpriteBuffer(SPI_DATA, 8 + (16 * SpriteNr), 6);
#endif
}

void VideoHW::setBitmapXYOffset(int Bitmap, int x, int y)
{
  unsigned char SPI_DATA[3];
  
#ifdef JEATII
  SPI_DATA[0] = x >> 8;
  SPI_DATA[1] = x;
  SPI_DATA[2] = y;
  
  write_data(0x82000 + (Bitmap * 3), SPI_DATA, 3, 0);

#else
  SPI_DATA[0] = x;
  SPI_DATA[1] = x >> 8;
  SPI_DATA[2] = y;
  
  write_data(0x80000 + (Bitmap * 3), SPI_DATA, 3, 0);
#endif
}

void VideoHW::setBGColor(unsigned char c)
{
#ifdef JEATII
  write_data(0x8201B, &c, 1, 0);
#else
  write_data(0x8000A, &c, 1, 0);  
#endif
}

void VideoHW::BitmapEnable(unsigned char Bitmap)
{
#ifdef JEATII
  write_data(0x8201C, &Bitmap, 1, 0);
#else
  write_data(0x80009, &Bitmap, 1, 0);
#endif
}

void VideoHW::SetBitmapWindow(int bitmap, unsigned int X, unsigned int Y, unsigned int x, unsigned int y)
{
	unsigned char SPI_DATA[6];
  
#ifdef JEATII
	SPI_DATA[0] = X >> 8;
	SPI_DATA[1] = X;
	SPI_DATA[2] = Y;
	SPI_DATA[3] = x >> 8;
	SPI_DATA[4] = x;
	SPI_DATA[5] = y;

	write_data(0x82009 + (bitmap * 0x06), SPI_DATA, 6, 0);

#else
	SPI_DATA[0] = X;
	SPI_DATA[1] = X >> 8;
	SPI_DATA[2] = Y;
	SPI_DATA[3] = x;
	SPI_DATA[4] = x >> 8;
	SPI_DATA[5] = y;

	write_data(0x80010 + (bitmap * 0x08), SPI_DATA, 6, 0);
#endif
}

void VideoHW::WaitForVSync(void)
{
#ifndef JEATII
	if(BufferSpriteData)
	{
		write_data(0x81000, SpriteDataBuffer, 16 * 27, 0);
	}
#endif
  int current = digitalRead(25);
  while(digitalRead(25) == current);
  
#ifdef JEATII
  if(BufferSpriteData)
  {
    write_data(0x81000, SpriteDataBuffer, 8 * 256, 0);
  }
#endif
}

void VideoHW::SetSoundHandler(SoundHandler *Sh)
{
	SH = Sh;
}

void VideoHW::UpdateSound(void)
{
	unsigned char Dummy = 0;

	if(!SH)return;

	int SoundBytesLeft = w_data(0x8F000, &Dummy, 1, 0);
	SoundBytesLeft *= 8;
//	printf("SBL:%d\n", SoundBytesLeft);
	WriteSoundData(2000 - SoundBytesLeft);
}

void VideoHW::WriteSoundData(int bytes)
{

	if(bytes > 2048)
	{
		printf("Sound overflow...? Bytes = %d\n", bytes); fflush(stdout);
		bytes = 2048;
		printf("Sound overflow...?\n"); fflush(stdout);
	}

	if(!SH) return;

	unsigned char SoundData[2048];

	for(int i = 0; i < bytes; i++)
	{
		SoundData[i] = (unsigned char)SH->GetSample() + 128;
	}
	write_data(0x88000, (unsigned char*)SoundData, bytes, 0);
}

unsigned char VideoHW::ReadPlayer(int player)
{
	unsigned char rValue = 0;

	if(player == 1)
	{
		if(!digitalRead(17)) rValue |= 0x80;
		if(!digitalRead(27)) rValue |= 0x40;
		if(!digitalRead(23)) rValue |= 0x20;
		if(!digitalRead(21)) rValue |= 0x10;
		if(!digitalRead(26)) rValue |= 0x08;
		if(!digitalRead(19)) rValue |= 0x04;
		if(!digitalRead(12)) rValue |= 0x02;
	 	if(!digitalRead(5)) rValue |= 0x01;

	 	//printf("P1:%02X\n", rValue);
	}

	if(player == 2)
	{
		if(!digitalRead(15)) rValue |= 0x80;
		if(!digitalRead(18)) rValue |= 0x40;
		if(!digitalRead(22)) rValue |= 0x20;
		if(!digitalRead(24)) rValue |= 0x10;
		if(!digitalRead(20)) rValue |= 0x08;
		if(!digitalRead(16)) rValue |= 0x04;
		if(!digitalRead(13)) rValue |= 0x02;
		if(!digitalRead(6)) rValue |= 0x01;

		//printf("P1:%02X\n", rValue);
	}

	return rValue;
}

unsigned char VideoHW::ReadButtons(void)
{
	unsigned char rValue = 0;

	if(!digitalRead(14)) rValue |= 0x80;
	if(!digitalRead(4)) rValue |= 0x40;
	if(!digitalRead(3)) rValue |= 0x20;
	if(!digitalRead(2)) rValue |= 0x10;

 	//printf("C:%02X\n", rValue);

	return rValue;
}
