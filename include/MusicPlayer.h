#ifndef MUSICPLAYER_H
#define MUSICPLAYER_H

#include "Audio.h"
#include "HistoryManager.h"
#include "MusicLibrary.h"
#include "PlaybackQueue.h"
#include "Shuffle.h"


class MusicPlayer {
private:
  MusicLibrary library;
  PlaybackQueue queue;
  HistoryManager history;
  AudioEngine audio;
  ShuffleManager shuffle;

  Song currentSong;
  void playSongInternal(const Song& song);

public:
  MusicPlayer();
  void initialize(const std::string &folderPath);

  // Core Functions
  void playSongById(int id);
  void addSongToQueue(int id);
  void next();
  void previous();
  void shuffleQueue();
  void pause();
  void resume();

  // The requested Volume function
  void setVolume(int volume);

  // The requested BFS Smart Playlist function
  void generateSmartPlaylist(int startSongID, int maxSize);

  void showLibrary();
  void showQueue() { queue.printQueue(); }
  void searchSongs(const std::string& query);
  void findAndShowSong(int id);
};

#endif
