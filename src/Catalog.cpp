#include "Catalog.h"

#include "TextUtils.h"

#include <algorithm>
#include <stdexcept>
#include <utility>

void Catalog::add(std::unique_ptr<MusicWork> work) {
    if (!work) {
        throw std::invalid_argument("Нельзя добавить пустой указатель");
    }
    if (findById(work->getId()) != nullptr) {
        throw std::invalid_argument("Произведение с таким идентификатором уже существует");
    }
    works_.push_back(std::move(work));
}

MusicWork* Catalog::findById(int id) noexcept {
    for (const auto& work : works_) {
        if (work->getId() == id) {
            return work.get();
        }
    }
    return nullptr;
}

const MusicWork* Catalog::findById(int id) const noexcept {
    for (const auto& work : works_) {
        if (work->getId() == id) {
            return work.get();
        }
    }
    return nullptr;
}

bool Catalog::removeById(int id) {
    for (auto position = works_.begin(); position != works_.end(); ++position) {
        if ((*position)->getId() == id) {
            works_.erase(position);
            for (Playlist& playlist : playlists_) {
                playlist.removeWorkId(id);
            }
            return true;
        }
    }
    return false;
}

std::vector<const MusicWork*> Catalog::findByTitle(const std::string& query) const {
    std::vector<const MusicWork*> result;

    for (const auto& work : works_) {
        if (containsText(work->getTitle(), query)) {
            result.push_back(work.get());
        }
    }
    return result;
}

std::vector<const MusicWork*> Catalog::findByPerformer(
    const std::string& query) const {
    std::vector<const MusicWork*> result;

    for (const auto& work : works_) {
        const Performer* performer = findPerformerById(work->getPerformerId());
        if (performer != nullptr && containsText(performer->getName(), query)) {
            result.push_back(work.get());
        }
    }
    return result;
}

void Catalog::sort(const SortStrategy& strategy) {
    std::sort(works_.begin(), works_.end(),
              [&strategy](const std::unique_ptr<MusicWork>& first,
                          const std::unique_ptr<MusicWork>& second) {
                  return strategy.comesBefore(*first, *second);
              });
}

const std::vector<std::unique_ptr<MusicWork>>& Catalog::getWorks() const noexcept {
    return works_;
}

std::size_t Catalog::size() const noexcept {
    return works_.size();
}

void Catalog::addPerformer(Performer performer) {
    if (findPerformerById(performer.getId()) != nullptr) {
        throw std::invalid_argument("Исполнитель с таким ID уже существует");
    }
    performers_.push_back(std::move(performer));
}

const Performer* Catalog::findPerformerById(int id) const noexcept {
    for (const Performer& performer : performers_) {
        if (performer.getId() == id) {
            return &performer;
        }
    }
    return nullptr;
}

const std::vector<Performer>& Catalog::getPerformers() const noexcept {
    return performers_;
}

void Catalog::addAlbum(Album album) {
    if (findAlbumById(album.getId()) != nullptr) {
        throw std::invalid_argument("Альбом с таким ID уже существует");
    }
    if (findPerformerById(album.getPerformerId()) == nullptr) {
        throw std::invalid_argument("Исполнитель для альбома не найден");
    }
    albums_.push_back(std::move(album));
}

const Album* Catalog::findAlbumById(int id) const noexcept {
    for (const Album& album : albums_) {
        if (album.getId() == id) {
            return &album;
        }
    }
    return nullptr;
}

const std::vector<Album>& Catalog::getAlbums() const noexcept {
    return albums_;
}

void Catalog::addPlaylist(Playlist playlist) {
    if (findPlaylistById(playlist.getId()) != nullptr) {
        throw std::invalid_argument("Плейлист с таким ID уже существует");
    }
    playlists_.push_back(std::move(playlist));
}

Playlist* Catalog::findPlaylistById(int id) noexcept {
    for (Playlist& playlist : playlists_) {
        if (playlist.getId() == id) {
            return &playlist;
        }
    }
    return nullptr;
}

const Playlist* Catalog::findPlaylistById(int id) const noexcept {
    for (const Playlist& playlist : playlists_) {
        if (playlist.getId() == id) {
            return &playlist;
        }
    }
    return nullptr;
}

bool Catalog::addWorkToPlaylist(int playlistId, int workId) {
    Playlist* playlist = findPlaylistById(playlistId);
    if (playlist == nullptr) {
        throw std::invalid_argument("Плейлист не найден");
    }
    if (findById(workId) == nullptr) {
        throw std::invalid_argument("Произведение не найдено");
    }
    return playlist->addWorkId(workId);
}

bool Catalog::removeWorkFromPlaylist(int playlistId, int workId) {
    Playlist* playlist = findPlaylistById(playlistId);
    if (playlist == nullptr) {
        throw std::invalid_argument("Плейлист не найден");
    }
    return playlist->removeWorkId(workId);
}

std::vector<const MusicWork*> Catalog::getPlaylistWorks(int playlistId) const {
    const Playlist* playlist = findPlaylistById(playlistId);
    if (playlist == nullptr) {
        throw std::invalid_argument("Плейлист не найден");
    }

    std::vector<const MusicWork*> result;
    for (const int workId : playlist->getWorkIds()) {
        const MusicWork* work = findById(workId);
        if (work != nullptr) {
            result.push_back(work);
        }
    }
    return result;
}

int Catalog::getPlaylistDuration(int playlistId) const {
    int totalSeconds = 0;
    for (const MusicWork* work : getPlaylistWorks(playlistId)) {
        totalSeconds += work->getDurationSeconds();
    }
    return totalSeconds;
}

const std::vector<Playlist>& Catalog::getPlaylists() const noexcept {
    return playlists_;
}
