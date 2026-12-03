#ifndef PSYQ_LIBGTE_H
#define PSYQ_LIBGTE_H

/* libgte's types: the geometry engine's matrix and vectors. The SDK declares
   the words long; they are int here (the same 32 bits) so that the game's int
   pointers into them need no casts. */

/* A rotation matrix (4.12 fixed point) and a translation. */
typedef struct {
    short m[3][3];
    int t[3];
} MATRIX;

/* A vector of words (a position, a translation). */
typedef struct {
    int vx, vy, vz, pad;
} VECTOR;

/* A vector of halfwords (a model vertex, a normal, three angles). */
typedef struct {
    short vx, vy, vz, pad;
} SVECTOR;

#endif /* PSYQ_LIBGTE_H */
