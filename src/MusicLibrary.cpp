#include "MusicLibrary.h"
#include <windows.h> // REPLACEMENT for <filesystem>
#include <fstream>
#include <cstring>
#include <iostream>
#include <algorithm> // for std::transform

// Helper: Clean ID3 tags
std::string cleanBuffer(char* buffer, size_t size) {
    std::string s(buffer, size);
    size_t nullPos = s.find('\0');
    if (nullPos != std::string::npos) s = s.substr(0, nullPos);
    while (!s.empty() && std::isspace(s.back())) s.pop_back();
    return s;
}

// Helper to decode Synchsafe Integers (used in ID3v2 tag size)
int decodeSynchsafe(unsigned char* bytes) {
    return (bytes[0] << 21) | (bytes[1] << 14) | (bytes[2] << 7) | bytes[3];
}

// Helper to decode normal Big Endian Integers (used in Frames)
int decodeBigEndian(unsigned char* bytes) {
    return (bytes[0] << 24) | (bytes[1] << 16) | (bytes[2] << 8) | bytes[3];
}

// Convert UTF-16BE (with BOM) or UTF-16LE to std::string (ANSI/UTF-8 based on system)
std::string convertUTF16ToAsString(const char* data, int size) {
    if (size < 2) return "";

    // Check BOM
    bool bigEndian = true;
    int startOffset = 0;
    if ((unsigned char)data[0] == 0xFE && (unsigned char)data[1] == 0xFF) {
        bigEndian = true;
        startOffset = 2;
    } else if ((unsigned char)data[0] == 0xFF && (unsigned char)data[1] == 0xFE) {
        bigEndian = false;
        startOffset = 2;
    }

    // Copy to WCHAR buffer (swapping bytes if BE)
    std::wstring wstr;
    for (int i = startOffset; i < size; i += 2) {
        if (i + 1 >= size) break;
        wchar_t wc;
        if (bigEndian) {
            wc = ((unsigned char)data[i] << 8) | (unsigned char)data[i+1];
        } else {
            wc = ((unsigned char)data[i+1] << 8) | (unsigned char)data[i];
        }
        if (wc == 0) break; // Null terminator
        wstr += wc;
    }

    if (wstr.empty()) return "";

    // Convert wstring to std::string (System locale)
    int len = WideCharToMultiByte(CP_ACP, 0, wstr.c_str(), -1, NULL, 0, NULL, NULL);
    if (len <= 0) return "";

    std::string result(len - 1, '\0'); // -1 specifically because WideCharToMultiByte includes null terminator in length
    WideCharToMultiByte(CP_ACP, 0, wstr.c_str(), -1, &result[0], len, NULL, NULL);
    return result;
}

void MusicLibrary::readID3v2Tags(Song& song) {
    std::ifstream file(song.filePath, std::ios::binary);
    if (!file.is_open()) return;

    // 1. Read Header (10 bytes)
    unsigned char header[10];
    file.read((char*)header, 10);

    if (std::strncmp((char*)header, "ID3", 3) != 0) return;

    int majorVersion = header[3];
    int tagSize = decodeSynchsafe(&header[6]);

    // We only support ID3v2.3 and ID3v2.4 roughly
    if (majorVersion < 3) return;

    int currentPos = 10;
    while (currentPos < tagSize) {
        unsigned char frameHeader[10];
        file.read((char*)frameHeader, 10);
        currentPos += 10;

        // Frame ID (4 chars)
        if (frameHeader[0] == 0) break; // Padding reached
        std::string frameID((char*)frameHeader, 4);

        int frameSize = decodeBigEndian(&frameHeader[4]);

        // Safety check
        if (frameSize <= 0 || frameSize > tagSize) break;

        // Read Frame Content
        std::vector<char> content(frameSize);
        file.read(content.data(), frameSize);
        currentPos += frameSize;

        // Parse Content based on encoding byte
        // content[0] is encoding: 0=ISO-8859-1, 1=UTF-16 with BOM, 2=UTF-16BE, 3=UTF-8
        std::string textValue = "";
        int encoding = content[0];

        if (encoding == 0 || encoding == 3) {
            // ISO-8859-1 or UTF-8 (just treat as string for now, usually compatible)
            // Skip encoding byte
             size_t len = 0;
             // Find null terminator
             for(size_t i=1; i < content.size(); i++) {
                 if(content[i] == 0) break;
                 len++;
             }
             textValue = std::string(content.data() + 1, len);
        } else if (encoding == 1 || encoding == 2) {
             textValue = convertUTF16ToAsString(content.data() + 1, frameSize - 1);
        }

        if (!textValue.empty()) {
            if (frameID == "TIT2") song.title = textValue;
            else if (frameID == "TPE1") song.artist = textValue;
            else if (frameID == "TALB") song.album = textValue;
        }
    }
}

void MusicLibrary::readID3v1Tags(Song& song) {
    std::ifstream file(song.filePath, std::ios::binary);
    if (!file.is_open()) return;

    file.seekg(-128, std::ios::end);
    char header[3];
    file.read(header, 3);

    if (std::strncmp(header, "TAG", 3) == 0) {
        char buffer[30];
        file.read(buffer, 30); song.title = cleanBuffer(buffer, 30);
        file.read(buffer, 30); song.artist = cleanBuffer(buffer, 30);
        file.read(buffer, 30); song.album = cleanBuffer(buffer, 30);
    }
    file.close();
}

// === C++11 WINDOWS DIRECTORY SCANNER ===
void MusicLibrary::loadSongsFromDirectory(const std::string& directoryPath) {
    int idCounter = 1;
    songs.clear();

    // 1. Prepare search path (e.g., "music/*")
    std::string searchPath = directoryPath;
    if (searchPath.back() != '/' && searchPath.back() != '\\') {
        searchPath += "/";
    }
    std::string wildCardPath = searchPath + "*";

    WIN32_FIND_DATAA findData;
    HANDLE hFind = FindFirstFileA(wildCardPath.c_str(), &findData);

    if (hFind == INVALID_HANDLE_VALUE) {
        std::cerr << "[Error] Could not open directory: " << directoryPath << "\n";
        return;
    }

    do {
        // Skip directories (including "." and "..")
        if (findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            continue;
        }

        std::string filename = findData.cFileName;

        // Check Extension manually (since we don't have filesystem::extension)
        size_t dotPos = filename.find_last_of(".");
        if (dotPos != std::string::npos) {
            std::string ext = filename.substr(dotPos);
            // Convert to lower case
            std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);

            if (ext == ".mp3" || ext == ".wav") {
                Song s;
                s.id = idCounter++;
                // Construct full path
                s.filePath = searchPath + filename;

                // Try ID3v2 first (Most Accurate)
                readID3v2Tags(s);

                // Fallback to ID3v1 if empty
                if (s.title.empty()) {
                    readID3v1Tags(s);
                }

                // Fallback parsing from filename
                if (s.title.empty()) {
                    // Remove extension from filename for the title
                    std::string simpleName = filename.substr(0, dotPos);

                    size_t dashPos = simpleName.find('-');
                    if (dashPos != std::string::npos) {
                        s.artist = simpleName.substr(0, dashPos);
                        s.title = simpleName.substr(dashPos + 1);
                    } else {
                        s.title = simpleName;
                        s.artist = "Unknown Artist";
                    }
                    s.album = "Unknown Album";
                }

                // Final cleanup of whitespace (trim)
                while (!s.title.empty() && std::isspace(s.title.front())) s.title.erase(0, 1);
                while (!s.title.empty() && std::isspace(s.title.back())) s.title.pop_back();
                 while (!s.artist.empty() && std::isspace(s.artist.front())) s.artist.erase(0, 1);
                while (!s.artist.empty() && std::isspace(s.artist.back())) s.artist.pop_back();


                songs.push_back(s);
            }
        }

    } while (FindNextFileA(hFind, &findData) != 0);

    FindClose(hFind);

    // Rebuild Indices
    songIndexByID.clear();
    songIndexByTitle.clear();
    artistIndex.clear();

    for (auto& song : songs) {
        songIndexByID[song.id] = &song;
        songIndexByTitle[song.title] = &song;
        artistIndex[song.artist].push_back(&song);
    }
}

// ... Getters remain the same ...
const std::vector<Song>& MusicLibrary::getAllSongs() const { return songs; }

Song* MusicLibrary::findSongByID(int id) {
    auto it = songIndexByID.find(id);
    return (it != songIndexByID.end()) ? it->second : nullptr;
}

Song* MusicLibrary::findSongByTitle(const std::string& title) {
    auto it = songIndexByTitle.find(title);
    return (it != songIndexByTitle.end()) ? it->second : nullptr;
}

std::vector<Song*> MusicLibrary::getSongsByArtist(const std::string& artist) const {
    if (artistIndex.count(artist)) return artistIndex.at(artist);
    return {};
}

std::vector<Song *> MusicLibrary::searchSongs(const std::string &query) const {
    std::vector<Song *> result;
    if (query.empty()) return result;

    // Convert query to lower case for case-insensitive comparison
    std::string queryLower = query;
    std::transform(queryLower.begin(), queryLower.end(), queryLower.begin(), ::tolower);

    for(const auto& s : songs) {
        // Prepare Title lower
        std::string titleLower = s.title;
        std::transform(titleLower.begin(), titleLower.end(), titleLower.begin(), ::tolower);

        // Prepare Artist lower
        std::string artistLower = s.artist;
        std::transform(artistLower.begin(), artistLower.end(), artistLower.begin(), ::tolower);

        // Check substring
        if (titleLower.find(queryLower) != std::string::npos ||
            artistLower.find(queryLower) != std::string::npos) {
            result.push_back(const_cast<Song*>(&s));
        }
    }
    return result;
}

std::vector<Song*> MusicLibrary::getSongsByAlbum(const std::string& album) const {
    std::vector<Song*> result;
    for(const auto& s : songs) {
        if(s.album == album) result.push_back(const_cast<Song*>(&s));
    }
    return result;
}
