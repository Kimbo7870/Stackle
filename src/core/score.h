/*
 * score.h
 *
 *  Created on: Oct 21, 2025
 *      Author: jyeun
 *
 *      Keeps score
 */

#ifndef SRC_CORE_SCORE_H_
#define SRC_CORE_SCORE_H_


class Score {
public:
	int Score(int score = 0); // main constructor, default set to 0

	int getScore();
	int setScore();
	int addToScore();
	int subtractFromScore();

private:
	int score;
};


#endif /* SRC_CORE_SCORE_H_ */
