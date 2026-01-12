#ifndef MUSICPLAYER_H
#define MUSICPLAYER_H

#include "Audio.h"
#include "HistoryManager.h"
#include "MusicLibrary.h"
#include "PlaybackQueue.h"
#include "Shuffle.h"

#include <windows.h> // Required for HANDLE, CRITICAL_SECTION
#include <atomic>

class MusicPlayer {
private:
  MusicLibrary library;
  PlaybackQueue queue;
  HistoryManager history;
  AudioEngine audio;
  ShuffleManager shuffle;

  Song currentSong;
  void playSongInternal(const Song& song);

  // Threading components
  static DWORD WINAPI MonitorPlaybackWrapper(LPVOID lpParam); // Wrapper for CreateThread
  void monitorPlayback(); // Instance method
  
  std::atomic<bool> isMonitoring;
  std::atomic<bool> stopThread;
  CRITICAL_SECTION playerMutex; // Use Windows Critical Section
  HANDLE monitorThread; // Use Windows HANDLE

public:
  MusicPlayer();
  ~MusicPlayer(); // Destructor to join thread
  void initialize(const std::string &folderPath);

  // Core Functions
  void playSongById(int id);
  void addSongToQueue(int id);
  void removeSongFromQueue(int id); // New: Wrapper for removing song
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
