#ifndef BATTLESIM_BATTLE_LOGGER_H
#define BATTLESIM_BATTLE_LOGGER_H

#include <string>
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <fstream>

namespace BattleSim {

    class BattleLogger {
    private:
        std::string logFilePath;
        std::queue<std::string> messageQueue;
        std::mutex queueMutex;
        std::condition_variable cv;
        bool stopWorker;

        // Vereiste 50: useful usage of threads
        // "Een aparte achtergrondthread (workerThread) schrijft gevechtslogs asynchroon weg naar schijf via een thread-veilige wachtrij, zodat bestands-I/O de interactieve gevechtsloop nooit vertraagt."
        std::thread workerThread;

        void processQueue();

    public:
        explicit BattleLogger(const std::string& filePath = "battle_log.txt");
        ~BattleLogger();

        // Vereiste 39: at least 4 useful const references for functions
        // "Door message als const std::string& door te geven, vermijden we onnodig kopieren van logstrings voordat ze in de wachtrij worden geplaatst."
        void log(const std::string& message);
        void flush();
    };

} // namespace BattleSim

#endif // BATTLESIM_BATTLE_LOGGER_H
