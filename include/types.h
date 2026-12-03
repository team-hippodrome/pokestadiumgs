#ifndef POKEMON_TYPES_H
#define POKEMON_TYPES_H

/*
 * Pokemon type IDs (Gen 2 values). Physical types are below 0x14, special
 * types start at 0x14.
 * Imported from the excavated constants in the Pokemon Stadium repository.
 * //@oldnotes/stadiumgs/constants/type_constants.s (team-hippodrome/pokestadium)
 */

// Physical Types
#define NORMAL 0x00
#define FIGHTING 0x01
#define FLYING 0x02
#define POISON 0x03
#define GROUND 0x04
#define ROCK 0x05
#define BUG 0x07
#define GHOST 0x08
#define STEEL 0x09

// Type of the move Curse, shown as "???"
#define CURSE_TYPE 0x13

// Special Types
#define FIRE 0x14
#define WATER 0x15
#define GRASS 0x16
#define ELECTRIC 0x17
#define PSYCHIC 0x18
#define ICE 0x19
#define DRAGON 0x1A
#define DARK 0x1B

#endif /* POKEMON_TYPES_H */
