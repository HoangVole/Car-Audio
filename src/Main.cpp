#include "MusicPlayer.h"
#include <iostream>
#include <limits>

int main() {
  MusicPlayer player;

  std::string path;
  std::cout << "Enter Music Folder Path (use / slashes): ";
  std::getline(std::cin, path);

  player.initialize(path);

  int choice = 0;
  while (choice != 9) {
    std::cout << "\n=== MENU ===\n";
    std::cout << "1. Show Library\n";
    std::cout << "2. Play ID\n";
    std::cout << "3. Smart Playlist (BFS)\n";
    std::cout << "4. Next\n";
    std::cout << "5. Previous\n";
    std::cout << "6. Set Volume\n";
    std::cout << "9. Exit\n";
    std::cout << "Select: ";
    std::cin >> choice;

    if (std::cin.fail()) {
      std::cin.clear();
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      continue;
    }

    switch (choice) {
    case 1:
      player.showLibrary();
      break;
    case 2: {
      int id;
      std::cout << "ID: ";
      std::cin >> id;
      player.playSongById(id);
      break;
    }
    case 3: {
      int id, size;
      std::cout << "Start ID: ";
      std::cin >> id;
      std::cout << "Size: ";
      std::cin >> size;
      player.generateSmartPlaylist(id, size);
      break;
    }
    case 4:
      player.next();
      break;
    case 5:
      player.previous();
      break;
    case 6: {
      int vol;
      std::cout << "Volume (0-100): ";
      std::cin >> vol;
      player.setVolume(vol);
      break;
    }
    case 9:
      std::cout << "Exiting...\n";
      break;
    }
  }
  return 0;
}