#include "game.h"

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "dungeon.h"
#include "terminal.h"

static bool check_tile_wall(const Tile tile) { return tile == TILE_WALL; }
static bool check_tile_stair(const Tile tile) { return tile == TILE_STAIR; }

int main(void) {
    srand((unsigned int)time(nullptr));

    Map map;
    Player player = {3, 3};

    bool running = true;

    int width = 40;
    int height = 35;

    bool map_created = map_create(&map, width, height);

    if (!map_created) {
        perror("Map was not created");
        return EXIT_FAILURE;
    }

    if (!dungeon_generate(&map, &player)) {
        map_destroy(&map);
        return EXIT_FAILURE;
    }

    if (!term_enable_raw()) {
        map_destroy(&map);
        return EXIT_FAILURE;
    }

    const char* opc_message = nullptr;
    int floor_count = 1;
    while (running) {
        term_clear();
        map_draw(&map, &player);

        if (opc_message != nullptr) {
            printf("%s", opc_message);
            opc_message = nullptr;
        }
        printf("Digite 'q' para sair\n");
        printf("Andar: %d \n", floor_count);

        char read_key;
        if (!term_read_key(&read_key)) {
            break;
        }

        int next_x = player.x;
        int next_y = player.y;

        switch (read_key) {
            case 'q':
                running = false;
                break;
            case 'w':
                next_y -= 1;
                break;
            case 's':
                next_y += 1;
                break;
            case 'a':
                next_x -= 1;
                break;
            case 'd':
                next_x += 1;
                break;
            default:
                opc_message = "Opção inválida\n";
                continue;
        }
        if (!check_tile_wall(map_get_tile(&map, next_x, next_y))) {
            if (!check_tile_stair(map_get_tile(&map, next_x, next_y))) {
                player.x = next_x;
                player.y = next_y;
            } else {
                if (!dungeon_generate(&map, &player)) {
                    map_destroy(&map);
                    return EXIT_FAILURE;
                }
                floor_count++;
            }
        }
    }

    map_destroy(&map);

    return EXIT_SUCCESS;
}
