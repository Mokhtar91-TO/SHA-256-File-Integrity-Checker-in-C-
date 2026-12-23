#include "sha256.h"

#include <openssl/evp.h>

#include <fstream>
#include <iomanip>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <vector>

std::string calculateSha256(const std::filesystem::path& filePath)
{
    //1.Open the file in binary mode
    if (!std::filesystem::is_regular_file(filePath)) {
        throw std::runtime_error("The file does not exist or is not a regular file.");
    }

    std::ifstream file(filePath, std::ios::binary);
    if (!file) {
        throw std::runtime_error("Cannot open the file.");
    }

    //2.Prepare OpenSSL
    std::unique_ptr<EVP_MD_CTX, decltype(&EVP_MD_CTX_free)> context(
        EVP_MD_CTX_new(), &EVP_MD_CTX_free);

    if (!context || EVP_DigestInit_ex(context.get(), EVP_sha256(), nullptr) != 1) {
        throw std::runtime_error("OpenSSL: initialization failed.");
    }

    // 3. Read the file chunk by chunk
    std::vector<char> buffer(4096);

    while (file) {
        file.read(buffer.data(), buffer.size());
        const std::streamsize bytesRead = file.gcount();

        if (bytesRead > 0 &&
            EVP_DigestUpdate(context.get(), buffer.data(), bytesRead) != 1) {
            throw std::runtime_error("OpenSSL: hashing failed.");
        }
    }

    if (file.bad() || !file.eof()) {
        throw std::runtime_error("Error while reading the file.");
    }

    //4.Get the final hash
    unsigned char digest[EVP_MAX_MD_SIZE];
    unsigned int digestLength = 0;

    if (EVP_DigestFinal_ex(context.get(), digest, &digestLength) != 1) {
        throw std::runtime_error("OpenSSL: finalization failed.");
    }

    // 5. Convert the bytes to hexadecimal text
    std::ostringstream hex;
    hex << std::hex << std::setfill('0');

    for (unsigned int i = 0; i < digestLength; ++i) {
        hex << std::setw(2) << static_cast<int>(digest[i]);
    }

    return hex.str();
}
