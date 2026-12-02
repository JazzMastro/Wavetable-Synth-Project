#include <stdio.h>
#include <stdint.h>
#include "shared.h"
#include <string.h>
#include <math.h>
#include <portaudio.h>
#define SAMPLE_RATE 44100
#define BUFFER_SIZE 256
#define M_PI 3.14159265358979323846

typedef struct {
    double phase;
    double frequency;
    float sawPhasePos;
    float triPhasePos;
    int tridir;
} AudioData;


float polyBlep(float t, float dt) {
     if (t < dt) {                 // just after the reset
        t /= dt;
        return t + t - t * t - 1.0f;
    } else if (t > 1.0f - dt) {   // just before the reset
        t = (t - 1.0f) / dt;
        return t * t + t + t + 1.0f;
    }
    return 0.0f; 
}


int audioCallback(const void *input, void *output, unsigned long frameCount, const PaStreamCallbackTimeInfo *timeInfo, PaStreamCallbackFlags statusFlags, void *userData) {
    AudioData *data = (AudioData *)userData;

    int semitones = -1;

    int temp = octave;
    float octChange = 1;

    SDL_LockMutex(octave_mutex);
    while (temp != 4) {
        if (temp > 4) {
            octChange = octChange * 2;
            temp--;

        } else if (temp < 4) {
            octChange = octChange / 2;
            temp++;

        }
    }
    SDL_UnlockMutex(octave_mutex);

    SDL_LockMutex(keysheld_mutex);
    for (int i = 0; i < 13; i++) {
        if (keysheld[i] == 1) {
            semitones = i;
            break;
        }
    }
    SDL_UnlockMutex(keysheld_mutex);

    if (semitones == -1) {
        float * out = (float *)output;
        for (int i = 0; i < BUFFER_SIZE; i++) {
            out[i] = 0.0f;
        }
        return paContinue;
    }

    //it is important to note that in this context frequency technically doesn't need to be in the struct at all since it is calculated
    //in this function and used to create the buffer
    //however phase MUST be in the struct because its value must be tracked across each iteration of this function.
    data->frequency = (261.63 * pow(2.0, (double)semitones/12.0)) * octChange;


    //creates a pointer to "output" which is PortAudios buffer. Essentially out is being assinged the output buffers memory
    //therefore when we edit "out", it edits the defualt buffer and creates our new buffer
    float *out = (float *)output;

    for (int i = 0; i < BUFFER_SIZE; i++) {
        if (selWave == 1) { //sin wave
            out[i] = (float)sin(data->phase) * 0.5f; //0.5f is the volume variable :)
            data->phase += (2.0 * M_PI * data->frequency) / SAMPLE_RATE;
        } else if (selWave == 2) { //saw wave

            if (data->sawPhasePos >= 1.0f) data->sawPhasePos -= 2.0f; //snaps back to approx -1

            float t = (data->sawPhasePos + 1.0f) * 0.5f;   // convert -1..1 to 0..1
            float saw = data->sawPhasePos - polyBlep(t, data->frequency / SAMPLE_RATE);
            out[i] = saw * 0.5f;
            data->sawPhasePos+= 2.0f * (data->frequency / SAMPLE_RATE);

        } else if (selWave == 3) { //square wave

            float dt = (data->frequency / SAMPLE_RATE);

            float phase = data->phase / (2.0f * M_PI);
            float duty = 1.0f / 3.0f;

            float sample = (phase < duty) ? 0.5f : -0.5f;

            // Rising edge
            sample += 0.5f * 2.0f * polyBlep(phase, dt);

            // Falling edge
            float t = phase - duty;
            if (t < 0.0f) {
                t += 1.0f;
            }

            sample -= 0.5f * 2.0f * polyBlep(t, dt);

            out[i] = sample;

            data->phase += (2.0 * M_PI * data->frequency) / SAMPLE_RATE;

            if (data->phase >= 2.0 * M_PI) {
                data->phase -= 2.0 * M_PI;
            }
        } else if (selWave == 4) { //triangle wave
            out[i] = data->triPhasePos * 0.5f;
            data->triPhasePos += (data->frequency / SAMPLE_RATE) * data->tridir * 4.0f;

            if (data->triPhasePos > 1.0f) {
                data->triPhasePos = 1.0f;
                data->tridir = -1.0f;
            } 
            else if (data->triPhasePos < -1.0f) {
                data->triPhasePos = -1.0f;
                data->tridir = 1.0f;
            }
        }
        
    }
    return paContinue;
}

void run() {
    

    AudioData data = {0};
    data.tridir = 1.0f; //initallizing this to 1 for the triangle wave

    //starting at 261.63 because in the keysheld array from the ui file, C4 is at position 0 while A4 is at position 9
    
    Pa_Initialize();

    PaStream * stream;
    Pa_OpenDefaultStream(&stream, 0, 1, paFloat32, SAMPLE_RATE, BUFFER_SIZE, audioCallback, &data);

    Pa_StartStream(stream);

    while(1) {
        Pa_Sleep(100);
    }

    Pa_StopStream(stream);
    Pa_CloseStream(stream);
    Pa_Terminate();

}