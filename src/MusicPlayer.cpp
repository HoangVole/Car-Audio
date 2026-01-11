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

// Helper for internal playback logic (updates history, audio, etc.)
// Does NOT manipulate the queue structure itself (assumes caller handles queue)
void MusicPlayer::playSongInternal(const Song& song) {
  // History Logic (Part 4.1)
  if (currentSong.id != 0) {
    history.addToHistory(currentSong);
  }

  currentSong = song;
  std::cout << "Now Playing: " << currentSong.toString() << "\n";
  audio.play(currentSong.filePath);
}

void MusicPlayer::playSongById(int id) {
  Song *s = library.findSongByID(id);
  if (!s) {
    std::cout << "Song ID not found.\n";
    return;
  }

  // User Action: Play specific song -> Clear queue, add this song, play it
  queue.clear();
  queue.addSong(*s);

  playSongInternal(*s);
}

void MusicPlayer::addSongToQueue(int id) {
    Song* s = library.findSongByID(id);
    if (!s) {
        std::cout << "Song ID not found.\n";
        return;
    }
    queue.addSong(*s);
    std::cout << "Added to queue: " << s->title << "\n";
}

void MusicPlayer::next() {
  // 1. Check Play Next Queue (History PlayNext feature)
  if (history.hasPlayNext()) {
    Song s = history.getNextMarkedSong();
    playSongInternal(s); // Just play it, don't mess with main queue
    return;
  }

  // 2. Check Standard Queue
  // The current song is usually at the front of the queue (or just finished).
  // We pop it to get to the next one.
  queue.playNext();

  if (!queue.isEmpty()) {
    Song s = queue.getCurrentSong();
    playSongInternal(s);
  } else {
    std::cout << "Queue empty.\n";
    audio.stop();
  }
}

void MusicPlayer::previous() {
  if (history.hasHistory()) {
    Song s = history.getPreviousSong();
    // For previous, we typically just play it.
    // Complexity: Should we restore the queue?
    // For now, just play the song directly.
    playSongInternal(s);
  }
}

void MusicPlayer::shuffleQueue() {
    queue.shuffleQueue();
    std::cout << "Queue shuffled!\n";
    queue.printQueue();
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

void MusicPlayer::searchSongs(const std::string& query) {
    std::cout << "Searching for '" << query << "'...\n";
    auto results = library.searchSongs(query);
    if (results.empty()) {
        std::cout << "No matching songs found.\n";
    } else {
        std::cout << "Found " << results.size() << " match(es):\n";
        for (const auto* s : results) {
            std::cout << s->toString() << "\n";
        }
    }
}

void MusicPlayer::findAndShowSong(int id) {
    Song* s = library.findSongByID(id);
    if (s) {
        std::cout << "Found: " << s->toString() << "\n";
    } else {
        std::cout << "Song with ID " << id << " not found.\n";
    }
}

// Simple wrappers
void MusicPlayer::pause() { audio.pause(); }
void MusicPlayer::resume() { audio.resume(); }
