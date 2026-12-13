#include "dungeon.h"

#include "game.h"

// borda exclusiva ([x, x + width) e [y, y + height))
// tamanho room->height + room->y e room->width + room->x

typedef struct {
    int x;
    int y;
    int width;
    int height;
} Room;

[[nodiscard]] static bool room_overlap(const Room* a, const Room* b);
[[nodiscard]] static bool carve_room(Map* map, const Room* room);

[[nodiscard]] bool dungeon_generate(Map* map, Player* player) {
    if (map == nullptr || map->tiles == nullptr) {
        return false;
    }
    if (player == nullptr) {
        return false;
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

[[nodiscard]] static bool room_overlap(const Room* a, const Room* b) {
    if (a == nullptr || b == nullptr) {
        return true;
    }
    return !((b->x >= a->x + a->width + 1) || (a->x >= b->x + b->width + 1) ||
             (b->y >= a->y + a->height + 1) || (a->y >= b->y + b->height + 1));
}
