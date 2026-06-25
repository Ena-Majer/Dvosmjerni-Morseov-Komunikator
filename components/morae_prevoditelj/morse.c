#include "morse.h"
#include <string.h>  
#include "esp_log.h"

static const char *TAG = "morse_prevoditelj";


typedef struct {
    char slovo;
    const char *kod;
} MorsePar;

static const MorsePar morse_tablica[] = {
    {'A', ".-"},    {'B', "-..."},  {'C', "-.-."},  {'D', "-.."},
    {'E', "."},     {'F', "..-."},  {'G', "--."},   {'H', "...."},
    {'I', ".."},    {'J', ".---"},  {'K', "-.-"},   {'L', ".-.."},
    {'M', "--"},    {'N', "-."},    {'O', "---"},   {'P', ".--."},
    {'Q', "--.-"},  {'R', ".-."},   {'S', "..."},   {'T', "-"},
    {'U', "..-"},   {'V', "...-"},  {'W', ".--"},   {'X', "-..-"},
    {'Y', "-.--"},  {'Z', "--.."}, {'.', ".-.-.-"}, 
    {',', "--..--"}, {'?', "..--.."}, {'!', "---."},   {'-', "-....-"}
};

#define BROJ_SLOVA (sizeof(morse_tablica) / sizeof(MorsePar))

char morse_u_slovo(const char *morse_kod) {
    for (int i = 0; i < BROJ_SLOVA; i++) {
        if (strcmp(morse_tablica[i].kod, morse_kod) == 0) {
            return morse_tablica[i].slovo;
        }
    }
    return '?'; 
}
const char* slovo_u_morse(char slovo) {
    if (slovo >= 'a' && slovo <= 'z') {
        slovo = slovo - 32;
    }
    
    for (int i = 0; i < BROJ_SLOVA; i++) {
        if (morse_tablica[i].slovo == slovo) {
            return morse_tablica[i].kod;
        }
    }
    return NULL; 
}