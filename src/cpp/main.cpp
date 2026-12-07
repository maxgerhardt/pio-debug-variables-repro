#include "stm32f1xx.h"

uint32_t global_var = 0;              // global, not mangled:   global_var
static uint32_t global_static = 0;    // static, mangled:       _ZL13global_static

namespace app {
uint32_t ns_global = 0;               // global, mangled:       _ZN3app9ns_globalE
}

struct Counter {
    static uint32_t member;           // global, mangled:       _ZN7Counter6memberE
};
uint32_t Counter::member = 0;

int main(void)
{
    uint32_t local_var = 0;
    while (1) {
        local_var++;
        global_var++;
        global_static++;
        app::ns_global++;
        Counter::member++;
    }
}
