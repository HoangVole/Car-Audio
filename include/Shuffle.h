#ifndef SHUFFLE
#define SHUFFLE
#include <algorithm>
#include <random>
#include <set>
#include <vector>
#include "Song.h"

class ShuffleManager {
private:
  // Justification: std::set provides O(log n) lookup to check if an ID exists.
  std::set<int> playedSongIDs;

public:
  bool isSongPlayed(int id);
  void markAsPlayed(int id);
  void resetCycle();
  
  // New method to implement the requested logic
  // Returns a shuffled list of songs, strictly respecting the played history.
  // If all songs in input have been played, it resets the cycle and returns a fresh shuffle of all input.
  std::vector<Song> getShuffledList(const std::vector<Song>& songs);

  // Helper to shuffle a vector
  template <typename T> void shuffleList(std::vector<T> &list) {
    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(list.begin(), list.end(), g);
  }
};

#endif