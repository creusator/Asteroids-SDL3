#ifndef INPUT_H
#define INPUT_H

#include <stdbool.h>

typedef struct {
    bool key_left, key_right, key_up, key_down; //Direction key
    bool key_shoot; //Shoot key
} input_state;

#endif
