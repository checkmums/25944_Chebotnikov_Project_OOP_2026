#include "DataStorage.h"

#include "InstrumentalWork.h"
#include "Song.h"

#include <fstream>
#include <iomanip>
#include <stdexcept>
#include <string>
#include <utility>

namespace {
std::size_t readSection(std::istream& input, const std::string& expectedName) {
    std::string name;
    std::size_t count;
    if (!(input >> name >> count) || name != expectedName) {
        throw std::runtime_error("Повреждён раздел " + expectedName);
    }
    return count;
}
}

void DataStorage::save(const Catalog& catalog, const std::string& fileName) {
    std::ofstream output(fileName);
    if (!output) {
        throw std::runtime_error("Не удалось открыть файл для сохранения");
    }

    output << "GLUKHAR 1\n";

    output << "PERFORMERS " << catalog.getPerformers().size() << '\n';
    for (const Performer& performer : catalog.getPerformers()) {
        output << performer.getId() << ' ' << std::quoted(performer.getName()) << '\n';
    }

    output << "ALBUMS " << catalog.getAlbums().size() << '\n';
    for (const Album& album : catalog.getAlbums()) {
        output << album.getId() << ' ' << album.getPerformerId() << ' '
               << std::quoted(album.getTitle()) << '\n';
    }

    output << "WORKS " << catalog.getWorks().size() << '\n';
    for (const auto& work : catalog.getWorks()) {
        output << work->getId() << ' ' << work->getDurationSeconds() << ' '
               << work->getPerformerId() << ' ' << work->getAlbumId() << ' '
               << std::quoted(work->getTitle()) << ' '
               << std::quoted(work->getAuthor()) << ' ';

        if (const auto* song = dynamic_cast<const Song*>(work.get())) {
            output << "SONG " << song->hasExplicitContent();
        } else if (const auto* instrumental =
                       dynamic_cast<const InstrumentalWork*>(work.get())) {
            output << "INSTRUMENTAL " << std::quoted(instrumental->getInstrument());
        } else {
            throw std::runtime_error("Неизвестный тип произведения");
        }
        output << '\n';
    }

    output << "PLAYLISTS " << catalog.getPlaylists().size() << '\n';
    for (const Playlist& playlist : catalog.getPlaylists()) {
        output << playlist.getId() << ' ' << std::quoted(playlist.getName()) << ' '
               << playlist.getWorkIds().size();
        for (const int workId : playlist.getWorkIds()) {
            output << ' ' << workId;
        }
        output << '\n';
    }

    if (!output) {
        throw std::runtime_error("Ошибка при сохранении данных");
    }
}

bool DataStorage::load(Catalog& catalog, const std::string& fileName) {
    std::ifstream input(fileName);
    if (!input) {
        return false;
    }

    std::string signature;
    int version;
    if (!(input >> signature >> version) || signature != "GLUKHAR" || version != 1) {
        throw std::runtime_error("Неверный формат файла данных");
    }

    Catalog loaded;

    const std::size_t performerCount = readSection(input, "PERFORMERS");
    for (std::size_t i = 0; i < performerCount; ++i) {
        int id;
        std::string name;
        if (!(input >> id >> std::quoted(name))) {
            throw std::runtime_error("Ошибка чтения исполнителя");
        }
        loaded.addPerformer(Performer(id, name));
    }

    const std::size_t albumCount = readSection(input, "ALBUMS");
    for (std::size_t i = 0; i < albumCount; ++i) {
        int id;
        int performerId;
        std::string title;
        if (!(input >> id >> performerId >> std::quoted(title))) {
            throw std::runtime_error("Ошибка чтения альбома");
        }
        loaded.addAlbum(Album(id, title, performerId));
    }

    const std::size_t workCount = readSection(input, "WORKS");
    for (std::size_t i = 0; i < workCount; ++i) {
        int id;
        int duration;
        int performerId;
        int albumId;
        std::string title;
        std::string author;
        std::string type;
        if (!(input >> id >> duration >> performerId >> albumId
                    >> std::quoted(title) >> std::quoted(author) >> type)) {
            throw std::runtime_error("Ошибка чтения произведения");
        }

        if (type == "SONG") {
            bool explicitContent;
            if (!(input >> explicitContent)) {
                throw std::runtime_error("Ошибка чтения песни");
            }
            loaded.add(std::make_unique<Song>(
                id, title, author, duration, explicitContent, performerId, albumId));
        } else if (type == "INSTRUMENTAL") {
            std::string instrument;
            if (!(input >> std::quoted(instrument))) {
                throw std::runtime_error("Ошибка чтения композиции");
            }
            loaded.add(std::make_unique<InstrumentalWork>(
                id, title, author, duration, instrument, performerId, albumId));
        } else {
            throw std::runtime_error("Неизвестный тип произведения в файле");
        }
    }

    const std::size_t playlistCount = readSection(input, "PLAYLISTS");
    for (std::size_t i = 0; i < playlistCount; ++i) {
        int id;
        std::string name;
        std::size_t workIdCount;
        if (!(input >> id >> std::quoted(name) >> workIdCount)) {
            throw std::runtime_error("Ошибка чтения плейлиста");
        }
        loaded.addPlaylist(Playlist(id, name));
        for (std::size_t j = 0; j < workIdCount; ++j) {
            int workId;
            if (!(input >> workId)) {
                throw std::runtime_error("Ошибка чтения состава плейлиста");
            }
            loaded.addWorkToPlaylist(id, workId);
        }
    }

    catalog = std::move(loaded);
    return true;
}
