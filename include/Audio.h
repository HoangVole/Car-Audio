#ifndef AUDIO_H
#define AUDIO_H

#include <string>

class AudioEngine {
private:
  int currentVolume; // Stores volume (0-1000) so it persists between songs

public:
  AudioEngine();
  void play(const std::string &filePath);
  void stop();
  void pause();
  void resume();

  // Set volume from 0 to 100
  void setVolume(int level);

  // Get current playback status (playing, stopped, paused)
  std::string getStatus();
};

#endif