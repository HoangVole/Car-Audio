#include "MusicPlayer.h"
#include <iostream>
#include <queue> // For BFS
#include <set>   // For BFS visited

MusicPlayer::MusicPlayer() : currentSong{0, "", "", "", 0, ""} {}

void MusicPlayer::initialize(const std::string &folderPath) {
  library.loadSongsFromDirectory(folderPath);
  std::cout << "Library loaded. Total songs: " << library.getAllSongs().size()
            << "\n";
}

void MusicPlayer::setVolume(int volume) {
  audio.setVolume(volume);
  std::cout << "Volume set to " << volume << "%.\n";
}

void MusicPlayer::playSongById(int id) {
  Song *s = library.findSongByID(id);
  if (!s) {
    std::cout << "Song ID not found.\n";
    return;
  }

  // History Logic (Part 4.1)
  if (currentSong.id != 0) {
    history.addToHistory(currentSong);
  }

  currentSong = *s;
  std::cout << "Now Playing: " << currentSong.toString() << "\n";

  audio.play(currentSong.filePath);
  queue.addSong(currentSong);
}

void MusicPlayer::next() {
  // 1. Check Play Next Queue
  if (history.hasPlayNext()) {
    Song s = history.getNextMarkedSong();
    playSongById(s.id);
    return;
  }
  // 2. Check Standard Queue
  queue.playNext();
  if (!queue.isEmpty()) {
    Song s = queue.getCurrentSong();
    playSongById(s.id);
  } else {
    std::cout << "Queue empty.\n";
    audio.stop();
  }
}

void MusicPlayer::previous() {
  if (history.hasHistory()) {
    Song s = history.getPreviousSong();
    playSongById(s.id);
  }
}

// PART 4.2: BFS SMART PLAYLIST
void MusicPlayer::generateSmartPlaylist(int startSongID, int maxSize) {
  Song *startNode = library.findSongByID(startSongID);
  if (!startNode)
    return;

  std::queue<Song *> bfsQueue;
  std::set<int> visited;

  bfsQueue.push(startNode);
  visited.insert(startNode->id);
  queue.clear();

  std::cout << "Generating Smart Playlist for '" << startNode->title
            << "'...\n";

  int count = 0;
  while (!bfsQueue.empty() && count < maxSize) {
    Song *current = bfsQueue.front();
    bfsQueue.pop();

    queue.addSong(*current);
    count++;

    // Get Neighbors: Same Artist or Same Album
    std::vector<Song *> neighbors = library.getSongsByArtist(current->artist);
    std::vector<Song *> albumNeighbors =
        library.getSongsByAlbum(current->album);

    neighbors.insert(neighbors.end(), albumNeighbors.begin(),
                     albumNeighbors.end());

    for (Song *s : neighbors) {
      if (visited.find(s->id) == visited.end()) {
        visited.insert(s->id);
        bfsQueue.push(s);
      }
    }
  }
  queue.printQueue();
  playSongById(startNode->id);
}

void MusicPlayer::showLibrary() {
  for (const auto &s : library.getAllSongs()) {
    std::cout << s.toString() << "\n";
  }
}

// Simple wrappers
void MusicPlayer::pause() { audio.pause(); }
void MusicPlayer::resume() { audio.resume(); }