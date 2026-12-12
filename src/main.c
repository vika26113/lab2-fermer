#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>
#include "game.h"
#include "save.h"

void print_help() {
    printf("Использование: game.exe [ОПЦИИ]\n");
    printf("  --load <файл>   Загрузить сохранение\n");
    printf("  --seed <число>  Фиксировать сид генерации\n");
    printf("  --godmode       Режим бога (бесконечные HP/выносливость, без сохранений)\n");
    printf("  --name <имя>    Задать имя персонажа\n");
    printf("  --help          Показать эту справку\n");
}

int main(int argc, char *argv[]) {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    char load_file[MAX_NAME_LEN] = "";
    char preset_name[MAX_NAME_LEN] = "";
    int godmode = 0;
    int seed_set = 0;
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--help") == 0) {
            print_help();
            return 0;
        } else if (strcmp(argv[i], "--load") == 0 && i + 1 < argc) {
            strcpy(load_file, argv[++i]);
        } else if (strcmp(argv[i], "--seed") == 0 && i + 1 < argc) {
            srand(atoi(argv[++i]));
            seed_set = 1;
        } else if (strcmp(argv[i], "--godmode") == 0) {
            godmode = 1;
        } else if (strcmp(argv[i], "--name") == 0 && i + 1 < argc) {
            strcpy(preset_name, argv[++i]);
        } else if (argv[i][0] != '-') { 
            strcpy(load_file, argv[i]);
        }
    }
    if (!seed_set) srand(time(NULL));
    GameState gs;
    init_game(&gs);
    gs.godmode = godmode;
    if (strlen(load_file) > 0) {
        printf("Загружаем профиль из файла: %s\n", load_file);
        gs.player = load_game(&gs.day, &gs.hour, load_file);
        if (!gs.player) printf("Ошибка загрузки! Файл не найден или поврежден.\n");
        else printf("Персонаж %s успешно загружен!\n", gs.player->name);
    } else if (strlen(preset_name) > 0) {
        gs.player = create_player(preset_name);
    }
    game_loop(&gs);
    return 0;
}