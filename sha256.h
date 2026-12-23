#ifndef SHA256_H
#define SHA256_H

#include <filesystem>
#include <string>

//Returns the SHA-256 hash of a file as 64 hexadecimal characters.
//Throws std::runtime_error if the file cannot be read or OpenSSL fails.
std::string calculateSha256(const std::filesystem::path& filePath);

#endif
