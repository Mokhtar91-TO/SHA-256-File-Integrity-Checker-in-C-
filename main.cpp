//Temporary test program. The real menu comes later.
#include "sha256.h"

#include <iostream>
#include <string>

int main()
{
    std::string path;
    std::cout << "File path: ";
    std::getline(std::cin, path);

    try {
        std::cout << "SHA-256: " << calculateSha256(path) << '\n';
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}
