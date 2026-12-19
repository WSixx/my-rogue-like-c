#include "dungeon.h"

#include <stddef.h>
#include <stdlib.h>

#include "game.h"

/**
 * @brief Retângulo de uma sala com borda exclusiva:
 *        [x, x + width) e [y, y + height).
 */
typedef struct {
    int x;
    int y;
    int width;
    int height;
} Room;

constexpr int MIN_ROOM_SIZE = 2;
constexpr int MIN_ROOMS = 2;
constexpr int MAX_ROOM_SIZE = 14;
constexpr int MAX_ROOM_COUNT = 14;
constexpr int MAX_TRIES = MAX_ROOM_COUNT * 20;

/**
 * @brief Escava um túnel vertical entre y1 e y2 na linha x.
 *
 * @param y1  Coordenada Y inicial.
 * @param y2  Coordenada Y final.
 * @param x   Coordenada X do túnel.
 */
[[nodiscard]] static bool carve_v_tunnel(Map* map, int y1, int y2, int x) {
    if (map == nullptr || map->tiles == nullptr) {
        return false;
    }

    // start sempre recebe menor valor
    int start = (y1 <= y2) ? y1 : y2;
    int end = (y1 >= y2) ? y1 : y2;

    for (int y = start; y <= end; y++) {
        if (!map_set_tile(map, TILE_FLOOR, x, y)) {
            return false;
        }
    }

    return true;
}

/**
 * @brief Escava um túnel horizontal entre x1 e x2 na linha y.
 *
 * @param x1  Coordenada X inicial.
 * @param x2  Coordenada X final.
 * @param y   Coordenada Y do túnel.
 */
[[nodiscard]] static bool carve_h_tunnel(Map* map, int x1, int x2, int y) {
    if (map == nullptr || map->tiles == nullptr) {
        return false;
    }

    // start sempre recebe menor valor
    int start = (x1 <= x2) ? x1 : x2;
    int end = (x1 >= x2) ? x1 : x2;

    for (int x = start; x <= end; x++) {
        if (!map_set_tile(map, TILE_FLOOR, x, y)) {
            return false;
        }
    }

    return true;
}

[[nodiscard]] static bool carve_corridor(Map* map, int x1, int y1, int x2, int y2,
                                         bool horizontal_first) {
    if (horizontal_first) {
        if (!carve_h_tunnel(map, x1, x2, y1) || !carve_v_tunnel(map, y1, y2, x2)) {
            return false;
        }
    } else {
        if (!carve_v_tunnel(map, y1, y2, x1) || !carve_h_tunnel(map, x1, x2, y2)) {
            return false;
        }
    }

    return true;
}

[[nodiscard]] static bool carve_room(Map* map, const Room* room) {
    if (room == nullptr || map == nullptr || map->tiles == nullptr) {
        return false;
    }
    if (room->width <= 0 || room->height <= 0) {
        return false;
    }

    for (int room_y = room->y; room_y < room->height + room->y; room_y++) {
        for (int room_x = room->x; room_x < room->width + room->x; room_x++) {
            if (!map_set_tile(map, TILE_FLOOR, room_x, room_y)) {
                return false;
            }
        }
    }

    return true;
}

/**
 * @brief Verifica se duas salas se sobrepõem (com margem de 1 tile entre elas).
 */
[[nodiscard]] static bool room_overlap(const Room* a, const Room* b) {
    if (a == nullptr || b == nullptr) {
        return true;
    }
    return !((b->x >= a->x + a->width + 1) || (a->x >= b->x + b->width + 1) ||
             (b->y >= a->y + a->height + 1) || (a->y >= b->y + b->height + 1));
}

[[nodiscard]] static int random_range(int min, int max) {
    if (min >= max) {
        return min;
    }
    return min +
           (int)((unsigned int)rand() /
                 ((unsigned int)RAND_MAX / ((unsigned int)max - (unsigned int)min + 1u) +
                  1u));
}

[[nodiscard]] static int get_room_center(int a, int b) { return a / 2 + b; }

/**
 * @brief    limites eixo horizontal:
 *               -   min_x = 1
 *               -   max_x = map->width - w - 1
 *           limites eixo vertical:
 *               -   min_y = 1
 *               -   max_y = map->height -h - 1
 *
 */
[[nodiscard]] bool dungeon_generate(Map* map, Player* player) {
    if (map == nullptr || map->tiles == nullptr) {
        return false;
    }
    if (player == nullptr) {
        return false;
    }
    int room_min = MIN_ROOM_SIZE + 2;

    // Ter espaco ao menos de 2 paredes e um vazio
    if (map->width < room_min || map->height < room_min) {
        return false;
    }

    for (int y = 0; y < map->height; y++) {
        for (int x = 0; x < map->width; x++) {
            if (!map_set_tile(map, TILE_WALL, x, y)) {
                return false;
            }
        }
    }

    int room_count = 0;
    Room rooms[MAX_ROOM_COUNT] = {0};

    int min_map_w = (map->width - 2);
    int min_map_h = (map->height - 2);

    int min_w = (min_map_w <= MAX_ROOM_SIZE) ? min_map_w : MAX_ROOM_SIZE;
    int min_h = (min_map_h <= MAX_ROOM_SIZE) ? min_map_h : MAX_ROOM_SIZE;

    int tries = 0;

    while (tries < MAX_TRIES && room_count < MAX_ROOM_COUNT) {
        int room_w = random_range(MIN_ROOM_SIZE, min_w);
        int room_h = random_range(MIN_ROOM_SIZE, min_h);

        int max_x = map->width - room_w - 1;
        int max_y = map->height - room_h - 1;

        Room candidate = {random_range(1, max_x), random_range(1, max_y), room_w, room_h};

        tries++;
        if (room_count == 0) {
            if (!carve_room(map, &candidate)) {
                continue;
            }
            player->x = get_room_center(candidate.width, candidate.x);
            player->y = get_room_center(candidate.height, candidate.y);
        } else {
            bool has_overlap = false;
            for (int i = 0; i <= room_count - 1; i++) {
                if (room_overlap(&rooms[i], &candidate)) {
                    has_overlap = true;
                    break;
                }
            }
            if (!has_overlap) {
                if (!carve_room(map, &candidate)) {
                    continue;
                }
                if (!carve_corridor(map,
                                    get_room_center(rooms[room_count - 1].width,
                                                    rooms[room_count - 1].x),
                                    get_room_center(rooms[room_count - 1].height,
                                                    rooms[room_count - 1].y),
                                    get_room_center(candidate.width, candidate.x),
                                    get_room_center(candidate.height, candidate.y),
                                    (random_range(1, 2) % 2 == 0) ? true : false)) {
                    return false;
                }
            } else {
                continue;
            }
        }
        rooms[room_count] = candidate;
        room_count++;
    }

    if (room_count < MIN_ROOMS) {
        return false;
    }

    Room curr_farthest_room = {};
    int latest_distance = 0;
    curr_farthest_room = rooms[1];

    for (int room = 1; room <= room_count - 1; room++) {
        int center_x = get_room_center(rooms[room].width, rooms[room].x);
        int center_y = get_room_center(rooms[room].height, rooms[room].y);
        int distance_candidate = abs(player->x - center_x) + abs(player->y - center_y);
        if (distance_candidate >= latest_distance) {
            curr_farthest_room = rooms[room];
            latest_distance = distance_candidate;
        }
    }

    int center_x = get_room_center(curr_farthest_room.width, curr_farthest_room.x);
    int center_y = get_room_center(curr_farthest_room.height, curr_farthest_room.y);

    if (!map_set_tile(map, TILE_STAIR, center_x, center_y)) {
        return false;
    }

    return true;
}
