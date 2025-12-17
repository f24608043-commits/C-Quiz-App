#ifndef QUESTIONMANAGER_H
#define QUESTIONMANAGER_H

#include "../models/Question.h"
#include "../datastructures/LinkedList.h"

void loadQuestionsFromFile();
void saveQuestionsToFile();
bool addQuestion(const Question& q);
bool deleteQuestion(int id);

// Depending on usage, might need to extern g_questions, but functions cover access mostly
extern QuestionList g_questions;

#endif
