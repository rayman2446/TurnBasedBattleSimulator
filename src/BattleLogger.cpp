#include "BattleLogger.h"
#include <chrono>
#include <iomanip>
#include <sstream>

namespace BattleSim {

    BattleLogger::BattleLogger(const std::string& filePath)
        : logFilePath(filePath), stopWorker(false) {
        // Clear previous log file on startup
        std::ofstream clearFile(logFilePath, std::ios::trunc);
        workerThread = std::thread(&BattleLogger::processQueue, this);
    }

    BattleLogger::~BattleLogger() {
        {
            std::lock_guard<std::mutex> lock(queueMutex);
            stopWorker = true;
        }
        cv.notify_all();
        if (workerThread.joinable()) {
            workerThread.join();
        }
    }

    void BattleLogger::log(const std::string& message) {
        {
            std::lock_guard<std::mutex> lock(queueMutex);
            messageQueue.push(message);
        }
        cv.notify_one();
    }

    void BattleLogger::flush() {
        while (true) {
            {
                std::lock_guard<std::mutex> lock(queueMutex);
                if (messageQueue.empty()) {
                    break;
                }
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
        }
    }

    void BattleLogger::processQueue() {
        // Vereiste 47: useful usage of (modern) file-I/O
        // "Met std::ofstream in append-modus worden alle gevechtsgebeurtenissen persistent weggeschreven naar battle_log.txt zodat een gevecht achteraf geanalyseerd kan worden."
        std::ofstream outFile(logFilePath, std::ios::app);
        while (true) {
            std::unique_lock<std::mutex> lock(queueMutex);
            cv.wait(lock, [this]() { return !messageQueue.empty() || stopWorker; });

            while (!messageQueue.empty()) {
                std::string entry = std::move(messageQueue.front());
                messageQueue.pop();
                lock.unlock();

                if (outFile.is_open()) {
                    outFile << entry << '\n';
                    outFile.flush();
                }
                lock.lock();
            }

            if (stopWorker && messageQueue.empty()) {
                break;
            }
        }
    }

} // namespace BattleSim
