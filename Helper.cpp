/*
 * Helper.cpp
 *
 *  Created on: May 10, 2015
 *      Author: jonas
 */

#include "Helper.h"

bool Helper::SpriteIsFree[NrOfSprites];
bool Helper::ShapeIsFree[NrOfShapes];


void Helper::Init(void)
{
	for(int i = 0; i < NrOfSprites; i++)
	{
		SpriteIsFree[i] = true;
	}

	for(int i = 0; i < NrOfShapes; i++)
	{
		ShapeIsFree[i] = true;
	}
}

int Helper::GetSprite(void)
{
	for(int i = 0; i < NrOfSprites; i++)
	{
		if(SpriteIsFree[i])
		{
			SpriteIsFree[i] = false;
			return i;
		}
	}
	return 0; //This will not be good...
}

void Helper::PutSprite(int SpriteNr)
{
	SpriteIsFree[SpriteNr] = true;
}

int Helper::GetShape(void)
{
	for(int i = 0; i < NrOfShapes; i++)
	{
		if(ShapeIsFree[i])
		{
			ShapeIsFree[i] = false;
			return i;
		}
	}
	return 0; //Not good
}

void Helper::PutShape(int ShapeNr)
{
	ShapeIsFree[ShapeNr] = true;
}



