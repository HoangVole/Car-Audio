#ifndef SHUFFLE
#define SHUFFLE
#include <algorithm>
#include <random>
#include <set>
#include <vector>


class ShuffleManager {
private:
  // Justification: std::set provides O(log n) lookup to check if an ID exists.
  std::set<int> playedSongIDs;

public:
  bool isSongPlayed(int id);
  void markAsPlayed(int id);
  void resetCycle();

  // Helper to shuffle a vector
  template <typename T> void shuffleList(std::vector<T> &list) {
    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(list.begin(), list.end(), g);
  }
};

#endif