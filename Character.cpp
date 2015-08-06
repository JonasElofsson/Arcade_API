/*
 * Character.cpp
 *
 *  Created on: Aug 6, 2015
 *      Author: jonas
 */
#include "Character.h"

#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

CharacterHandler::CharacterHandler(SoundHandler* SH, char* path)
{
	DIR           *d;
	struct dirent *dir;

	char Filename[100];

	srand (time(NULL));

	for(int i = 0; i < NrOfCharacters; i++)
	{
		Characters[i] = (Character*)0;
	}

	mySH = SH;

	printf("Character Handler loading speech...\n");

	d = opendir(path);
	if (d)
	{
	  while ((dir = readdir(d)) != NULL)
	  {
	    if(dir->d_name[0] != '.')
	    {
	    	int Character;
	    	int Line;
	    	int Variant;

	    	sscanf(dir->d_name, "%d_%d_%d.wav", &Character, &Line, &Variant);

	    	sprintf(Filename, "%s/%s", path, dir->d_name);

	    	AddVariant(Filename, Character, Line);
	    }
	  }

	  closedir(d);

	  printf("All lines loaded!\n");
	}
}

void CharacterHandler::AddVariant(char* file, int Ch, int Li)
{
	printf("%s %d %d...", file, Ch, Li);

	if(!Characters[Ch])
	{
		printf("Creating character.");
		Characters[Ch] = (Character*)malloc(sizeof(Character));

		for(int i = 0; i < NrOfLines; i++)
		{
			Characters[Ch]->Lines[i] = (Line*)0;
		}
	}
	else
		printf("Character already created.");

	if(!Characters[Ch]->Lines[Li])
	{
		printf("Creating Line.");
		Characters[Ch]->Lines[Li] = (Line*)malloc(sizeof(Line));

		Characters[Ch]->Lines[Li]->Variants = 0;
	}
	else
		printf("Line already created.");

	printf("Loading sound [%s].", file);
	Characters[Ch]->Lines[Li]->Variant[Characters[Ch]->Lines[Li]->Variants] = new Sound(file, 44100);
	Characters[Ch]->Lines[Li]->Variants++;

	printf("loaded.\n");
}

void CharacterHandler::SayRandom(int aLine, int volume)
{
	int NrOfChars = 0;
	int CharList[NrOfCharacters];

	printf("Random speech, line %d.", aLine); fflush(stdout);

	for(int i = 0; i < NrOfCharacters; i++)
	{
		if(Characters[i])
		{
			if(Characters[i]->Lines[aLine])
			{
				CharList[NrOfChars] = i;
				NrOfChars++;
			}
		}
	}

	if(NrOfChars)
	{
		int SelectedC = 0;
		int SelectedV = 0;

		Sound* S;

		if(NrOfChars > 1)
		{
			//Randomize which to use!
			SelectedC = CharList[rand() % NrOfChars];
		}

		printf(" Character %d.", SelectedC); fflush(stdout);

		if(Characters[SelectedC]->Lines[aLine]->Variants > 1)
		{
			SelectedV = rand() % Characters[SelectedC]->Lines[aLine]->Variants;
		}

		printf(" Variant %d.", SelectedV); fflush(stdout);

		S = Characters[SelectedC]->Lines[aLine]->Variant[SelectedV];
		S->current_pos = 0;
		S->loop = false;
		S->speed = 100;
		S->volume = volume;

		mySH->Play(S);

		printf(" Playing.\n"); fflush(stdout);
	}
}
