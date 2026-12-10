/*
 * Movie playback, as little as the game needs: one WebM file (AV1 video, Opus sound) played from start to end in
 * the game's window. The video is decoded by dav1d, the file read by nestegg, the
 * sound by libopus (third_party, built from source); the pictures are shown through picture.h, the sound through
 * an audio.h stream voice. Backend-neutral apart from the clock and the lock (SDL3, as music.c).
 */
#ifndef HG_PLATFORM_MOVIE_H
#define HG_PLATFORM_MOVIE_H

#include <stdint.h>

typedef struct Movie Movie;

/* Opens the file; NULL when it is missing or not an AV1 WebM. */
Movie *Movie_Open(const char *path);
/*
 * Plays the movie to its end in a 640 x 480 picture: each frame doubled in both directions, its left edge at 0 and
 * its middle at the picture's middle (the place 1.2 gave the CD's movies), black around. keepGoing is called
 * between frames (it pumps the window's messages); playing stops when it returns 0.
 */
void Movie_Play(Movie *movie, int (*keepGoing)(void *user), void *user);
void Movie_Close(Movie *movie);

#endif
