#include <stdio.h>
#include <stdlib.h>
#include "save.h"
#include "utils.h"

int save_game(const Player *p, int day, int hour, const char *filename) {
    if (!p) return 0;
    FILE *f = fopen(filename, "w");
    if (!f) return 0;
    fprintf(f, "%s\n", p->name);
    fprintf(f, "%d %d %d %d %d\n", p->hp, p->max_hp, p->stamina, p->max_stamina, p->gold);
    fprintf(f, "%d %d\n", day, hour);
    fprintf(f, "%d %d %d %d\n", p->attack, p->defense, p->exp, p->level);
    for (int i = 0; i < INVENTORY_SIZE; i++) fprintf(f, "%d ", p->inventory[i]);
    fprintf(f, "\n");
    fprintf(f, "%d %d %d %d %d %d %d %.2f %.2f\n", 
        p->stats.total_steps, p->stats.resources_collected, p->stats.potions_collected,
        p->stats.enemies_defeated, p->stats.max_floor, p->stats.max_damage_dealt,
        p->stats.max_damage_received, p->stats.min_floor_time, p->stats.total_time_played);
    fclose(f);
    return 1;
}

Player* load_game(int *day, int *hour, const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) return NULL;
    Player *p = (Player*)malloc(sizeof(Player));
    if (!p) { 
        fclose(f); return NULL; 
    }
    if (fscanf(f, "%31s", p->name) != 1) { free(p); fclose(f); return NULL; }
    fscanf(f, "%d %d %d %d %d", &p->hp, &p->max_hp, &p->stamina, &p->max_stamina, &p->gold);
    fscanf(f, "%d %d", day, hour);
    fscanf(f, "%d %d %d %d", &p->attack, &p->defense, &p->exp, &p->level);
    for (int i = 0; i < INVENTORY_SIZE; i++) fscanf(f, "%d", &p->inventory[i]);
    fscanf(f, "%d %d %d %d %d %d %d %lf %lf", 
        &p->stats.total_steps, &p->stats.resources_collected, &p->stats.potions_collected,
        &p->stats.enemies_defeated, &p->stats.max_floor, &p->stats.max_damage_dealt,
        &p->stats.max_damage_received, &p->stats.min_floor_time, &p->stats.total_time_played);
    fclose(f);
    p->active_buff.type = STATUS_NONE;
    p->active_buff.steps_left = 0;
    p->session_start_time = time(NULL);
    p->x = 0; p->y = 0; 
    return p;
}