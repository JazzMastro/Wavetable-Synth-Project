#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <portaudio.h>
#define M_PI 3.14159265358979323846

typedef struct x {
    double freq;
    double semitones;
    int phase;
} x;

int callback(x * strc) {
    ; 
}

int main() {

    double freq = 0;
    double semitones = 0;

    x * strc = malloc(sizeof(x));

    //Here i will retrieve the semitone from the piano file//

    freq = 440.0 * pow(2.0, semitones/12.0);

    //After freq is calculated store it in strc->freq
    

    callback(strc);


    return 0;
}