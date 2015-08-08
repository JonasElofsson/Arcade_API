/*
 * Character.h
 *
 *  Created on: Aug 6, 2015
 *      Author: jonas
 */

#ifndef CHARACTER_H_
#define CHARACTER_H_

#include "Sound.h"

#define NrOfCharacters 20
#define NrOfLines 100
#define NrOfVariants 10


class CharacterHandler
{
public:
	typedef struct Line_
	{
		int Variants;
		Sound* Variant[NrOfVariants];
	}Line;

	typedef struct Character_
	{
		Line* Lines[NrOfLines];
	}Character;

	SoundHandler* mySH;

	Character* Characters[NrOfCharacters];

	CharacterHandler(SoundHandler* SH, char* path);

	void AddVariant(char* file, int Character, int Line);

	void SayRandom(int aLine, int volume);
};


#endif /* CHARACTER_H_ */

