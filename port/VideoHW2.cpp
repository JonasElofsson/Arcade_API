
#include "VideoHW.h"
#include <errno.h>
#include <cstring>
#include<stdlib.h>
//#include <wiringPi.h>

#if defined(__unix__)   /*  Linux network and android*/
#   include<sys/types.h>
#   include<sys/socket.h>
#   include<netinet/in.h>
#   include<sys/un.h>       /*  sockaddr_un   */
#   include<arpa/inet.h>
#   include<sys/ioctl.h>
#   include<errno.h>
#   include<netdb.h>
#   include<unistd.h>
#   include<net/if.h>
#endif



int client = 0;
unsigned int port = 33333;
char ip[] = {"127.0.0.1"};
VideoHW::VideoHW(void)
{

  uint32_t mode = 0;
  
  SPIDescriptor = 0;
	SPIDescriptor = socket(PF_INET, SOCK_STREAM, 0);
	printf("created socket\n");

	/*	create socket*/	


	/*bind*/
 	struct sockaddr_in serv_addr, cli_addr;
	socklen_t clilen;
	struct hostent* host;

	host = gethostbyname(ip);

    bzero((char*)&serv_addr,sizeof(serv_addr));

    serv_addr.sin_family = host->h_addrtype;
	inet_pton(0,ip, &serv_addr.sin_addr);
    serv_addr.sin_port = htons(port);

    /**
        TODO solve how to create a ip address
    */
    if(bind(SPIDescriptor, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0){
        fprintf(stderr,strerror(errno));
        exit(1);
    }
	printf("created bind\n");


	/*	listen	*/
	listen(SPIDescriptor,10);
	

	/*	accept input*/
	client = -1;
	while(client < 0){
	client = accept(SPIDescriptor,
                 (struct sockaddr *) NULL,
                 NULL);
	}


}

VideoHW::~VideoHW(void)
{
  //close(SPIDescriptor);
}


typedef struct package_header{
	unsigned int addr;
	unsigned int len;
	unsigned int wrap;
}PackageHeader;
unsigned char VideoHW::write_data(int Adr, unsigned char* Data, int length, int wrap){
	int i = 0;
	int byteRead = 0;
	PackageHeader pack = {Adr,length,wrap};

	printf("header size %d\n",length);
	i = write(client,&pack,sizeof(pack));
	if(i < 0)
		printf("ERROR writing to socket");
	
	while(byteRead < length){
		i = write(client,Data + byteRead,length - byteRead);
		if(i < 1){
			printf("ERROR writing to socket");
		}

		byteRead += i;
	}	
}

unsigned char VideoHW::w_data(int Adr, unsigned char* Data, int length, int wrap)
{

	int i = 0;
	int byteRead = 0;
	PackageHeader pack = {Adr,length,wrap};

	printf("header size %d\n",length);
	write(client,&pack,sizeof(pack));
	
	while(byteRead < length){
		i = write(client,Data + byteRead,length - byteRead);
		if(i < 1)
			break;

		byteRead += i;
	}
/*   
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
    
	*/
    //return spiBufRx[0];
return 0;
}

void VideoHW::setSprite(int SpriteNr, int X, int Y, int Shape, int Visible, int Layer)
{
  unsigned char SPI_DATA[5];

  SPI_DATA[3] = Shape;
  SPI_DATA[0] = Y;
  SPI_DATA[1] = ((Y & 0x100) >> 7) | ((X & 0x100) >> 8) | (Visible << 7);
  SPI_DATA[2] = X;
  SPI_DATA[4] = Layer;
  
  write_data(0x81000 + (16 * SpriteNr), SPI_DATA, 5, 0);
}

void VideoHW::setSpriteWindow(int SpriteNr, unsigned int X, unsigned int Y, unsigned int x, unsigned int y)
{
  unsigned char SPI_DATA[6];

  SPI_DATA[0] = X;
  SPI_DATA[1] = X >> 8;
  SPI_DATA[2] = Y;
  SPI_DATA[3] = x;
  SPI_DATA[4] = x >> 8;
  SPI_DATA[5] = y;

  write_data(0x81008 + (16 * SpriteNr), SPI_DATA, 6, 0);
}

void VideoHW::setBitmapXYOffset(int Bitmap, int x, int y)
{
  unsigned char SPI_DATA[3];
  
  SPI_DATA[0] = x;
  SPI_DATA[1] = x >> 8;
  SPI_DATA[2] = y;
  
  write_data(0x80000 + (Bitmap * 3), SPI_DATA, 3, 0);
}

void VideoHW::setBGColor(unsigned char c)
{
  write_data(0x8000A, &c, 1, 0);
}

void VideoHW::BitmapEnable(unsigned char Bitmap)
{
  write_data(0x80009, &Bitmap, 1, 0);
}

void VideoHW::SetBitmapWindow(int bitmap, unsigned int X, unsigned int Y, unsigned int x, unsigned int y)
{
	unsigned char SPI_DATA[6];

	SPI_DATA[0] = X;
	SPI_DATA[1] = X >> 8;
	SPI_DATA[2] = Y;
	SPI_DATA[3] = x;
	SPI_DATA[4] = x >> 8;
	SPI_DATA[5] = y;

	write_data(0x80010 + (bitmap * 0x08), SPI_DATA, 6, 0);
}

void VideoHW::WaitForVSync(void)
{
  //int current = digitalRead(25);
  //while(digitalRead(25) == current);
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



/*	unsigned char rValue = 0;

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
	}
*/
//	return rValue;
return 1;
}

unsigned char VideoHW::ReadButtons(void){
/*
	unsigned char rValue = 0;

	if(!digitalRead(14)) rValue |= 0x80;
	if(!digitalRead(4)) rValue |= 0x40;
	if(!digitalRead(3)) rValue |= 0x20;
	if(!digitalRead(2)) rValue |= 0x10;

	return rValue;
*/
	return 1;
}
