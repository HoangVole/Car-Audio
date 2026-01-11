#ifndef MUSICLIBRARY_H
#define MUSICLIBRARY_H

#include "Song.h"
#include <map>
#include <string>
#include <unordered_map>
#include <vector>


class MusicLibrary {
private:
  // PART 1: Main Storage (std::vector)
  // PART 1: Storing the main library
  // Justification: std::vector provides fast random access (O(1)) and efficient
  // memory layout. Since the library is loaded once at startup, we don't need
  // efficient insertions/deletions.
  std::vector<Song> songs;

  // PART 2: Fast Lookups
  std::unordered_map<int, Song *> songIndexByID;  // O(1) Search
  std::map<std::string, Song *> songIndexByTitle; // Sorted Search
  std::unordered_map<std::string, std::vector<Song *>> artistIndex; // Advanced

  // Helper to read ID3v1 tags from binary file
  void readID3v1Tags(Song &song);
  void readID3v2Tags(Song &song);

public:
  void loadSongsFromDirectory(const std::string &directoryPath);
  const std::vector<Song> &getAllSongs() const;

  Song *findSongByID(int id);
  Song *findSongByTitle(const std::string &title);
  std::vector<Song *> getSongsByArtist(const std::string &artist) const;

  // Search by substring (Title or Artist, Case-Insensitive)
  std::vector<Song *> searchSongs(const std::string &query) const;

  // Helper for BFS (Part 4)
  std::vector<Song *> getSongsByAlbum(const std::string &album) const;
};

#endif
