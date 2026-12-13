#ifndef GLUKHAR_CATALOG_H
#define GLUKHAR_CATALOG_H

#include "Album.h"
#include "MusicWork.h"
#include "Performer.h"
#include "Playlist.h"
#include "SortStrategy.h"

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

class Catalog {
public:
    void add(std::unique_ptr<MusicWork> work);
    MusicWork* findById(int id) noexcept;
    const MusicWork* findById(int id) const noexcept;
    bool removeById(int id);
    std::vector<const MusicWork*> findByTitle(const std::string& query) const;
    std::vector<const MusicWork*> findByPerformer(const std::string& query) const;
    void sort(const SortStrategy& strategy);
    const std::vector<std::unique_ptr<MusicWork>>& getWorks() const noexcept;
    std::size_t size() const noexcept;

    void addPerformer(Performer performer);
    const Performer* findPerformerById(int id) const noexcept;
    const std::vector<Performer>& getPerformers() const noexcept;

    void addAlbum(Album album);
    const Album* findAlbumById(int id) const noexcept;
    const std::vector<Album>& getAlbums() const noexcept;

    void addPlaylist(Playlist playlist);
    Playlist* findPlaylistById(int id) noexcept;
    const Playlist* findPlaylistById(int id) const noexcept;
    bool addWorkToPlaylist(int playlistId, int workId);
    bool removeWorkFromPlaylist(int playlistId, int workId);
    std::vector<const MusicWork*> getPlaylistWorks(int playlistId) const;
    int getPlaylistDuration(int playlistId) const;
    const std::vector<Playlist>& getPlaylists() const noexcept;

private:
    std::vector<std::unique_ptr<MusicWork>> works_;
    std::vector<Performer> performers_;
    std::vector<Album> albums_;
    std::vector<Playlist> playlists_;
};

#endif
