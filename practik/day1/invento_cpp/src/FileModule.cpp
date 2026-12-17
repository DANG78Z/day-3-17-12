#include "FileModule.h"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace FileModule {
    bool saveToFile(const std::vector<Device>& list, const std::string& filename) {
        std::ofstream out(filename);
        if (!out.is_open()) {
            return false;
        }

        for (const auto& device : list) {
            out << device.id << ';' << device.name << ';' << device.department << ';'
                << device.yearsInUse << ';' << (device.isWorking ? 1 : 0) << '\n';
        }
        return out.good();
    }

    std::vector<Device> loadFromFile(const std::string& filename) {
        std::ifstream in(filename);
        if (!in.is_open()) {
            throw std::runtime_error("Не удалось открыть файл: " + filename);
        }

        std::vector<Device> devices;
        std::string line;
        while (std::getline(in, line)) {
            if (line.empty()) {
                continue;
            }

            std::stringstream ss(line);
            std::string token;
            std::string name;
            std::string department;
            std::string yearsText;
            std::string workingText;
            std::string extra;

            if (!std::getline(ss, token, ';') ||
                !std::getline(ss, name, ';') ||
                !std::getline(ss, department, ';') ||
                !std::getline(ss, yearsText, ';') ||
                !std::getline(ss, workingText, ';') ||
                std::getline(ss, extra, ';')) {
                throw std::runtime_error("Некорректная строка в файле: " + line);
            }

            try {
                std::size_t idLength = 0;
                std::size_t yearsLength = 0;
                std::size_t workingLength = 0;
                const int id = std::stoi(token, &idLength);
                const int yearsInUse = std::stoi(yearsText, &yearsLength);
                const int working = std::stoi(workingText, &workingLength);
                if (idLength != token.size() ||
                    yearsLength != yearsText.size() ||
                    workingLength != workingText.size() ||
                    (working != 0 && working != 1)) {
                    throw std::runtime_error("Некорректные данные устройства.");
                }
                devices.push_back({id, name, department, yearsInUse, working == 1});
            } catch (const std::invalid_argument&) {
                throw std::runtime_error("Некорректные числовые данные в строке: " + line);
            } catch (const std::out_of_range&) {
                throw std::runtime_error("Числовые данные вне диапазона в строке: " + line);
            }
        }

        if (in.bad()) {
            throw std::runtime_error("Ошибка чтения файла: " + filename);
        }
        return devices;
    }
}
