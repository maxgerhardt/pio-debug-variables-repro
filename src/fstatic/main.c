#include "stm32f1xx.h"

uint32_t global_var = 0;              // global:                    global_var
static uint32_t global_static = 0;    // static:                    global_static

int main(void)
{
    uint32_t local_var = 0;
    static uint32_t local_static = 0; // static in a function:      local_static.<number>
    while (1) {
        local_var++;
        global_var++;
        global_static++;
        local_static++;
    }
}
