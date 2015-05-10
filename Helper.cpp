/*
 * Helper.cpp
 *
 *  Created on: May 10, 2015
 *      Author: jonas
 */

#include "Helper.h"

bool Helper::SpriteIsFree[Nr_Of_Sprites];
bool Helper::ShapeIsFree[Nr_Of_Shapes];

void Helper::Init(void)
{
	for(int i = 0; i < Nr_Of_Sprites; i++)
	{
		SpriteIsFree[i] = true;
	}

	for(int i = 0; i < Nr_Of_Shapes; i++)
	{
		ShapeIsFree[i] = true;
	}
}

int Helper::GetSprite(void)
{
	for(int i = 0; i < Nr_Of_Sprites; i++)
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
	for(int i = 0; i < Nr_Of_Shapes; i++)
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

