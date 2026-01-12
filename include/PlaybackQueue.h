#ifndef PLAYBACKQUEUE_H
#define PLAYBACKQUEUE_H

#include "Song.h"
#include "Shuffle.h"
#include <iostream>
#include <list>


class PlaybackQueue {
private:
  std::list<Song> queue;
  std::list<Song>::iterator currentTrack; // Tracks current position

public:
  PlaybackQueue() { currentTrack = queue.end(); }

  void addSong(const Song &song);
  void addSongToFront(const Song &song); // New: For playing song immediately
  void removeSong(int songID);           // New: Remove specific song
  
  void clear();
  bool isEmpty() const;
  bool hasCurrent() const;               // New: Check if currentTrack is valid
  bool contains(int songID) const;       // New: Check if song is in queue
  
  Song getCurrentSong();
  void playNext();                       // Advance iterator
  void playPrevious();                   // New: Move iterator back
  bool hasPrevious() const;              // New: Check if we can move back
  void toggleShuffle();                  // New: On/Off switch for shuffle
  bool isShuffleActive() const;          // New: Check state
  void shuffleQueue(); // Keep for legacy or implementation
  void printQueue();
  void onSongPlayed(int id); // New: Notify shuffle manager

private:
    ShuffleManager shuffleManager;
    bool shuffleActive = false;
};

#endif
