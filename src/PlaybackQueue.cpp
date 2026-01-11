#include "PlaybackQueue.h"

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