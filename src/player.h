#ifndef PLAYER_H
#define PLAYER_H
#include "utils.h"
#include <time.h>
#define INVENTORY_SIZE 10
#define ITEM_EMPTY 0
#define EXP_PER_LEVEL 20
#define BUFF_CHANCE_PERCENT 5

typedef enum {
    STATUS_NONE = 0,
    STATUS_STRAIN,
    STATUS_POISON,
    STATUS_VIGOR
} StatusEffect;

typedef struct {
    StatusEffect type;
    int steps_left;
} Buff;

typedef struct {
    int total_steps;
    int resources_collected;
    int potions_collected;
    int enemies_defeated;
    int max_floor;
    int max_damage_dealt;
    int max_damage_received;
    double min_floor_time;
    double total_time_played;
} Stats;

typedef struct {
    char name[MAX_NAME_LEN];
    int hp;
    int max_hp;
    int stamina;
    int max_stamina;
    int gold;
    int x, y;
    int inventory[INVENTORY_SIZE];
    Buff active_buff;
    int attack;
    int defense;
    int exp;
    int level;
    Stats stats;
    time_t session_start_time;
} Player;

Player* create_player(const char *preset_name);
void free_player(Player **p);
void print_player_card(const Player *p, const Item *catalog, int day, int hour);
void display_inventory(const Player *p, const Item *catalog);
void put_item(Player *p, const Item *catalog);
void drop_item(Player *p, const Item *catalog);
void clean_garbage(Player *p, const Item *catalog);
void search_item_by_name(const Player *p, const Item *catalog);
void print_stats(const Player *p, const Item *catalog);

#endif