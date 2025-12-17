#include "../datastructures/LinkedList.h"
#include "../filehandling/FileManager.h"
#include <cstring>

// Global question list
QuestionList g_questions;

void loadQuestionsFromFile() {
    g_questions.clear();
    FileManager::loadQuestions("data/questions.txt", g_questions);
}

void saveQuestionsToFile() {
    FileManager::saveQuestions("data/questions.txt", g_questions);
}

bool addQuestion(const Question& q) {
    // Check if ID already exists
    if (g_questions.find(q.id)) return false;
    g_questions.insert(q);
    return true;
}

bool deleteQuestion(int id) {
    return g_questions.remove(id);
}