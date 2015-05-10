/*
 * Helper.h
 *
 *  Created on: May 10, 2015
 *      Author: jonas
 */

#ifndef HELPER_H_
#define HELPER_H_

#define NrOfSprites 27
#define NrOfShapes 255

class Helper
{
public:

	static bool SpriteIsFree[NrOfSprites];
	static bool ShapeIsFree[NrOfShapes];

	static void Init(void);

	static int GetSprite(void);
	static void PutSprite(int SpriteNr);

	static int GetShape(void);
	static void PutShape(int ShapeNr);

};

#endif /* HELPER_H_ */
