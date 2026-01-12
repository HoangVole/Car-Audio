#include "Audio.h"
#include <iostream>
#include <windows.h> // Required for mciSendString


AudioEngine::AudioEngine() : currentVolume(1000) {
  // Default to max volume (1000 is max in MCI)
}

void AudioEngine::play(const std::string &filePath) {
  stop(); // Always close previous file first

  // command: open "C:/Music/Song.mp3" type mpegvideo alias mp3
  std::string command = "open \"" + filePath + "\" type mpegvideo alias mp3";
  mciSendStringA(command.c_str(), NULL, 0, NULL);

  // command: play mp3
  mciSendStringA("play mp3", NULL, 0, NULL);

  // CRITICAL FIX: Restore volume immediately after opening new file
  // MCI resets volume when a file is closed, so we must re-apply it.
  std::string volCommand =
      "setaudio mp3 volume to " + std::to_string(currentVolume);
  mciSendStringA(volCommand.c_str(), NULL, 0, NULL);
}

void AudioEngine::stop() { mciSendStringA("close mp3", NULL, 0, NULL); }

void AudioEngine::pause() { mciSendStringA("pause mp3", NULL, 0, NULL); }

void AudioEngine::resume() { mciSendStringA("resume mp3", NULL, 0, NULL); }

void AudioEngine::setVolume(int level) {
  // Clamp input between 0 and 100
  if (level < 0)
    level = 0;
  if (level > 100)
    level = 100;

  // Convert to MCI scale (0 to 1000)
  currentVolume = level * 10;

  // Apply immediately if a song is currently loaded
  std::string command =
      "setaudio mp3 volume to " + std::to_string(currentVolume);
  mciSendStringA(command.c_str(), NULL, 0, NULL);
}

std::string AudioEngine::getStatus() {
    char status[128];
    mciSendStringA("status mp3 mode", status, sizeof(status), NULL);
    return std::string(status);
}