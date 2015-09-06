

#ifndef _ARCADE_CLIENT_H_
#define _ARCADE_CLIENT_H_ 1
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ELT/window.h>
#include<ELT/opengl.h>
#include<ELT/graphic.h>
#include<ec/core_termi.h>

/*	arcade client version	*/


#ifndef ARCADE_CLIENT_MAJOR_VERSION
	#define ARCADE_CLIENT_MAJOR_VERSION	0x0
#endif
#ifndef ARCADE_CLIENT_MINOR_VERSION
	#define ARCADE_CLIENT_MINOR_VERSION	0x1
#endif
#ifndef ARCADE_CLIENT_REVISION_VERSION
	#define ARCADE_CLIENT_REVISION_VERSION 	0x8
#endif

#define ARCADE_VERSION (	(ARCADE_CLIENT_MAJOR_VERSION << 16) | (ARCADE_CLIENT_MAJOR_VERSION << 8) | (ARCADE_CLIENT_MAJOR_VERSION << 0)	)


/*
 * 	protocal header
 */
#define ADDR_SPRITE_BLOCK		0x81000
#define ADDR_SPRITE_SHAPE		0x00000
#define ADDR_FRAMEBUFFER0		0x20000
#define ADDR_FRAMEBUFFER1		0x40000
#define ADDR_FRAMEBUFFER2		0x60000
#define ADDR_COLOR_PALELLT		0x82000
#define ADDR_SOUND_BUFFER		0x88000
#define ADDR_BG_INDEX			0x8000A
#define ADDR_TESTING			0x80009



#define KEYBOARD_UP_ARROW		0x4
#define KEYBOARD_DOWN_ARROW		0x2
#define KEYBOARD_LEFT_ARROW		0x1
#define KEYBOARD_RIGHT_ARROW	0x0


typedef struct sprite_shape{
	unsigned char data[1024];

}SpriteShape;



typedef struct sprite_block{
	union{
		unsigned char data[0xE];
		struct{
			short posX;						/**/
			char posY;						/**/
			unsigned char shapeindex;		/**/
			unsigned char layer;			/**/
			unsigned short sxXTL;			/**/
			unsigned char sxYTL;			/**/
			unsigned short sxXBR;			/**/
			unsigned char sxYBR;			/**/

		};
	};
}SpriteBlock;

typedef struct bitmap_registers{
	unsigned short layerOffsetX;
	unsigned char layerOffsetY;

	unsigned char LxyTL;



}BitMapRegisters;

typedef struct data_layout{
	SpriteShape spriteShape[128];
	unsigned char bitmap1[0x20000];			/*	framebuffer	*/
	unsigned char bitmap2[0x20000];			/*	framebuffer	*/
	unsigned char bitmap3[0x20000];			/*	framebuffer	*/
	unsigned char bcColorIndex;


	unsigned char colorpallet[256][4];

}DataLayout;


typedef struct package_header{
	unsigned int addr;
	unsigned int len;
	unsigned int wrap;
}PackageHeader;


typedef struct package_keyboard{
	unsigned char code;
	unsigned char shift;
	unsigned int ctrl;
	unsigned int alt;
}PackageKeyboard;





/*	internal data structure	*/
typedef struct client_debug{
	unsigned int flag;
	ExShader font;
	ExShader wireframe;
	ExShader view;

}ClientDebug;


typedef struct client_info{
	unsigned int version;
	unsigned int flag;

	/*	client information*/
	unsigned int socket;
	unsigned char ip[32];
	unsigned int port;


	/*	window information	*/
	ExEvent event;
	ExWin window;
	unsigned int fullscreen;
	float windowrotation;



	/*	system information*/
	unsigned int page;
	ExOpenGLContext glContext;



	ExSpriteBatch spriteBatch;
	ExTexture texture[8];
	unsigned int numTextures;
	ExFrameBuffer framebuffer[3];
	unsigned int numFramebuffers;



	/*	server cached information*/
	DataLayout hardwarelayout;

	/*	package information*/
	PackageKeyboard keyboard[256];
	unsigned int numKeyPackage;


	ClientDebug debug;
	EcTermio terminal;

}ClientInfo;



#ifdef __cplusplus	/*	C++ Environment */
extern "C"{
#endif 


extern DECLSPEC int ELTAPIENTRY initArcadeClient(int argc, char** argv, unsigned int flag);

extern DECLSPEC int ELTAPIENTRY releaseArcadeClient(ClientInfo* client);


extern DECLSPEC void ELTAPIENTRY catchArcadeSignal(int signal);
extern DECLSPEC int ELTAPIENTRY readArgument(int argc, char** argv, int p);
extern DECLSPEC void ELTAPIENTRY createDefaultSocketInfo(ClientInfo* info);
extern DECLSPEC int ELTAPIENTRY readServer(ClientInfo* info);
extern DECLSPEC int ELTAPIENTRY writeServer(ClientInfo* info);
extern DECLSPEC int ELTAPIENTRY interpretCommand(unsigned int addr, unsigned char* data, unsigned int len, unsigned int wrap);
extern DECLSPEC int ELTAPIENTRY connectToServer(char* ip, unsigned int port, unsigned int flag);
extern DECLSPEC char* ELTAPIENTRY getVersion(char* text, unsigned int len);


/*	init debug features!	*/
extern DECLSPEC int ELTAPIENTRY initDebug(ClientDebug* debug);
extern DECLSPEC int ELTAPIENTRY releaseDebug(ClientDebug* debug);

#ifdef __cplusplus	/*	C++ Environment */
}
#endif 





#endif
