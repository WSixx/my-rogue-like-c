#include "dungeon.h"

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

/**
 * @brief Escava um túnel horizontal entre x1 e x2 na linha y.
 *
 * @param x1  Coordenada X inicial.
 * @param x2  Coordenada X final.
 * @param y   Coordenada Y do túnel.
 * @return true se o túnel foi escavado dentro dos limites; false caso contrário.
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

[[nodiscard]] bool dungeon_generate(Map* map, Player* player) {
    if (map == nullptr || map->tiles == nullptr) {
        return false;
    }
    if (player == nullptr) {
        return false;
    }

    return true;
}
