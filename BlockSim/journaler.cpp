#include "journaler.hpp"
#include "block.hpp"
#include "strategy.hpp"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <random>

Journaler::Journaler(std::string name, Personality p) : minerName(name), personality(p) {
    std::string filename = "journals/miner_" + name + ".txt";
    journalFile.open(filename);
    if (journalFile.is_open()) {
        journalFile << "--- Journal of Miner " << name << " [" << getPersonalityName() << "] ---" << std::endl;
        journalFile << "Entry 0: System initialized. I'm ready to dominate the chain." << std::endl;
    }
}

Journaler::~Journaler() {
    if (journalFile.is_open()) {
        journalFile.close();
    }
}

std::string Journaler::getPersonalityName() const {
    switch (personality) {
        case Personality::Aggressive: return "Aggressive";
        case Personality::Greedy: return "Greedy";
        case Personality::Analytical: return "Analytical";
        case Personality::Cautious: return "Cautious";
    }
    return "Unknown";
}

std::string Journaler::formatTime(BlockTime time) const {
    std::stringstream ss;
    ss << "T+" << rawTime(time);
    return ss.str();
}

void Journaler::logMiningResult(BlockTime time, bool found, const Block* block, HashRate hashRate) {
    if (!journalFile.is_open()) return;

    journalFile << "[" << formatTime(time) << "] ";
    if (found) {
        switch (personality) {
            case Personality::Aggressive:
                journalFile << "VICTORY! Found a block. My hash power of " << hashRate << " is unmatched. Pushing it to the limit.";
                break;
            case Personality::Greedy:
                journalFile << "Profit secured. New block added. Let's see those fees roll in.";
                break;
            case Personality::Analytical:
                journalFile << "Mining successful. Block produced at height " << rawHeight(block->height) << ". Statistically consistent with my " << hashRate << " share.";
                break;
            case Personality::Cautious:
                journalFile << "A block has been found. It's a relief to see my efforts pay off without too much orphan risk.";
                break;
        }
    } else {
        // Only log failures occasionally to keep logs manageable
        static thread_local std::mt19937 gen(std::random_device{}());
        std::uniform_real_distribution<> dis(0, 1);
        if (dis(gen) > 0.01) return;

        switch (personality) {
            case Personality::Aggressive:
                journalFile << "Still searching. The network is tough, but I won't back down.";
                break;
            case Personality::Greedy:
                journalFile << "No block yet. Time is money, and I'm losing both right now.";
                break;
            case Personality::Analytical:
                journalFile << "Iteration complete. No solution found. Continuing search with current hash rate.";
                break;
            case Personality::Cautious:
                journalFile << "Mining continues. Staying steady and hoping for a breakthrough soon.";
                break;
        }
    }
    journalFile << std::endl;
}

void Journaler::logPublishingAction(BlockTime time, int count, bool withholding) {
    if (!journalFile.is_open()) return;

    journalFile << "[" << formatTime(time) << "] ";
    if (withholding) {
        journalFile << "I'm holding onto " << count << " blocks. Strategic withholding is key.";
    } else {
        journalFile << "Broadcasting " << count << " blocks to the network. Transparency (for now).";
    }
    journalFile << std::endl;
}

void Journaler::logStrategyChange(BlockTime time, const Strategy& oldStrat, const Strategy& newStrat) {
    if (!journalFile.is_open()) return;

    journalFile << "[" << formatTime(time) << "] ";
    journalFile << "STRATEGY SHIFT: Moving from '" << oldStrat.name << "' to '" << newStrat.name << "'. ";

    switch (personality) {
        case Personality::Aggressive:
            journalFile << "Adapting to crush the competition more effectively.";
            break;
        case Personality::Greedy:
            journalFile << "I hope this new approach yields higher returns.";
            break;
        case Personality::Analytical:
            journalFile << "Data suggests this transition will optimize my long-term utility.";
            break;
        case Personality::Cautious:
            journalFile << "A safer bet. I need to minimize risks in this volatile environment.";
            break;
    }
    journalFile << std::endl;
}

void Journaler::logFinalize(BlockTime time, BlockCount totalMined) {
    if (!journalFile.is_open()) return;

    journalFile << "[" << formatTime(time) << "] ";
    journalFile << "SIMULATION END. Total blocks mined: " << rawCount(totalMined) << ". ";

    switch (personality) {
        case Personality::Aggressive:
            journalFile << "I left it all on the chain. Until next time.";
            break;
        case Personality::Greedy:
            journalFile << "Counting my coins. It's been a productive run.";
            break;
        case Personality::Analytical:
            journalFile << "Final results recorded. Analysis will follow.";
            break;
        case Personality::Cautious:
            journalFile << "I survived another cycle. Slow and steady wins the race.";
            break;
    }
    journalFile << std::endl;
}
