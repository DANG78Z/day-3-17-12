#include <iostream>
#include <string>
#include "Inventory.h"
#include "SearchModule.h"
#include "AuditModule.h"
#include "FileModule.h"

int main() {
    Inventory inv;
    inv.addDevice("Ноутбук Lenovo", "Бухгалтерия", 4, true);
    inv.addDevice("Принтер HP", "Отдел кадров", 7, false);

    int choice = -1;
    while (choice != 0) {
        std::cout << "\n=== InventoCPP ===\n"
                  << "1. Показать все | 2. Поиск | 3. Аудит износа | 4. Сохранить в файл | 0. Выход\nВыбор: ";
        std::cin >> choice;
        if (choice == 1) {
            for (const auto& d : inv.getAll()) {
                std::cout << "[" << d.id << "] " << d.name << " | " << d.department
                          << " | Лет: " << d.yearsInUse << " | Исправен: "
                          << (d.isWorking ? "Да" : "Нет") << "\n";
            }
        } else if (choice == 2) {
            std::string department;
            std::cout << "Отдел: ";
            std::getline(std::cin >> std::ws, department);

            std::cout << "По отделу:\n";
            for (const auto& d : SearchModule::findByDepartment(inv.getAll(), department)) {
                std::cout << "[" << d.id << "] " << d.name << " | " << d.department << "\n";
            }
            std::cout << "Неисправные:\n";
            for (const auto& d : SearchModule::getBrokenDevices(inv.getAll())) {
                std::cout << "[" << d.id << "] " << d.name << " | " << d.department << "\n";
            }
        } else if (choice == 3) {
            std::cout << "К списанию: "
                      << AuditModule::countForWriteOff(inv.getAll()) << "\n";
        } else if (choice == 4) {
            if (FileModule::saveToFile(inv.getAll(), "devices.txt")) {
                std::cout << "Сохранено в devices.txt\n";
            } else {
                std::cout << "Не удалось сохранить файл.\n";
            }
        }
    }
    return 0;
}
