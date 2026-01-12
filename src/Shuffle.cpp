#include "Shuffle.h"

bool ShuffleManager::isSongPlayed(int id) {
  return playedSongIDs.find(id) != playedSongIDs.end();
}

void ShuffleManager::markAsPlayed(int id) { playedSongIDs.insert(id); }

void ShuffleManager::resetCycle() { playedSongIDs.clear(); }

std::vector<Song> ShuffleManager::getShuffledList(const std::vector<Song> &songs) {
    if (songs.empty()) {
        return {};
    }

    // Filter songs that have not been played yet
    std::vector<Song> unplayed;
    for (const auto& s : songs) {
        if (!isSongPlayed(s.id)) {
            unplayed.push_back(s);
        }
    }

    // If all songs have been played (or unplayed is empty), reset cycle and use all songs
    if (unplayed.empty()) {
        resetCycle();
        unplayed = songs;
    }

    // Shuffle the result
    shuffleList(unplayed);

    return unplayed;
}
