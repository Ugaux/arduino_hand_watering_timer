#ifndef PRINT_DEBUG
#define PRINT_DEBUG

#ifdef VERBOSE
#define init_debug() Serial.begin(115200);
#define print_debug(x) Serial.print(x)
#define print_debugln(x) Serial.println(x)
#define print_debug2(x, y) \
    print_debug(x);        \
    Serial.print(": ");    \
    print_debug(y);        \
    Serial.print(", ")
#define print_debug2ln(x, y) \
    print_debug(x);          \
    Serial.print(": ");      \
    print_debugln(y)
#else
#define init_debug()
#define print_debug(x)
#define print_debugln(x)
#define print_debug2(x, y)
#define print_debug2ln(x, y)
#endif

#endif // PRINT_DEBUG
