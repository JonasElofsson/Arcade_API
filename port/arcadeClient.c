#include"arcadeClient.h"
//#include<ec/core_font.h>
#include<ec/core_termi.h>
#include<GL/glx.h>
#include<X11/Xlib.h>
#include<fmod/fmod.h>


#ifdef EX_UNIX
	#include<getopt.h>
#endif 
/*	linux	*/
#ifdef EX_LINUX
	#include<GL/glx.h>
#elif defined(EX_WINDOWS)
	#include<windows.h>
#endif 

#include<signal.h>


#include<GL/gl.h>
#include<GL/glext.h>
#include<GL/glu.h>






ClientInfo client = {0};



#ifdef EX_WINDOWS
INT WinMain(HINSTANCE h, HINSTANCE p, LPSTR argv,int argc){
	return main(argc, argv);
} 
#endif 


int main(int argc, char** argv){
	ExSize size;
	ExEvent event = {0};

	if(!initArcadeClient(argc, argv,0)){
		return 0;
	}

	/*	server	*/
	if(!connectToServer(client.ip,client.port,0)){
		/*	*/
	}




	while(TRUE){
		while(ExPollEvent(&event)){

			/*	info	*/
			if(EX_EVENT_QUIT & event.event)
				goto error;	/*	quit application	*/
			if(EX_EVENT_WINDOW_DESTROYED & event.event){
				if(event.destroy.window == client.window)
					goto error;
			}


			if(EX_EVENT_KEY & event.event){
				if(event.key.code == EXK_ESCAPE)
					goto error;	/*	quit application	*/

				if(event.key.code == EXK_RETURN && event.key.ctrl){
					client.fullscreen = ~client.fullscreen;
					ExGLFullScreen(client.fullscreen,client.window, NULL, NULL);
				}
				if(event.key.code == EXK_TAB){
					continue;
					char cport[32];
					printf("input new address. \n>");
					memset(client.ip,0,sizeof(client.ip));
					fgets(client.ip,sizeof(client.ip),stdin);
					printf("input new port. \n>");
					fgets(cport,sizeof(cport),stdin);
					client.port = atoi(cport);

					ExCloseSocket(client.socket);
					if(!connectToServer(client.ip,client.port,0)){
						//goto error;
					}

				}
				/*	enable terminal	*/
				if(event.key.code == EXK_t){

					if(ecTermiGetFlag(&client.terminal) & TERMI_DISABLE)
						ecTermiEnableInput(&client.terminal);
					else
						ecTermiDisableInput(&client.terminal);
					client.flag |= TERMI_VISABLE | TERMI_ENABLE | TERMI_OPEN;

				}
				if(ecTermiSetChar(&client.terminal,event.key.code) && event.key.code == EXK_RETURN){
					char** iargv;
					int iargc;
					if(ecTermiFetch(&client.terminal,&iargc,&iargv)){

					}
				}

				/**/
				if(client.socket > 0){
					client.keyboard[client.numKeyPackage].code = event.key.code;
					client.keyboard[client.numKeyPackage].ctrl = event.key.ctrl;
					client.keyboard[client.numKeyPackage].alt = event.key.alt;
					client.keyboard[client.numKeyPackage].shift = event.key.shift;
					client.numKeyPackage++;
				}

			}
			if(event.event & EX_EVENT_SIZE){
				float aspect = (float)size.width / (float)size.height;
				glViewport(0,0,size.width,size.height);
				printf("viewport : %d, %d, %d,%d",0,0,size.width,size.height);
				/*TODO make square out of the current size.*/
				//glViewport(0,0,size.width *  ((aspect - 1.3333333f)),size.height);
			}

			continue;
		}
		glViewport(0,0,800,600);





		/*	only read packaget if connect to the server!*/
		if(client.socket > 1){
			readServer(&client);
			writeServer(&client);
		}
		else{
			/*	try to connct to server*/
		}


		client.spriteBatch.numDraw = 127;
		ExDisplaySprite(&client.spriteBatch);
		ExBeginSpriteBatch(&client.spriteBatch,NULL,1.0f);
		float pos[] = {0,0};
		//ExDrawSprite(&client.spriteBatch,
		//		&client.framebuffer[0].texture,pos,NULL,NULL,1.0f,0.0f, 0.0f);
		//ExDrawSprite(&client.spriteBatch,
		//		&client.framebuffer[1].texture,pos,NULL,NULL,1.0f,0.0f, 0.0f);
		ExDrawSprite(&client.spriteBatch,
				&client.framebuffer[2].texture,pos,NULL,NULL,1.0f,0.0f, 0.0f);

		ExEndSpriteBatch(&client.spriteBatch);

		/*	read command :	TODO move to interrpretCommand*/
		//ecTermiRender(&client.terminal);
		ExSwapBuffers(ExGetCurrentGLDrawable());
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		//ecTermiUpdate(&client.terminal);
		ExDelay(8);

		continue;
	}

	error:	/*	error	*/
	releaseArcadeClient(&client);
	return EXIT_SUCCESS;
}















int initArcadeClient(int argc, char** argv, unsigned int flag){
	ExSize size;
	char title[256] = {0};

	createDefaultSocketInfo(&client);

	if(readArgument(argc, argv,0) == 2)
		return 0;







	/*	init ELT*/
	if(!ExInit(ELT_INIT_EVENTS | ELT_INIT_TIMER | ELT_INIT_NET)){
		printf("Failed to init ELT.\n");
		releaseArcadeClient(&client);
		return 0;
	}

	/*	initialize signal*/
	signal(SIGILL,catchArcadeSignal);
	signal(SIGINT,catchArcadeSignal);
	signal(SIGSEGV,catchArcadeSignal);



	/*	opengl set attributes*/

	ExOpenGLSetAttribute(EX_OPENGL_MULTISAMPLEBUFFERS,0);
	ExOpenGLSetAttribute(EX_OPENGL_MULTISAMPLESAMPLES,0);

	ExOpenGLSetAttribute(EX_OPENGL_RED_SIZE,8);
	ExOpenGLSetAttribute(EX_OPENGL_GREEN_SIZE,8);
	ExOpenGLSetAttribute(EX_OPENGL_BLUE_SIZE,8);
	ExOpenGLSetAttribute(EX_OPENGL_ALPHA_SIZE,0);

	ExOpenGLSetAttribute(EX_OPENGL_STENCIL_SIZE,0);

	ExOpenGLSetAttribute(EX_OPENGL_ACCUM_RED_SIZE,0);
	ExOpenGLSetAttribute(EX_OPENGL_ACCUM_GREEN_SIZE,0);
	ExOpenGLSetAttribute(EX_OPENGL_ACCUM_BLUE_SIZE,0);
	ExOpenGLSetAttribute(EX_OPENGL_ACCUM_ALPHA_SIZE,0);

	ExOpenGLSetAttribute(EX_OPENGL_STEREO,0);


	ExGetMonitorSize(0,&size);

	client.window = ExCreateWindow(1920 / 4,1080 / 4,1920 / 2,1080 / 2,EX_OPENGL);
	if(!client.window){
		printf("failed to create window.\n");
		releaseArcadeClient(&client);
		return 0;
	}
	ExShowWindow(client.window);

	/*	title*/
	ExGetApplicationName(title,sizeof(title));
	getVersion(title + strlen(title),sizeof(title));
	ExSetWindowTitle(client.window,title );

	/*	sound	*/
	//ExAudioInit(0);

	if(client.flag & 0x1){
		if(!initDebug(&client.debug)){
			printf("failed to init debug.\n");
			/*	failed to initialize debug*/
		}
	}



	/**/
	if(!ExCreateSpriteBatch(&client.spriteBatch)){
		printf("Failed to create SpriteBatch.\n");
		goto error;
	}

	/*	*/
	ExCreateRenderTexture2D(&client.framebuffer[client.numFramebuffers++],512,256,GL_COLOR_ATTACHMENT0);
	ExCreateRenderTexture2D(&client.framebuffer[client.numFramebuffers++],512,256,GL_COLOR_ATTACHMENT0);
	ExCreateRenderTexture2D(&client.framebuffer[client.numFramebuffers++],512,256,GL_COLOR_ATTACHMENT0);


	/*	terminal*/
	if(ecTermiInit(&client.terminal,client.window,TERMI_CLOSE)){
		//ecTermiSetTexture(&client->terminal,NULL);
	}


	if(!readArgument(argc, argv, 1))
		goto error;




	ExOpenGLSetVSync(TRUE,client.window);
	error : 	/*	failed*/

	return 1;
}

int releaseArcadeClient(ClientInfo* client){
	unsigned int x;
	if(!client)
		return 0;

	/*	release resources!	*/
	ExCloseSocket(client->socket);
	ExReleaseSpriteBatch(&client->spriteBatch);




	/*	delete textures	*/
	for(x = 0; x < client->numTextures; x++){
		glDeleteTextures(1,&client->texture[x].texture);
		continue;
	}

	for(x = 0; x < client->numFramebuffers; x++){
		ExDestroyRenderTexture(&client->framebuffer[x]);
		continue;
	}


	/*	*/
	if(client->fullscreen)
		ExGLFullScreen(FALSE,client->window,0, NULL);




	ExDestroyContext(client->window,client->glContext);
	ExDestroyWindow(client->window);

	ExQuit();
	return TRUE;
}



void catchArcadeSignal(int signal){
	switch (signal) {
		case SIGINT:
			printf("signal interrupt \n");
			ExForwardEvent(EX_EVENT_QUIT,NULL,NULL);
			/*	send event to kill the process*/
			break;
		case SIGILL:
			break;
		default:
			break;
	}
}

int readArgument(int argc, char** argv, int p){
	#ifdef EX_UNIX
	static struct option longoption[] = {
		{"Address",0,0,'a'},
		{"Port",0,0,'p'},
		{"Debug",0,0,'d'},
		{"Help",0,0,'h'},
		{"Version",0,0,'v'},
		{NULL,NULL,NULL, NULL},
	};

	int c;
	int optindex;
	while((c = getopt_long(argc, argv, "apd:ap:p:a:d:h:v", longoption, &optindex)) != EOF){

		switch(c){
			case 'r':
				break;
			case 'a':
				memcpy(client.ip,optarg, strlen(optarg) + sizeof(optarg[0]) );
				break;
			case 'p':
				client.port = atoi(optarg);
				break;
			case 'd':
				client.flag |= 0x1;	/*TODO add macro flags!*/
				break;
			case 'v':
				printf("version : %d.%d%d.\n",0,0,0);
				return 2;
			case 'h':
				printf("version : %d.%d%d.\n",0,0,0);
				return 2;
			default:
				break;
		}
	}	

	/*	reset opt*/
	optindex = NULL;
	optind = NULL;
	optopt = NULL;

	#endif
	return TRUE;
}


int connectToServer(char* ip, unsigned int port, unsigned int flag){
	if((client.socket = ExConnectSocket(ip,port)) < 0){
		printf("failed to connect to server  %s:%d\n",ip,port);
		return 0;
	}
	return client.socket;
}

int readServer(ClientInfo* info){
	char buffer[65664];
	PackageHeader header;
	char* mallocbuffer;
	int len;
	int i = 0;
	int totlen = 0;
	int byteRead = 0;

	/*	read from server only, As it's a simplex design.*/


	/*	get header information.*/
	if( (len = read(info->socket,&header,sizeof(header))) < 0 ){
		printf("ERROR reading to socket\n");
		return FALSE;	/*	lost connection with the server.*/
	}

	//len = read(info->socket,buffer,1);
	len = header.len;
	mallocbuffer = malloc(header.len);

	/*	read data block.	*/
	while(byteRead < len){
		i = recv(info->socket,mallocbuffer,len - byteRead);
		if(i < 1){
			printf("ERROR reading to socket\n");
			connectToServer(client.ip,client.port,0);
			break;
		}
		interpretCommand(header.addr + byteRead, mallocbuffer,header.len, 0);
		byteRead += i;
	}

	free(mallocbuffer);
	return 1;
}

int writeServer(ClientInfo* info){
	PackageHeader header;
	return 1;


	/*	keyboard	*/
	header.addr = 0x1;	/*	keyboard id*/
	header.len = info->numKeyPackage * sizeof(info->keyboard[0]);
	header.wrap = 0x0;
	/*	packet header*/
	if(write(info->socket,&header,sizeof(header)) < 0){
		printf("failed to send keyboard header.\n");
	}
	/*	packet data*/
	if(write(info->socket,&info->keyboard[0],header.len) < 0){
		printf("failed to send keyboard data.\n");
	}




	/*	v-sync*/
	header.addr = 22;
	header.len = 0;
	header.wrap = 0;
	if(write(info->socket,&header,sizeof(header)) < 0){
		printf("failed to send v-sync.\n");
	}

	return 1;
}


int interpretCommand(unsigned int addr,unsigned char* data, unsigned int len, unsigned int wrap){

	 printf("Unknown command %p with size %d b.\n", addr,len );

	 switch(addr){

		 break;
	 case ADDR_TESTING:
		 glClearColor(1,0,0,1);
		 break;
		 break;
	 case ADDR_BG_INDEX:	/*	background color*/	/*	check if it's a index*/
		 glClearColor(
				 (float)client.hardwarelayout.colorpallet[*data][1] / 255.0f,
				 (float)client.hardwarelayout.colorpallet[*data][2] / 255.0f,
				 (float)client.hardwarelayout.colorpallet[*data][3] / 255.0f,
				 1.0f);
		 client.hardwarelayout.bcColorIndex = *data;
		 break;
	 default:
		 break;
	 }


	 if(addr >= ADDR_SPRITE_BLOCK && addr < ADDR_COLOR_PALELLT){
		 SpriteBlock* sprite = (SpriteBlock*)data;
		 int index = (addr - ADDR_SPRITE_BLOCK) / sizeof(SpriteBlock);
		 client.spriteBatch.sprite[index].pos[0] = sprite->posX;
		 client.spriteBatch.sprite[index].pos[1] = sprite->posX;
		 client.spriteBatch.sprite[index].pos[2] = 0.0f;
		 client.spriteBatch.sprite[index].texture = sprite->shapeindex;


	 }

	 if(addr >= ADDR_FRAMEBUFFER0 && addr < ADDR_FRAMEBUFFER1){	/*bitmap aka framebuffer 1*/

		 memcpy(&client.hardwarelayout.bitmap1[addr - ADDR_FRAMEBUFFER0],data,len);
		 ExSubTexture(&client.framebuffer[0].texture,0,0,0,client.framebuffer[0].texture.width,
				 client.framebuffer[0].texture.height,GL_RGB,GL_UNSIGNED_BYTE,client.hardwarelayout.bitmap1);

	 }
	 if(addr >= ADDR_FRAMEBUFFER1 && addr < ADDR_FRAMEBUFFER2){	/*bitmap aka framebuffer 2*/

		 memcpy(&client.hardwarelayout.bitmap2[addr - ADDR_FRAMEBUFFER1],data,len);
		 ExSubTexture(&client.framebuffer[1].texture,0,0,0,client.framebuffer[1].texture.width,
				 client.framebuffer[1].texture.height,GL_RGB,GL_UNSIGNED_BYTE,client.hardwarelayout.bitmap2);

	 }
	 if(addr >= ADDR_FRAMEBUFFER2 && addr < 0x80000){	/*bitmap aka framebuffer 3*/
		 unsigned char* image;
		 memcpy(&client.hardwarelayout.bitmap3[addr - ADDR_FRAMEBUFFER2],data,len);
		 ExSubTexture(&client.framebuffer[2].texture,0,0,0,client.framebuffer[2].texture.width,
				 client.framebuffer[2].texture.height,GL_RGB,GL_UNSIGNED_BYTE,client.hardwarelayout.bitmap3);
		 image = malloc(512*256 *4);
		 int i,j;
		 for(i = 0; i < 320; i++){
			 for(j = 0; j < 240; j++){
				 image[i * 512 * 4 + j*4] = client.hardwarelayout.colorpallet[ client.hardwarelayout.bitmap3[i * 320 + j] ][1];
				 image[i * 512 * 4 + j*4 + 1] = client.hardwarelayout.colorpallet[client.hardwarelayout.bitmap3[i * 320 + j]][2];
				 image[i * 512 * 4 + j*4 + 2] = client.hardwarelayout.colorpallet[client.hardwarelayout.bitmap3[i * 320 + j]][3];
				 image[i * 512 * 4 + j*4 + 3] = client.hardwarelayout.colorpallet[client.hardwarelayout.bitmap3[i * 320 + j]][0];
			 }
		 }
		ExSubTexture(&client.framebuffer[2].texture,0,0,0,client.framebuffer[2].texture.width,
				client.framebuffer[2].texture.height,GL_RGBA,GL_UNSIGNED_BYTE,image);
		 free(image);
	 }


	 if(addr >= ADDR_COLOR_PALELLT && addr < ADDR_SOUND_BUFFER){
		 memcpy(&client.hardwarelayout.colorpallet[addr - ADDR_COLOR_PALELLT][0],data,len);
		 glClearColor(
				 (float)client.hardwarelayout.colorpallet[client.hardwarelayout.bcColorIndex][1] / 255.0f,
				 (float)client.hardwarelayout.colorpallet[client.hardwarelayout.bcColorIndex][2] / 255.0f,
				 (float)client.hardwarelayout.colorpallet[client.hardwarelayout.bcColorIndex][3] / 255.0f,
				 1.0f);
	 }
	 if(addr >= ADDR_SOUND_BUFFER){


	 }

	 return TRUE;
}

void createDefaultSocketInfo(ClientInfo* client){
	memcpy(client->ip,"127.0.0.1",sizeof("127.0.0.1"));
	client->port = 33333;
}


char* getVersion(char* text, unsigned int len){
	sprintf(text,"%d.%d%d",
			ARCADE_CLIENT_MAJOR_VERSION,
			ARCADE_CLIENT_MINOR_VERSION,
			ARCADE_CLIENT_REVISION_VERSION);
	return text;
}




/*	init debug features!	*/
int initDebug(ClientDebug* debug){

	if(!ExLoadShader(&debug->font,"","",NULL, NULL, NULL)){

	}
	/*TODO check if spritebatch rendering is sufficient enought.*/
	if(!ExLoadShader(&debug->view,"","",NULL,NULL,NULL)){

	}
	if(!ExLoadShader(&debug->wireframe,"","",NULL,NULL,NULL)){

	}
	debug->flag = 0x1;

	return 1;
}
int releaseDebug(ClientDebug* debug){
	ExDeleteShaderProgram(&debug->font);
	ExDeleteShaderProgram(&debug->view);
	ExDeleteShaderProgram(&debug->wireframe);

	return 1;
}
