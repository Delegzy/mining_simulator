#ifndef journaler_hpp
#define journaler_hpp

#include "typeDefs.hpp"
#include <string>
#include <vector>
#include <fstream>
#include <memory>

class Block;
class Strategy;

enum class Personality {
    Aggressive,
    Greedy,
    Analytical,
    Cautious
};

class Journaler {
private:
    std::string minerName;
    Personality personality;
    std::ofstream journalFile;

    std::string getPersonalityName() const;
    std::string formatTime(BlockTime time) const;

public:
    Journaler(std::string name, Personality p);
    ~Journaler();

    void logMiningResult(BlockTime time, bool found, const Block* block, HashRate hashRate);
    void logPublishingAction(BlockTime time, int count, bool withholding);
    void logStrategyChange(BlockTime time, const Strategy& oldStrat, const Strategy& newStrat);
    void logFinalize(BlockTime time, BlockCount totalMined);
};

#endif /* journaler_hpp */
