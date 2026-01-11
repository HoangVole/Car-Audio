#include "Shuffle.h"

bool ShuffleManager::isSongPlayed(int id) {
  return playedSongIDs.find(id) != playedSongIDs.end();
}

void ShuffleManager::markAsPlayed(int id) { playedSongIDs.insert(id); }

void ShuffleManager::resetCycle() { playedSongIDs.clear(); }
