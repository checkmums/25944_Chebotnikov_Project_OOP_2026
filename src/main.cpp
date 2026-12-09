#include "Catalog.h"
#include "InstrumentalWork.h"
#include "Song.h"

#include <exception>
#include <iostream>
#include <limits>
#include <memory>
#include <string>

// Читает целое число и не завершает программу при ошибочном вводе.
int readNumber(const std::string& message) {
    int number;

    while (true) {
        std::cout << message;
        if (std::cin >> number) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return number;
        }

        std::cout << "Введите целое число.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

std::string readText(const std::string& message) {
    std::string text;
    std::cout << message;
    std::getline(std::cin, text);
    return text;
}

void printWork(const MusicWork& work) {
    std::cout << "\n[" << work.getId() << "] " << work.getTitle() << '\n';
    std::cout << "Автор: " << work.getAuthor() << '\n';
    std::cout << "Тип: " << work.getType() << '\n';
    std::cout << "Продолжительность: " << work.getFormattedDuration() << '\n';
    std::cout << work.getAdditionalInfo() << "\n";
}

void showCatalog(const Catalog& catalog) {
    if (catalog.size() == 0) {
        std::cout << "Каталог пока пуст.\n";
        return;
    }

    std::cout << "\nМузыкальных произведений: " << catalog.size() << "\n";
    for (const auto& work : catalog.getWorks()) {
        printWork(*work);
    }
}

void addSong(Catalog& catalog) {
    const int id = readNumber("ID: ");
    const std::string title = readText("Название: ");
    const std::string author = readText("Автор: ");
    const int duration = readNumber("Продолжительность в секундах: ");
    const std::string performer = readText("Исполнитель: ");

    catalog.add(std::make_unique<Song>(id, title, author, duration, performer));
    std::cout << "Песня добавлена.\n";
}

void addInstrumentalWork(Catalog& catalog) {
    const int id = readNumber("ID: ");
    const std::string title = readText("Название: ");
    const std::string author = readText("Автор: ");
    const int duration = readNumber("Продолжительность в секундах: ");
    const std::string instrument = readText("Основной инструмент: ");

    catalog.add(std::make_unique<InstrumentalWork>(
        id, title, author, duration, instrument));
    std::cout << "Инструментальная композиция добавлена.\n";
}

void findWork(const Catalog& catalog) {
    const int id = readNumber("Введите ID: ");
    const MusicWork* work = catalog.findById(id);

    if (work == nullptr) {
        std::cout << "Произведение не найдено.\n";
    } else {
        printWork(*work);
    }
}

void printMenu() {
    std::cout << "\nГЛУХАРЬ — каталог музыкальных произведений\n";
    std::cout << "1. Добавить песню\n";
    std::cout << "2. Добавить инструментальную композицию\n";
    std::cout << "3. Показать каталог\n";
    std::cout << "4. Найти произведение по ID\n";
    std::cout << "0. Выход\n";
}

int main() {
    Catalog catalog;

    while (true) {
        printMenu();
        const int command = readNumber("Выберите пункт: ");

        try {
            if (command == 1) {
                addSong(catalog);
            } else if (command == 2) {
                addInstrumentalWork(catalog);
            } else if (command == 3) {
                showCatalog(catalog);
            } else if (command == 4) {
                findWork(catalog);
            } else if (command == 0) {
                std::cout << "До свидания!\n";
                break;
            } else {
                std::cout << "Такого пункта нет.\n";
            }
        } catch (const std::exception& error) {
            std::cout << "Ошибка: " << error.what() << '\n';
        }
    }

    return 0;
}
