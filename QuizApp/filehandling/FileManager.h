#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include "../datastructures/LinkedList.h"
#include "../datastructures/BST.h"

namespace FileManager {
    void saveQuestions(const char* filename, QuestionList& list);
    void loadQuestions(const char* filename, QuestionList& list);
    void saveScores(const char* filename, LeaderboardBST& leaderboard);
    void loadScores(const char* filename, LeaderboardBST& leaderboard);
}

#endif
