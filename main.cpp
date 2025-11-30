#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <iomanip>
#include <ctime>

class Block {
public:
    std::string previousHash;
    std::string hash;
    std::time_t timestamp;
    int index;

public:
    Block(int idx, const std::string& prevHash) 
        : index(idx), previousHash(prevHash) {
        timestamp = std::time(nullptr);

        std::stringstream ss;
        ss << index << timestamp << previousHash << "my_data_" << index;
        hash = "hash_" + std::to_string(std::hash<std::string>{}(ss.str()));
    }

    void print() const {
        std::cout << "Block #" << index << "\n";
        std::cout << "├─ Hash         : " << hash << "\n";
        std::cout << "├─ Previous Hash: " << previousHash << "\n";

        char timebuf[100];
        std::tm* tm_info = std::localtime(&timestamp);
        std::strftime(timebuf, sizeof(timebuf), "%Y-%m-%d %H:%M:%S", tm_info);
        std::cout << "└─ Timestamp    : " << timebuf << "\n";
        std::cout << "─────────────────────────────────\n";
    }

    std::string getHash() const { return hash; }
};

class Blockchain {
    std::vector<Block> chain;

public:
    Blockchain() {
        // Create Genesis Block
        chain.emplace_back(0, "0");
        chain[0].print();
    }

    void addBlocks(int count) {
        for (int i = 1; i <= count; ++i) {
            std::string prevHash = chain.back().getHash();
            chain.emplace_back(i, prevHash);
            chain.back().print();
        }
    }
};

int main() {
    std::cout << "Creating a mini blockchain with 21 blocks...\n\n";

    Blockchain myCoin;
    myCoin.addBlocks(20);  // This creates blocks 1 to 20

    std::cout << "Blockchain complete! Total blocks: " << 21 << "\n";
    return 0;
}
