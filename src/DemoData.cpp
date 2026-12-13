#include "DemoData.h"

#include "Song.h"

#include <initializer_list>
#include <memory>
#include <stdexcept>
#include <string>

namespace {
void addSong(Catalog& catalog, int id, const std::string& title,
             const std::string& author, int durationSeconds,
             bool explicitContent, int performerId, int albumId) {
    catalog.add(std::make_unique<Song>(
        id, title, author, durationSeconds, explicitContent, performerId, albumId));
}

void addToPlaylist(Catalog& catalog, int playlistId,
                   std::initializer_list<int> workIds) {
    for (const int workId : workIds) {
        catalog.addWorkToPlaylist(playlistId, workId);
    }
}
}

void fillWithDemoData(Catalog& catalog) {
    if (catalog.size() != 0 || !catalog.getPerformers().empty() ||
        !catalog.getAlbums().empty() || !catalog.getPlaylists().empty()) {
        throw std::invalid_argument("Стартовые данные можно добавить только в пустой каталог");
    }

    catalog.addPerformer(Performer(1, "YASMI"));
    catalog.addPerformer(Performer(2, "VILLIAN, madk1d"));
    catalog.addPerformer(Performer(3, "MACAN"));
    catalog.addPerformer(Performer(4, "Ноггано"));
    catalog.addPerformer(Performer(5, "N1NT3ND0"));
    catalog.addPerformer(Performer(6, "Баста"));
    catalog.addPerformer(Performer(7, "Мэйби Бэйби"));
    catalog.addPerformer(Performer(8, "Дора"));
    catalog.addPerformer(Performer(9, "Макс Корж"));

    catalog.addAlbum(Album(1, "OR WHAT", 1));
    catalog.addAlbum(Album(2, "Красивое Зло", 2));
    catalog.addAlbum(Album(3, "12", 3));
    catalog.addAlbum(Album(4, "Первый", 4));
    catalog.addAlbum(Album(5, "N1NT3ND0", 5));
    catalog.addAlbum(Album(6, "Баста 2", 6));
    catalog.addAlbum(Album(7, "Мэйбилэнд", 7));
    catalog.addAlbum(Album(8, "Младшая сестра", 8));
    catalog.addAlbum(Album(9, "Жить в кайф", 9));
    catalog.addAlbum(Album(10, "BRATLAND", 3));
    catalog.addAlbum(Album(11, "I AM", 3));
    catalog.addAlbum(Album(12, "RED FLAG", 3));
    catalog.addAlbum(Album(13, "IVL", 3));
    catalog.addAlbum(Album(14, "Я предсказываю", 1));

    addSong(catalog, 1, "В поисках дома", "YASMI, Полка", 115, false, 1, 1);
    addSong(catalog, 2, "ДИНАСТИЯ", "VILLIAN, madk1d", 150, true, 2, 2);

    addSong(catalog, 3, "Биография", "MACAN", 122, true, 3, 3);
    addSong(catalog, 4, "Кино 2", "MACAN", 172, true, 3, 3);
    addSong(catalog, 5, "Анализируй это", "MACAN", 169, true, 3, 3);
    addSong(catalog, 6, "Временно", "MACAN", 173, true, 3, 3);
    addSong(catalog, 7, "Простуда", "MACAN, Xcho", 202, true, 3, 3);
    addSong(catalog, 8, "Не умеешь, не люби", "MACAN, HammAli & Navai", 252, true, 3, 3);
    addSong(catalog, 9, "Очередная грустная песня про тёлку",
            "MACAN, Ramil'", 139, true, 3, 3);
    addSong(catalog, 10, "Чартер", "MACAN", 132, true, 3, 3);
    addSong(catalog, 11, "Че Как", "MACAN, Jakone, A.V.G", 141, true, 3, 3);
    addSong(catalog, 12, "Майами 2", "MACAN, Честный", 148, true, 3, 3);
    addSong(catalog, 13, "Темнеет", "MACAN", 144, true, 3, 3);
    addSong(catalog, 14, "Помни", "MACAN", 170, true, 3, 3);

    addSong(catalog, 15, "Птицы", "Ноггано", 316, true, 4, 4);
    addSong(catalog, 16, "Застрахуй братуху", "Ноггано", 338, true, 4, 4);
    addSong(catalog, 17, "Кирпичи", "Ноггано", 208, true, 4, 4);
    addSong(catalog, 18, "У Ноггано депрессия", "Ноггано", 166, true, 4, 4);
    addSong(catalog, 19, "Играй, гитара", "Ноггано", 210, true, 4, 4);

    addSong(catalog, 20, "Интро", "N1NT3ND0", 126, true, 5, 5);
    addSong(catalog, 21, "Отмели", "N1NT3ND0, Крёстная семья", 321, true, 5, 5);
    addSong(catalog, 22, "Пуля на вылет", "N1NT3ND0, QП", 215, true, 5, 5);
    addSong(catalog, 23, "Гив ми мани", "N1NT3ND0", 199, true, 5, 5);
    addSong(catalog, 24, "Ламбада", "N1NT3ND0", 205, true, 5, 5);

    addSong(catalog, 25, "Мне нужен бит", "Баста", 267, false, 6, 6);
    addSong(catalog, 26, "Наше лето", "Баста, МакSим", 234, false, 6, 6);
    addSong(catalog, 27, "Ну его на", "Баста, КРП", 259, true, 6, 6);
    addSong(catalog, 28, "Чувства", "Баста", 228, false, 6, 6);
    addSong(catalog, 29, "Моя игра", "Баста, Гуф", 334, false, 6, 6);

    addSong(catalog, 30, "Мэйбилэнд", "Мэйби Бэйби", 142, true, 7, 7);
    addSong(catalog, 31, "Дакимакура", "Мэйби Бэйби", 200, true, 7, 7);
    addSong(catalog, 32, "Интимки", "Мэйби Бэйби", 169, true, 7, 7);
    addSong(catalog, 33, "Похрюкай", "Мэйби Бэйби", 133, true, 7, 7);
    addSong(catalog, 34, "Братик", "Мэйби Бэйби", 161, true, 7, 7);

    addSong(catalog, 35, "Дорадура", "Дора", 133, false, 8, 8);
    addSong(catalog, 36, "Младшая сестра", "Дора", 222, false, 8, 8);

    addSong(catalog, 37, "Здоровый сон", "Макс Корж", 305, true, 9, 9);
    addSong(catalog, 38, "Мотылёк", "Макс Корж", 237, true, 9, 9);
    addSong(catalog, 39, "Жить в кайф", "Макс Корж", 174, true, 9, 9);
    addSong(catalog, 40, "Тает дым", "Макс Корж", 207, true, 9, 9);
    addSong(catalog, 41, "Время", "Макс Корж", 218, true, 9, 9);

    addSong(catalog, 42, "OR WHAT", "YASMI", 129, true, 1, 1);
    addSong(catalog, 43, "Омут", "Полка, YASMI", 164, true, 1, 0);
    addSong(catalog, 44, "Я предсказываю", "YASMI, OBLADAET", 145, true, 1, 14);
    addSong(catalog, 45, "мовалола", "YASMI", 123, true, 1, 0);
    addSong(catalog, 46, "Сокровище", "YASMI, Полка", 192, true, 1, 0);
    addSong(catalog, 47, "У меня тоже есть", "YASMI", 134, true, 1, 0);
    addSong(catalog, 48, "Holla Holla", "YASMI", 92, true, 1, 0);
    addSong(catalog, 49, "Думай и богатей", "YASMI", 161, true, 1, 0);

    addSong(catalog, 50, "FLAGMAN", "MACAN, ALBLAK 52", 185, true, 3, 10);
    addSong(catalog, 51, "Пусть Бог будет рядом с твоими планами",
            "MACAN, Баста", 196, false, 3, 10);
    addSong(catalog, 52, "Jet", "MACAN, YASMI", 119, true, 3, 10);
    addSong(catalog, 53, "Здравствуй", "MACAN, Три дня дождя", 228, true, 3, 10);
    addSong(catalog, 54, "I AM", "MACAN", 185, true, 3, 11);
    addSong(catalog, 55, "Заново", "MACAN", 120, true, 3, 11);
    addSong(catalog, 56, "Москва бежит", "MACAN", 145, true, 3, 11);
    addSong(catalog, 57, "red flag", "MACAN", 115, true, 3, 12);
    addSong(catalog, 58, "IVL", "MACAN, SCIRENA", 200, true, 3, 13);

    catalog.addPlaylist(Playlist(1, "Любимое"));
    addToPlaylist(catalog, 1, {2, 4, 13, 29, 35, 39, 42, 44, 54, 58});

    catalog.addPlaylist(Playlist(2, "Русский рэп"));
    addToPlaylist(catalog, 2, {3, 7, 16, 21, 22, 27, 29, 37, 40, 50, 52, 54});

    catalog.addPlaylist(Playlist(3, "По настроению"));
    addToPlaylist(catalog, 3, {1, 6, 13, 14, 28, 31, 35, 36, 38, 41, 43, 46});

    catalog.addPlaylist(Playlist(4, "В дорогу"));
    addToPlaylist(catalog, 4, {2, 4, 10, 12, 19, 23, 26, 30, 34, 39, 48, 53, 56});
}
