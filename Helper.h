/*
 * Helper.h
 *
 *  Created on: May 10, 2015
 *      Author: jonas
 */

#ifndef HELPER_H_
#define HELPER_H_

#define Nr_Of_Sprites 27
#define Nr_Of_Shapes 255

class Helper
{
public:

	static bool SpriteIsFree[Nr_Of_Sprites];
	static bool ShapeIsFree[Nr_Of_Shapes];

	static void Init(void);

	static int GetSprite(void);
	static void PutSprite(int SpriteNr);

	static int GetShape(void);
	static void PutShape(int ShapeNr);

};

#endif /* HELPER_H_ */
