/*
 * Helper.cpp
 *
 *  Created on: May 10, 2015
 *      Author: jonas
 */

#include "Helper.h"
#include <math.h>

int Helper::SpriteIsFree[Nr_Of_Sprites];
ShapeInfo Helper::Shapes[Nr_Of_Shapes];

void Helper::Init(void)
{
	for(int i = 0; i < Nr_Of_Sprites; i++)
	{
		SpriteIsFree[i] = 1;
	}

	for(int i = 0; i < Nr_Of_Shapes; i++)
	{
		Shapes[i].SS = (SpriteShape*)0;
		Shapes[i].ShapeNr = -1;
		Shapes[i].isUsed = 0;
	}
}

int Helper::GetSprite(void)
{
	for(int i = 0; i < Nr_Of_Sprites; i++)
	{
		if(SpriteIsFree[i] > 0)
		{
			SpriteIsFree[i] = 0;
//			printf("Sprite %d returned.\n", i);
			return i;
		}
//		printf("S:%d %d\n", i, SpriteIsFree[i]);
	}
	printf("Warning! Out of sprites!\n");
	return 0; //This will not be good...
}

void Helper::PutSprite(int SpriteNr)
{
	SpriteIsFree[SpriteNr] = 1;
}

int Helper::GetShape(SpriteShape* SS, int ShapeNr)
{
	int FreeShape = -1;

	for(int i = 0; i < Nr_Of_Shapes; i++)
	{
		if((Shapes[i].isUsed) && (Shapes[i].SS == SS) && (Shapes[i].ShapeNr == ShapeNr))
		{
			Shapes[i].isUsed++;
			return i; //Already had this in RAM!
		}

		if((Shapes[i].isUsed == 0) && (FreeShape == -1)) FreeShape = i; //This one is free
	}

	if(FreeShape == -1)	return 0; //Not good

	Shapes[FreeShape].SS = SS;
	Shapes[FreeShape].ShapeNr = ShapeNr;
	Shapes[FreeShape].isUsed = 1;

	return FreeShape;
}

int Helper::UploadShapeIfNeeded(SpriteShape* SS, int ShapeNr)
{
	int HWShapeNr = GetShape(SS, ShapeNr);

	if(Shapes[HWShapeNr].isUsed == 1) SS->UploadShape(ShapeNr, HWShapeNr);

	return HWShapeNr;
}

void Helper::PutShape(int HWShapeNr)
{
	//printf("PS %d", HWShapeNr);
	if(Shapes[HWShapeNr].isUsed > 0) Shapes[HWShapeNr].isUsed--;
	else Shapes[HWShapeNr].isUsed = 0;
}

void Helper::Info(void)
{
	int j = 0;

	printf("Helper info:\nUsed sprites:");

	for(int i = 0; i < Nr_Of_Sprites; i++)
	{
		if(SpriteIsFree[i] != 0)
		{
			printf("F");
		}
		else
		{
			j++;
			printf("*");
		}
	}

	printf(" (%d)\n", j);

	j = 0;
	for(int i = 0; i < Nr_Of_Shapes; i++)
	{
		if(Shapes[i].isUsed != 0)
		{
			j++;
			printf("ShapeRAM:%03d Shape:%04d (%d)\n", i, Shapes[i].ShapeNr, Shapes[i].isUsed);
		}
	}

	printf("Used shapes:%d\n", j);
}

double Helper::GetAngle(float X1, float Y1, float X2, float Y2)
{
	if((X1 == X2) && (Y1 == Y2)) return 0;
	return atan2(Y1 - Y2, X1 - X2);
}

double Helper::GetDistance(float X1, float Y1, float X2, float Y2)
{
	return sqrt(((X1 - X2) * (X1 - X2)) + ((Y1 - Y2) * (Y1 - Y2)));
}
