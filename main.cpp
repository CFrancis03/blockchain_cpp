#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <iomanip>

class Block {
public:
    int index;
    std::string prevHash;
    std::string hash;
    std::string data;
    std::time_t timestamp;

    Block(int idx, const std::string& prev, const std::string& d)
        : index(idx), prevHash(prev), data(d), timestamp(std::time(nullptr)) 
    {
        std::string content = std::to_string(index) + prevHash + data + std::to_string(timestamp);
        hash = std::to_string(std::hash<std::string>{}(content));
    }
};

int main() {
    std::vector<Block> chain;

    std::cout << std::string(80, '=') << "\n\n";

    // Genesis block
    chain.emplace_back(0, "0", "Placeholder Data");

    for (int i = 0; i <= 20; ++i) {
        if (i > 0) {
            chain.emplace_back(i, chain.back().hash, std::to_string(i));
        }

        const Block& b = chain[i];

        char timeStr[20];
        std::tm* tm = std::localtime(&b.timestamp);
        std::strftime(timeStr, sizeof(timeStr), "%Y-%m-%d %H:%M:%S", tm);

        // Block display
        
        std::cout << "  Block #" << std::setw(2) << b.index;
        if (i == 0) std::cout << "  [GENESIS BLOCK]";
        std::cout << "\n\n";

        std::cout << "   Data         : " << b.data << "\n";
        std::cout << "   Timestamp    : " << timeStr << "\n";
        std::cout << "   Hash         : " << b.hash << "\n";
        std::cout << "   Previous Hash: " << b.prevHash << "\n";

        std::cout << "\n   " << std::string(70, (i == 20 ? '=' : '-')) << "\n\n";
    }

    std::cout << "Blockchain complete! Total blocks: " << chain.size() << "\n";
    return 0;
}
