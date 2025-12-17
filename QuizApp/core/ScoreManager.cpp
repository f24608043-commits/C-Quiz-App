// Just forwards to BST — logic in BST.h
// Could expand later (e.g., load scores on startup)
#include "../datastructures/BST.h"
#include "../filehandling/FileManager.h"

LeaderboardBST g_globalLeaderboard;

void initializeLeaderboard() {
    FileManager::loadScores("data/scores.txt", g_globalLeaderboard);
}