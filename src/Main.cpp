#include "MusicPlayer.h"
#include <iostream>
#include <limits>

int main() {
    MusicPlayer player;

    // Relative path to "music" folder
    std::string path = "music";


    std::cout << "Loading music from: " << path << "\n";
    player.initialize(path);

    bool running = true;
    while (running) {
        int choice;
        std::cout << "\n=== MENU ===\n";
        std::cout << "1. Library\n";
        std::cout << "2. Find Song\n";
        std::cout << "3. PlaybackQueue\n";
        std::cout << "4. Add Song to Queue\n";
        std::cout << "5. Shuffle \n";
        std::cout << "6. Smart Playlist\n";
        std::cout << "7. Play song\n";
        std::cout << "8. Next\n";
        std::cout << "9. Previous\n";
        std::cout << "10. Set Volume\n";
        std::cout << "11. Exit\n";
        std::cout << "12. Remove Song from Queue\n";
        std::cout << "13. Pause\n";
        std::cout << "14. Resume\n";
        std::cout << "Select: ";
        std::cin >> choice;

        if(std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        switch(choice) {
            case 1: player.showLibrary(); break;
            case 7: {
                int id;
                std::cout << "ID: "; std::cin >> id;
                player.playSongById(id);
                break;
            }
            case 6: {
                int id, size;
                std::cout << "Start ID: "; std::cin >> id;
                std::cout << "Size: "; std::cin >> size;
                player.generateSmartPlaylist(id, size);
                break;
            }
            case 8: player.next(); break;
            case 9: player.previous(); break;
            case 10: {
                int vol;
                std::cout << "Volume (0-100): "; std::cin >> vol;
                player.setVolume(vol);
                break;
            }
            case 11: std::cout << "Exiting...\n"; running = false; break;
            case 5: player.shuffleQueue(); break;
            case 4: {
                int id;
                std::cout << "ID to Add: "; std::cin >> id;
                player.addSongToQueue(id);
                break;
            }
            case 12: {
                int id;
                std::cout << "ID to Remove: "; std::cin >> id;
                player.removeSongFromQueue(id);
                break;
            }
            case 13: player.pause(); break;
            case 14: player.resume(); break;
            case 3: player.showQueue(); break;
            case 2: {
                int subChoice;
                std::cout << "Find by:\n1. ID\n2. Name/Artist\nChoice: ";
                std::cin >> subChoice;

                if (subChoice == 1) {
                    int id;
                    std::cout << "Enter ID: "; std::cin >> id;
                    player.findAndShowSong(id);
                 } else if (subChoice == 2) {
                    std::string q;
                    std::cout << "Enter text: ";
                    std::cin.ignore();
                    std::getline(std::cin, q);
                    player.searchSongs(q);
                 }
                 break;
            }
        }
    }
    return 0;
}
