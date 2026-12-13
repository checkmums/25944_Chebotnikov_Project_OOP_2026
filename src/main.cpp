#include "Catalog.h"
#include "DataStorage.h"
#include "DemoData.h"
#include "InstrumentalWork.h"
#include "Song.h"

#include <exception>
#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>

const std::string DATA_FILE = "glukhar_data.txt";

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

std::pair<int, int> readReleaseInfo(const Catalog& catalog) {
    const int performerId = readNumber("ID исполнителя: ");
    if (catalog.findPerformerById(performerId) == nullptr) {
        throw std::invalid_argument("Исполнитель не найден. Сначала добавьте его");
    }

    const int albumId = readNumber("ID альбома (0 — без альбома): ");
    if (albumId != 0) {
        const Album* album = catalog.findAlbumById(albumId);
        if (album == nullptr) {
            throw std::invalid_argument("Альбом не найден. Сначала добавьте его");
        }
        if (album->getPerformerId() != performerId) {
            throw std::invalid_argument("Альбом принадлежит другому исполнителю");
        }
    }

    return {performerId, albumId};
}

void printWork(const MusicWork& work, const Catalog& catalog) {
    std::cout << "\n[" << work.getId() << "] " << work.getTitle() << '\n';
    std::cout << "Автор: " << work.getAuthor() << '\n';

    const Performer* performer = catalog.findPerformerById(work.getPerformerId());
    std::cout << "Исполнитель: ";
    if (performer == nullptr) {
        std::cout << "не указан\n";
    } else {
        std::cout << performer->getName() << '\n';
    }

    std::cout << "Альбом: ";
    if (work.getAlbumId() == 0) {
        std::cout << "без альбома\n";
    } else {
        const Album* album = catalog.findAlbumById(work.getAlbumId());
        std::cout << (album == nullptr ? "не найден" : album->getTitle()) << '\n';
    }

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
        printWork(*work, catalog);
    }
}

void addSong(Catalog& catalog) {
    const int id = readNumber("ID: ");
    const std::string title = readText("Название: ");
    const std::string author = readText("Автор: ");
    const int duration = readNumber("Продолжительность в секундах: ");
    const auto [performerId, albumId] = readReleaseInfo(catalog);
    const std::string explicitContent = readText("Нецензурная лексика (да/нет): ");
    if (explicitContent != "да" && explicitContent != "Да" &&
        explicitContent != "нет" && explicitContent != "Нет") {
        throw std::invalid_argument("Введите 'да' или 'нет'");
    }

    const bool hasExplicitContent = explicitContent == "да" || explicitContent == "Да";
    catalog.add(std::make_unique<Song>(
        id, title, author, duration, hasExplicitContent, performerId, albumId));
    std::cout << "Песня добавлена.\n";
}

void addInstrumentalWork(Catalog& catalog) {
    const int id = readNumber("ID: ");
    const std::string title = readText("Название: ");
    const std::string author = readText("Автор: ");
    const int duration = readNumber("Продолжительность в секундах: ");
    const auto [performerId, albumId] = readReleaseInfo(catalog);
    const std::string instrument = readText("Основной инструмент: ");

    catalog.add(std::make_unique<InstrumentalWork>(
        id, title, author, duration, instrument, performerId, albumId));
    std::cout << "Инструментальная композиция добавлена.\n";
}

void findWork(const Catalog& catalog) {
    const int id = readNumber("Введите ID: ");
    const MusicWork* work = catalog.findById(id);

    if (work == nullptr) {
        std::cout << "Произведение не найдено.\n";
    } else {
        printWork(*work, catalog);
    }
}

void editWork(Catalog& catalog) {
    const int id = readNumber("Введите ID произведения: ");
    MusicWork* work = catalog.findById(id);

    if (work == nullptr) {
        std::cout << "Произведение не найдено.\n";
        return;
    }

    std::cout << "Введите новые данные.\n";
    const std::string title = readText("Название: ");
    const std::string author = readText("Автор: ");
    const int duration = readNumber("Продолжительность в секундах: ");
    const auto [performerId, albumId] = readReleaseInfo(catalog);
    std::string additionalInfo;
    if (work->getType() == "Песня") {
        additionalInfo = readText("Нецензурная лексика (да/нет): ");
    } else {
        additionalInfo = readText("Основной инструмент: ");
    }

    work->update(title, author, duration);
    work->updateReleaseInfo(performerId, albumId);
    work->updateAdditionalInfo(additionalInfo);
    std::cout << "Данные изменены.\n";
}

void removeWork(Catalog& catalog) {
    const int id = readNumber("Введите ID произведения: ");

    if (catalog.removeById(id)) {
        std::cout << "Произведение удалено.\n";
    } else {
        std::cout << "Произведение не найдено.\n";
    }
}

void addPerformer(Catalog& catalog) {
    const int id = readNumber("ID исполнителя: ");
    const std::string name = readText("Имя исполнителя: ");

    catalog.addPerformer(Performer(id, name));
    std::cout << "Исполнитель добавлен.\n";
}

void addAlbum(Catalog& catalog) {
    const int id = readNumber("ID альбома: ");
    const std::string title = readText("Название альбома: ");
    const int performerId = readNumber("ID исполнителя альбома: ");

    catalog.addAlbum(Album(id, title, performerId));
    std::cout << "Альбом добавлен.\n";
}

void showPerformersAndAlbums(const Catalog& catalog) {
    std::cout << "\nИсполнители:\n";
    if (catalog.getPerformers().empty()) {
        std::cout << "Список пуст.\n";
    }
    for (const Performer& performer : catalog.getPerformers()) {
        std::cout << '[' << performer.getId() << "] " << performer.getName() << '\n';
    }

    std::cout << "\nАльбомы:\n";
    if (catalog.getAlbums().empty()) {
        std::cout << "Список пуст.\n";
    }
    for (const Album& album : catalog.getAlbums()) {
        const Performer* performer = catalog.findPerformerById(album.getPerformerId());
        std::cout << '[' << album.getId() << "] " << album.getTitle();
        if (performer != nullptr) {
            std::cout << " — " << performer->getName();
        }
        std::cout << '\n';
    }
}

void printSearchResults(const std::vector<const MusicWork*>& works,
                        const Catalog& catalog) {
    if (works.empty()) {
        std::cout << "Ничего не найдено.\n";
        return;
    }

    std::cout << "Найдено произведений: " << works.size() << "\n";
    for (const MusicWork* work : works) {
        printWork(*work, catalog);
    }
}

void searchByTitle(const Catalog& catalog) {
    const std::string query = readText("Введите часть названия: ");
    if (query.empty()) {
        throw std::invalid_argument("Строка поиска не должна быть пустой");
    }
    printSearchResults(catalog.findByTitle(query), catalog);
}

void searchByPerformer(const Catalog& catalog) {
    const std::string query = readText("Введите имя исполнителя: ");
    if (query.empty()) {
        throw std::invalid_argument("Строка поиска не должна быть пустой");
    }
    printSearchResults(catalog.findByPerformer(query), catalog);
}

void sortByTitle(Catalog& catalog) {
    const SortByTitle strategy;
    catalog.sort(strategy);
    std::cout << "Каталог отсортирован по названию.\n";
}

void sortByDuration(Catalog& catalog) {
    const SortByDuration strategy;
    catalog.sort(strategy);
    std::cout << "Каталог отсортирован по продолжительности.\n";
}

std::string formatDuration(int totalSeconds) {
    const int minutes = totalSeconds / 60;
    const int seconds = totalSeconds % 60;
    return std::to_string(minutes) + ':' +
           (seconds < 10 ? "0" : "") + std::to_string(seconds);
}

void createPlaylist(Catalog& catalog) {
    const int id = readNumber("ID плейлиста: ");
    const std::string name = readText("Название плейлиста: ");

    catalog.addPlaylist(Playlist(id, name));
    std::cout << "Плейлист создан.\n";
}

void addWorkToPlaylist(Catalog& catalog) {
    const int playlistId = readNumber("ID плейлиста: ");
    const int workId = readNumber("ID произведения: ");

    if (catalog.addWorkToPlaylist(playlistId, workId)) {
        std::cout << "Произведение добавлено в плейлист.\n";
    } else {
        std::cout << "Это произведение уже есть в плейлисте.\n";
    }
}

void removeWorkFromPlaylist(Catalog& catalog) {
    const int playlistId = readNumber("ID плейлиста: ");
    const int workId = readNumber("ID произведения: ");

    if (catalog.removeWorkFromPlaylist(playlistId, workId)) {
        std::cout << "Произведение удалено из плейлиста.\n";
    } else {
        std::cout << "Такого произведения в плейлисте нет.\n";
    }
}

void showPlaylist(const Catalog& catalog) {
    const int playlistId = readNumber("ID плейлиста: ");
    const Playlist* playlist = catalog.findPlaylistById(playlistId);
    if (playlist == nullptr) {
        std::cout << "Плейлист не найден.\n";
        return;
    }

    std::cout << "\nПлейлист: " << playlist->getName() << '\n';
    const auto works = catalog.getPlaylistWorks(playlistId);
    if (works.empty()) {
        std::cout << "Плейлист пока пуст.\n";
    } else {
        for (const MusicWork* work : works) {
            printWork(*work, catalog);
        }
    }
    std::cout << "Общая продолжительность: "
              << formatDuration(catalog.getPlaylistDuration(playlistId)) << '\n';
}

void showPlaylists(const Catalog& catalog) {
    std::cout << "\nПлейлисты:\n";
    if (catalog.getPlaylists().empty()) {
        std::cout << "Список пуст.\n";
        return;
    }

    for (const Playlist& playlist : catalog.getPlaylists()) {
        std::cout << '[' << playlist.getId() << "] " << playlist.getName()
                  << " — произведений: " << playlist.size() << '\n';
    }
}

void saveData(const Catalog& catalog) {
    DataStorage::save(catalog, DATA_FILE);
    std::cout << "Данные сохранены в файл " << DATA_FILE << ".\n";
}

void loadData(Catalog& catalog) {
    if (DataStorage::load(catalog, DATA_FILE)) {
        std::cout << "Данные загружены из файла " << DATA_FILE << ".\n";
    } else {
        std::cout << "Файл данных пока не создан.\n";
    }
}

void showHelp() {
    std::cout << "\nHELP\n"
              << "1-2: Add a song or an instrumental work.\n"
              << "3-6: View, find, edit, or delete a work.\n"
              << "7-9: Manage performers and albums.\n"
              << "10-13: Search and sort the catalog.\n"
              << "14-18: Create and manage playlists.\n"
              << "19-20: Save or load all data.\n"
              << "Use album ID 0 when a work has no album.\n"
              << "All IDs must be positive and unique.\n";
}

void showCredits() {
    std::cout << "\nABOUT / CREDITS\n"
              << "Glukhar Music Catalog\n"
              << "Object-Oriented Programming course project\n"
              << "Developer: Dmitry Chebotnikov\n"
              << "Group: 25944\n"
              << "Language: C++17\n"
              << "Testing framework: GoogleTest\n";
}

void printMenu() {
    std::cout << "\nГЛУХАРЬ — каталог музыкальных произведений\n";
    std::cout << "1. Добавить песню\n";
    std::cout << "2. Добавить инструментальную композицию\n";
    std::cout << "3. Показать каталог\n";
    std::cout << "4. Найти произведение по ID\n";
    std::cout << "5. Изменить произведение\n";
    std::cout << "6. Удалить произведение\n";
    std::cout << "7. Добавить исполнителя\n";
    std::cout << "8. Добавить альбом\n";
    std::cout << "9. Показать исполнителей и альбомы\n";
    std::cout << "10. Найти произведения по названию\n";
    std::cout << "11. Найти произведения по исполнителю\n";
    std::cout << "12. Сортировать по названию\n";
    std::cout << "13. Сортировать по продолжительности\n";
    std::cout << "14. Создать плейлист\n";
    std::cout << "15. Добавить произведение в плейлист\n";
    std::cout << "16. Удалить произведение из плейлиста\n";
    std::cout << "17. Показать плейлист\n";
    std::cout << "18. Показать список плейлистов\n";
    std::cout << "19. Сохранить данные\n";
    std::cout << "20. Загрузить данные\n";
    std::cout << "21. Help (English)\n";
    std::cout << "22. About / Credits (English)\n";
    std::cout << "0. Выход\n";
}

int main() {
    Catalog catalog;

    try {
        if (DataStorage::load(catalog, DATA_FILE)) {
            std::cout << "Сохранённые данные загружены.\n";
        } else {
            fillWithDemoData(catalog);
            std::cout << "Загружен стартовый музыкальный каталог.\n";
        }
    } catch (const std::exception& error) {
        std::cout << "Не удалось загрузить данные: " << error.what() << '\n';
    }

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
            } else if (command == 5) {
                editWork(catalog);
            } else if (command == 6) {
                removeWork(catalog);
            } else if (command == 7) {
                addPerformer(catalog);
            } else if (command == 8) {
                addAlbum(catalog);
            } else if (command == 9) {
                showPerformersAndAlbums(catalog);
            } else if (command == 10) {
                searchByTitle(catalog);
            } else if (command == 11) {
                searchByPerformer(catalog);
            } else if (command == 12) {
                sortByTitle(catalog);
            } else if (command == 13) {
                sortByDuration(catalog);
            } else if (command == 14) {
                createPlaylist(catalog);
            } else if (command == 15) {
                addWorkToPlaylist(catalog);
            } else if (command == 16) {
                removeWorkFromPlaylist(catalog);
            } else if (command == 17) {
                showPlaylist(catalog);
            } else if (command == 18) {
                showPlaylists(catalog);
            } else if (command == 19) {
                saveData(catalog);
            } else if (command == 20) {
                loadData(catalog);
            } else if (command == 21) {
                showHelp();
            } else if (command == 22) {
                showCredits();
            } else if (command == 0) {
                saveData(catalog);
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
