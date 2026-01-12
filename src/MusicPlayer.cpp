#include "MusicPlayer.h"
#include <iostream>
#include <queue> // For BFS
#include <set>   // For BFS visited
#include <windows.h> // Ensure Windows.h is available

// Wrapper function to bridge C-style ThreadProc with C++ member function
DWORD WINAPI MusicPlayer::MonitorPlaybackWrapper(LPVOID lpParam) {
    MusicPlayer* player = static_cast<MusicPlayer*>(lpParam);
    player->monitorPlayback();
    return 0;
}

MusicPlayer::MusicPlayer() 
    : currentSong{0, "", "", "", 0, ""}, 
      isMonitoring(false), 
      stopThread(false) 
{
    // Initialize Critical Section (Mutex substitution)
    InitializeCriticalSection(&playerMutex);

    // Start background thread using Windows API
    monitorThread = CreateThread(
        NULL,                   // default security attributes
        0,                      // use default stack size  
        MonitorPlaybackWrapper, // thread function name
        this,                   // argument to thread function 
        0,                      // use default creation flags 
        NULL);                  // returns the thread identifier 
}

MusicPlayer::~MusicPlayer() {
    stopThread = true;
    
    // Wait for thread to finish
    if (monitorThread) {
        WaitForSingleObject(monitorThread, INFINITE);
        CloseHandle(monitorThread);
    }
    
    // Cleanup Critical Section
    DeleteCriticalSection(&playerMutex);
}

void MusicPlayer::monitorPlayback() {
    while (!stopThread) {
        if (isMonitoring) {
            std::string status = audio.getStatus();
            
            // Note: MCI returns "stopped" when finished.
            if (status.find("stopped") != std::string::npos) {
                 
                 // Previously we had duplication here. Now cleaned up.
                 
                 // Lock critical section
                 EnterCriticalSection(&playerMutex);
                 
                 // Check again inside lock if needed, but 'isMonitoring' is atomic.
                 // However, we want to prevent multiple triggers.
                 bool wasMonitoring = isMonitoring.exchange(false);
                 
                 LeaveCriticalSection(&playerMutex);

                 if (wasMonitoring) {
                    std::cout << "\n[Auto-Advance] Song finished. Playing next...\n";
                    next(); 
                 }
            }
        }
        Sleep(200); // Windows API Sleep (milliseconds)
    }
}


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
  
  // Notify Shuffle Manager
  queue.onSongPlayed(currentSong.id);

  // Enable monitoring for auto-advance
  isMonitoring = true;
}

void MusicPlayer::playSongById(int id) {
  Song *s = library.findSongByID(id);
  if (!s) {
    std::cout << "Song ID not found.\n";
    return;
  }

  // FIX: Clear queue logic
  if (queue.contains(id)) {
      // If already in queue, just move to front (or play it)
      queue.addSongToFront(*s);
  } else {
      // If NOT in queue, clear everything and start fresh
      queue.clear();
      queue.addSong(*s);
  }
  
  // Implicitly, addSong or addSongToFront sets currentTrack
  playSongInternal(queue.getCurrentSong());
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

void MusicPlayer::removeSongFromQueue(int id) {
    queue.removeSong(id);
}

void MusicPlayer::next() {
  // 1. Check Play Next Queue (History PlayNext feature)
  if (history.hasPlayNext()) {
    Song s = history.getNextMarkedSong();
    playSongInternal(s); 
    return;
  }

  // 2. Check Standard Queue
  queue.playNext(); // Advance iterator

  if (queue.hasCurrent()) {
    Song s = queue.getCurrentSong();
    playSongInternal(s);
  } else {
    std::cout << "Queue finished.\n";
    audio.stop();
    isMonitoring = false; // Stop monitoring since nothing is playing
  }
}

void MusicPlayer::previous() {
    // 1. Check if we can go back in the current PlaybackQueue
    if (queue.hasPrevious()) {
        queue.playPrevious();
        Song s = queue.getCurrentSong();
        playSongInternal(s);
    } else {
        // If no previous song, restart current song
        if (currentSong.id != 0) {
            std::cout << "Restarting current song...\n";
            playSongInternal(currentSong);
        }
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
  // Start playing from the beginning of the generated queue
  if (queue.hasCurrent()) {
      playSongInternal(queue.getCurrentSong());
  }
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
void MusicPlayer::pause() { 
    audio.pause(); 
    isMonitoring = false; // Don't auto-advance when paused
}
void MusicPlayer::resume() { 
    audio.resume(); 
    isMonitoring = true; // Resume monitoring
}
