#include "MusicLibrary.h"
#include <cstring> // For strncmp
#include <filesystem>
#include <fstream> // For binary file reading
#include <iostream>


namespace fs = std::filesystem;

// Helper to clean nulls/spaces from fixed-width buffers
std::string cleanBuffer(char *buffer, size_t size) {
  std::string s(buffer, size);
  size_t nullPos = s.find('\0');
  if (nullPos != std::string::npos)
    s = s.substr(0, nullPos);
  while (!s.empty() && std::isspace(s.back()))
    s.pop_back();
  return s;
}

// === BINARY METADATA READER ===
void MusicLibrary::readID3v1Tags(Song &song) {
  std::ifstream file(song.filePath, std::ios::binary);
  if (!file.is_open())
    return;

  // Jump to the last 128 bytes of the file
  file.seekg(-128, std::ios::end);

  char header[3];
  file.read(header, 3);

  // Check if "TAG" is present
  if (std::strncmp(header, "TAG", 3) == 0) {
    char buffer[30];

    file.read(buffer, 30); // Title
    song.title = cleanBuffer(buffer, 30);

    file.read(buffer, 30); // Artist
    song.artist = cleanBuffer(buffer, 30);

    file.read(buffer, 30); // Album
    song.album = cleanBuffer(buffer, 30);
  }
  file.close();
}

void MusicLibrary::loadSongsFromDirectory(const std::string &directoryPath) {
  int idCounter = 1;
  songs.clear();

  try {
    for (const auto &entry : fs::directory_iterator(directoryPath)) {
      // Check for MP3/WAV extension
      std::string ext = entry.path().extension().string();
      // Simple tolower conversion
      for (auto &c : ext)
        c = tolower(c);

      if (ext == ".mp3" || ext == ".wav") {
        Song s;
        s.id = idCounter++;
        s.filePath = entry.path().string();

        // 1. Try to read real metadata
        readID3v1Tags(s);

        // 2. Fallback if empty (e.g., WAV file or no tag)
        if (s.title.empty()) {
          std::string filename = entry.path().stem().string();
          size_t dashPos = filename.find('-');
          if (dashPos != std::string::npos) {
            s.artist = filename.substr(0, dashPos);
            s.title = filename.substr(dashPos + 1);
          } else {
            s.title = filename;
            s.artist = "Unknown Artist";
          }
          s.album = "Unknown Album";
        }

        songs.push_back(s);
      }
    }
  } catch (const std::exception &e) {
    std::cerr << "Error loading directory: " << e.what() << "\n";
  }

  // Rebuild Indices
  songIndexByID.clear();
  songIndexByTitle.clear();
  artistIndex.clear();

  // Note: storing pointers to elements in 'songs' vector
  for (auto &song : songs) {
    songIndexByID[song.id] = &song;
    songIndexByTitle[song.title] = &song;
    artistIndex[song.artist].push_back(&song);
  }
}

const std::vector<Song> &MusicLibrary::getAllSongs() const { return songs; }

Song *MusicLibrary::findSongByID(int id) {
  auto it = songIndexByID.find(id);
  return (it != songIndexByID.end()) ? it->second : nullptr;
}

Song *MusicLibrary::findSongByTitle(const std::string &title) {
  auto it = songIndexByTitle.find(title);
  return (it != songIndexByTitle.end()) ? it->second : nullptr;
}

std::vector<Song *>
MusicLibrary::getSongsByArtist(const std::string &artist) const {
  if (artistIndex.count(artist))
    return artistIndex.at(artist);
  return {};
}

std::vector<Song *>
MusicLibrary::getSongsByAlbum(const std::string &album) const {
  // Simple linear search since explicit index wasn't required for Album in Part
  // 2, but useful for Part 4 BFS.
  std::vector<Song *> result;
  for (const auto &s : songs) {
    if (s.album == album)
      result.push_back(const_cast<Song *>(&s));
  }
  return result;
}