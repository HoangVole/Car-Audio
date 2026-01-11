#include "PlaybackQueue.h"
#include <vector>
#include <algorithm>
#include <random>

void PlaybackQueue::addSong(const Song &song) { queue.push_back(song); }

void PlaybackQueue::clear() { queue.clear(); }

bool PlaybackQueue::isEmpty() const { return queue.empty(); }

Song PlaybackQueue::getCurrentSong() {
  if (!queue.empty())
    return queue.front();
  return {};
}

void PlaybackQueue::playNext() {
  if (!queue.empty()) {
    queue.pop_front();
  }
}

void PlaybackQueue::printQueue() {
  std::cout << "--- Current Queue ---\n";
  for (const auto &s : queue) {
    std::cout << s.toString() << "\n";
  }
  std::cout << "---------------------\n";
}

void PlaybackQueue::shuffleQueue() {
    if (queue.empty()) return;

    // 1. Copy to vector for random access
    std::vector<Song> tempVector(queue.begin(), queue.end());

    // 2. Shuffle using Mersenne Twister
    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(tempVector.begin(), tempVector.end(), g);

    // 3. Rebuild List
    queue.assign(tempVector.begin(), tempVector.end());
}
