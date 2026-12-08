#ifndef TIMEPARSER_H
#define TIMEPARSER_H

// Virhekoodit, kaikki negatiivisia jotta erottuu sekunneista
#define TIME_LEN_ERROR          -1   // merkkijono ei ole tasan 6 merkkia
#define TIME_ARRAY_ERROR        -2   // merkkijono on NULL
#define TIME_VALUE_ERROR        -3   // h > 23, m > 59 tai s > 59
#define TIME_NEGATIVE_ERROR     -4   // jokin arvo on negatiivinen
#define TIME_CHAR_ERROR         -5   // muita merkkeja kuin numeroita
#define TIME_ZERO_ERROR         -6   // aika on 0 sekuntia

int time_parse(char *time);

#endif
