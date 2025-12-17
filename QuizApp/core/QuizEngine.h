#ifndef QUIZENGINE_H
#define QUIZENGINE_H

#include "../datastructures/LinkedList.h"
#include "../models/Question.h"

int getQuestionCount();
Question* getQuestionByIndex(int index);
void submitQuiz(const char* studentName, QNode* answers, int total);
int calculateScore(QNode* selectedAnswers, int count);

#endif
