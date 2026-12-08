#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "TimeParser.h"

// Aikamerkkijono muodossa HHMMSS (aina 6 merkkia)
// Palauttaa minuutit ja sekunnit sekunteina (tunnit vain tarkistetaan)
// tai negatiivisen virhekoodin
int time_parse(char *time) {
    // NULL
    if (time == NULL) {
        return TIME_ARRAY_ERROR;
    }
    // Pituus tasan 6
    if (strlen(time) != 6) {
        return TIME_LEN_ERROR;
    }
    // Vain numeroita, miinus erikseen
    for (int i = 0; i < 6; i++) {
        if (time[i] == '-') {
            return TIME_NEGATIVE_ERROR;
        }
        if (!isdigit((unsigned char)time[i])) {
            return TIME_CHAR_ERROR;
        }
    }

    // Puretaan osiin, ei muokata alkuperaista merkkijonoa
    char part[3] = {0};
    int values[3];
    for (int i = 0; i < 3; i++) {
        part[0] = time[i * 2];
        part[1] = time[i * 2 + 1];
        values[i] = atoi(part);
    }
    int hours   = values[0];
    int minutes = values[1];
    int seconds = values[2];

    // Boundary value tarkistukset
    if (hours < 0 || minutes < 0 || seconds < 0) {
        return TIME_NEGATIVE_ERROR;
    }
    if (hours > 23 || minutes > 59 || seconds > 59) {
        return TIME_VALUE_ERROR;
    }

    int total = minutes * 60 + seconds;
    // 0 sekuntia ei kannata ajastaa
    if (total == 0) {
        return TIME_ZERO_ERROR;
    }
    return total;
}
