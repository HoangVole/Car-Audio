#include "PlaybackQueue.h"
#include <vector>
#include <algorithm>
#include <random>

void PlaybackQueue::addSong(const Song &song) { 
    bool wasEmpty = queue.empty();
    queue.push_back(song); 
    if (wasEmpty) {
        currentTrack = queue.begin();
    }
}

void PlaybackQueue::addSongToFront(const Song &song) {
    // Remove existing instances of the song to ensure uniqueness
    for (auto it = queue.begin(); it != queue.end(); ) {
        if (it->id == song.id) {
            if (it == currentTrack) {
                it = queue.erase(it);
                currentTrack = it;
            } else {
                it = queue.erase(it);
            }
        } else {
            ++it;
        }
    }

    queue.push_front(song);
    // Explicitly set current track to this new song
    currentTrack = queue.begin();
}

void PlaybackQueue::removeSong(int songID) {
    for (auto it = queue.begin(); it != queue.end(); ) {
        if (it->id == songID) {
            if (it == currentTrack) {
                // If removing current song, move to next first to keep flow valid
                it = queue.erase(it);
                currentTrack = it; // Update currentTrack to next valid element
            } else {
                it = queue.erase(it);
            }
            std::cout << "Song removed from queue.\n";
            return;
        } else {
            ++it;
        }
    }
    std::cout << "Song ID not found in queue.\n";
}

void PlaybackQueue::clear() { 
    queue.clear(); 
    currentTrack = queue.end();
}

bool PlaybackQueue::isEmpty() const { return queue.empty(); }

bool PlaybackQueue::hasCurrent() const {
    return currentTrack != queue.end();
}

bool PlaybackQueue::contains(int songID) const {
    for (const auto& song : queue) {
        if (song.id == songID) {
            return true;
        }
    }
    return false;
}

Song PlaybackQueue::getCurrentSong() {
  if (hasCurrent())
    return *currentTrack;
  return {};
}

void PlaybackQueue::playNext() {
  if (hasCurrent()) {
    ++currentTrack;
  }
}

bool PlaybackQueue::hasPrevious() const {
    return !queue.empty() && currentTrack != queue.begin();
}

void PlaybackQueue::playPrevious() {
    if (hasPrevious()) {
        --currentTrack;
    }
}

void PlaybackQueue::printQueue() {
  std::cout << "--- Current Queue ---\n";
  for (auto it = queue.begin(); it != queue.end(); ++it) {
    std::cout << (it == currentTrack ? "> " : "  ") << it->toString() << "\n";
  }
  std::cout << "---------------------\n";
}

bool PlaybackQueue::isShuffleActive() const {
    return shuffleActive;
}

void PlaybackQueue::onSongPlayed(int id) {
    if (shuffleActive) {
        shuffleManager.markAsPlayed(id);
    }
}

void PlaybackQueue::toggleShuffle() {
    shuffleActive = !shuffleActive;
    
    if (!shuffleActive) {
        std::cout << "Shuffle Mode: OFF\n";
        // Optional: Revert to original order? 
        // For now, we leave the order as is, just disabled smart shuffle logic for future.
    } else {
        std::cout << "Shuffle Mode: ON\n";
        
        // 1. Identify "future" songs (songs after currentTrack)
        std::vector<Song> futureSongs;
        auto it = queue.begin();
        
        // If queue is empty, nothing to do
        if (queue.empty()) return;

        // If currentTrack is valid, start capturing from next
        if (currentTrack != queue.end()) {
            it = std::next(currentTrack);
        } else {
            // If currentTrack is end, maybe we are at start or finished?
            // If finished, we reshuffle everything?
            // Let's assume we reshuffle everything if finished or not started
            it = queue.begin(); 
        }

        // Copy future songs
        while(it != queue.end()) {
            futureSongs.push_back(*it);
            it++;
        }

        // 2. Shuffle them using Manager (respecting history)
        std::vector<Song> shuffled = shuffleManager.getShuffledList(futureSongs);

        // 3. Replace future songs in the list
        // Erase old future songs
        if (currentTrack != queue.end()) {
            queue.erase(std::next(currentTrack), queue.end());
        } else {
            queue.clear(); // If we were at end, clearing is same
            currentTrack = queue.end(); // Re-establish valid iterator if needed
                                        // Wait, if queue.clear(), currentTrack becomes invalid if it was pointing to something. 
                                        // checking logic: if currentTrack == end, queue.erase(begin, end) clears all.
                                        // We need to be careful not to invalidate currentTrack if it is pointing to a song.
            if (!queue.empty()) { // Should be unreachable if currentTrack == end check above implies emptiness or end
                 queue.erase(queue.begin(), queue.end());
            }
        }
        
        // Append new shuffled songs
        for (const auto& s : shuffled) {
            queue.push_back(s);
        }
        
        // If we were at end (finished), set currentTrack to beginning of new stuff
        if (currentTrack == queue.end() && !queue.empty()) {
            currentTrack = queue.begin();
        }

        printQueue();
    }
}

void PlaybackQueue::shuffleQueue() {
    // Legacy support or direct random shuffle
    toggleShuffle(); // Map to new logic for consistency if called
}

