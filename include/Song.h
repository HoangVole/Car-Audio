#ifndef Song_H
#define Song_H
#include <string>
struct Song {
  int id;
  std::string album;
  std::string title;
  std::string artist;
  int duration;         // duration in seconds
  std::string filePath; // Path to real file on disk

  // Helper to return a formatted string for display
  std::string toString() const {
    return std::to_string(id) + ". " + title + " - " + artist + " [" + album +"]";
  }
};

#endif
