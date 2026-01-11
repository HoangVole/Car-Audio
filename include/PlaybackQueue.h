#ifndef PLAYBACKQUEUE_H
#define PLAYBACKQUEUE_H

#include "Song.h"
#include <iostream>
#include <list>


class PlaybackQueue {
private:
  std::list<Song> queue;
  // Justification: std::list allows efficient insertion/deletion in the middle
  // (O(1)) without invalidating iterators/pointers to other elements.

public:
  void addSong(const Song &song);
  void clear();
  bool isEmpty() const;
  Song getCurrentSong();
  void playNext();
  void shuffleQueue();
  void printQueue();
};

#endif
