#include "stm32f1xx.h"

uint32_t global_var = 0;
static uint32_t global_static = 0;

int main(void)
{
    uint32_t local_var = 0;
    while (1) {
        local_var++;
        global_var++;
        global_static++;
    }
}
