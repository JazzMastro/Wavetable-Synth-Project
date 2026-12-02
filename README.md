C Synthesizer

A software synthesizer written in C using SDL3 and PortAudio. The project features an interactive piano keyboard with real-time audio generation and selectable waveforms.

Features
Interactive 13-key piano keyboard
Four waveform types:
Sine
Sawtooth
Square
Triangle
Adjustable octave controls
Real-time audio generation using PortAudio
Graphical interface using SDL3
PolyBLEP anti-aliasing for sawtooth waveform generation
Project Structure
text
synth/
├── input.c
├── wave.c
├── shared.h
└── README.md

File Descriptions
File	Description
input.c	Handles the graphical interface, mouse input, piano keys, octave controls, and waveform selection using SDL3.
wave.c	Handles audio generation using PortAudio. Generates the four waveforms based on the selected note and octave.
shared.h	Contains shared variable declarations and definitions used to communicate between the input and audio components.
README.md	Project documentation.
Dependencies

This project uses the following libraries:

SDL3 – Handles the graphical interface, user input, and mutex synchronization.
PortAudio – Handles real-time audio output.
GCC – Used to compile the C source files.
Installation

This project uses MSYS2 for dependency management and compilation.

1. Install MSYS2

Download and install MSYS2 from:

https://www.msys2.org/

2. Install Dependencies

Open the MSYS2 UCRT64 terminal and run:

bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-sdl3 mingw-w64-ucrt-x86_64-portaudio

Building

Navigate to the project directory in the UCRT64 terminal.

Compile the project using:

bash
gcc inputlogic.c wavelogic.c -o synth.exe -lSDL3 -lportaudio -lm

Running

After successfully compiling, run the executable:

bash
./synth.exe

Usage
Click a piano key to play a note.
Use the octave buttons to increase or decrease the octave.
Select a waveform using the waveform selection buttons.
Hold a piano key to generate audio.
Technologies
C
SDL3
PortAudio
MSYS2 / MinGW-w64 GCC
License

No license specified.