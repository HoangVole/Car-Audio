#ifndef HISTORYMANAGER_H
#define HISTORYMANAGER_H

#include "Song.h"
#include <queue>
#include <stack>


class HistoryManager {
private:
  std::stack<Song> historyStack;  // LIFO for "Back"
  std::queue<Song> playNextQueue; // FIFO for "Play Next"

public:
  void addToHistory(const Song &song);
  Song getPreviousSong();
  bool hasHistory() const;

  void addToPlayNext(const Song &song);
  Song getNextMarkedSong();
  bool hasPlayNext() const;
};

#endif