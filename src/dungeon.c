#include "dungeon.h"

typedef struct {
    int x;
    int y;
    int width;
    int height;
} Room;

[[nodiscard]] static bool room_overlap(const Room* a, const Room* b);

[[nodiscard]] bool dungeon_generate(Map* map, Player* player) {
    if (map == nullptr || map->tiles == nullptr) {
        return false;
    }
    if (player == nullptr) {
        return false;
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
