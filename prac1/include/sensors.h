#pragma once
#include <stdint.h>

void sensors_init();
void sensors_update(uint32_t now_ms);

float sensors_get_light(); // 0.0 ~ 1.0
