#include "HistoryManager.h"

void HistoryManager::addToHistory(const Song &song) { historyStack.push(song); }

Song HistoryManager::getPreviousSong() {
  if (historyStack.empty())
    return {};
  Song s = historyStack.top();
  historyStack.pop();
  return s;
}

bool HistoryManager::hasHistory() const { return !historyStack.empty(); }

void HistoryManager::addToPlayNext(const Song &song) {
  playNextQueue.push(song);
}

Song HistoryManager::getNextMarkedSong() {
  if (playNextQueue.empty())
    return {};
  Song s = playNextQueue.front();
  playNextQueue.pop();
  return s;
}

bool HistoryManager::hasPlayNext() const { return !playNextQueue.empty(); }