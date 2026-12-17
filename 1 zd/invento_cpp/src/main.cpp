#include <iostream>
#include <string>
#include <cstdlib>
#include "Inventory.h"
#include "SearchModule.h"
#include "AuditModule.h"
#include "FileModule.h"

void printDevices(const std::vector<Device>& list) {
    if (list.empty()) {
        std::cout << "Список пуст.\n";
        return;
    }
    for (const auto& d : list) {
        std::cout << "[" << d.id << "] " << d.name << " | " << d.department
                  << " | Лет: " << d.yearsInUse << " | Исправен: " << (d.isWorking ? "Да" : "Нет")
                  << "\n";
    }
}

int main() {
    system("chcp 65001 > nul");

    Inventory inv;
    inv.addDevice("Ноутбук Lenovo", "Бухгалтерия", 4, true);
    inv.addDevice("Принтер HP", "Отдел кадров", 7, false);

    int choice = -1;
    while (choice != 0) {
        std::cout << "\n=== InventoCPP ===\n"
                  << "1. Показать все | 2. Поиск | 3. Аудит износа | 4. Сохранить/Загрузить файл | 0. Выход\n"
                  << "Выбор: ";
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }

        if (choice == 1) {
            printDevices(inv.getAll());
        } else if (choice == 2) {
            int sub;
            std::cout << "1. По отделу | 2. Неисправные: ";
            std::cin >> sub;
            if (sub == 1) {
                std::string dept;
                std::cout << "Введите отдел: ";
                std::cin.ignore();
                std::getline(std::cin, dept);
                printDevices(SearchModule::findByDepartment(inv.getAll(), dept));
            } else if (sub == 2) {
                printDevices(SearchModule::getBrokenDevices(inv.getAll()));
            }
        } else if (choice == 3) {
            const auto& all = inv.getAll();
            int totalWriteOff = AuditModule::countForWriteOff(all);
            std::cout << "Устройств подлежит списанию: " << totalWriteOff << "\n";
            for (const auto& d : all) {
                if (AuditModule::needsReplacement(d)) {
                    std::cout << "  -> [" << d.id << "] " << d.name << " (требуется замена)\n";
                }
            }
        } else if (choice == 4) {
            int fileChoice;
            std::string filename;
            std::cout << "1. Сохранить в файл | 2. Проверить загрузку из файла: ";
            std::cin >> fileChoice;
            std::cout << "Имя файла (например, devices.txt): ";
            std::cin >> filename;

            if (fileChoice == 1) {
                if (FileModule::saveToFile(inv.getAll(), filename)) {
                    std::cout << "Успешно сохранено в " << filename << "\n";
                } else {
                    std::cout << "Ошибка открытия файла для записи.\n";
                }
            } else if (fileChoice == 2) {
                auto loaded = FileModule::loadFromFile(filename);
                std::cout << "Загружено записей: " << loaded.size() << "\n";
                printDevices(loaded);
            }
        }
    }
    return 0;
}
