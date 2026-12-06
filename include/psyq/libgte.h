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

/* A colour and a GPU code byte. */
typedef struct {
    unsigned char r, g, b, cd;
} CVECTOR;

/* A 2D vector of halfwords. */
typedef struct {
    short vx, vy;
} DVECTOR;

/* Prototypes, as the SDK declares them. */
extern VECTOR *ApplyMatrixLV(MATRIX *m, VECTOR *v0, VECTOR *v1);
extern VECTOR *ApplyRotMatrix(SVECTOR *v0, VECTOR *v1);
extern void InitGeom(void);
extern MATRIX *MulMatrix(MATRIX *m0, MATRIX *m1);
extern MATRIX *MulMatrix0(MATRIX *m0, MATRIX *m1, MATRIX *m2);
extern MATRIX *MulMatrix2(MATRIX *m0, MATRIX *m1);
extern int NormalClip(int sxy0, int sxy1, int sxy2);
extern MATRIX *RotMatrix(SVECTOR *r, MATRIX *m);
extern MATRIX *RotMatrixX(int r, MATRIX *m);
extern MATRIX *RotMatrixY(int r, MATRIX *m);
extern MATRIX *RotMatrixYXZ(SVECTOR *r, MATRIX *m);
extern MATRIX *RotMatrixZ(int r, MATRIX *m);
extern void RotTrans(SVECTOR *v0, VECTOR *v1, long* flag);
extern int RotTransPers(SVECTOR *v0, int* sxy, long* p, long* flag);
extern void SetBackColor(int rbk, int gbk, int bbk);
extern void SetColorMatrix(MATRIX *m);
extern void SetGeomOffset(int ofx, int ofy);
extern void SetGeomScreen(int h);
extern void SetLightMatrix(MATRIX *m);
extern MATRIX *SetMulMatrix(MATRIX *m0, MATRIX *m1);
extern MATRIX *SetMulRotMatrix(MATRIX *m0);
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern int SquareRoot0(int a);
extern MATRIX *TransposeMatrix(MATRIX *m0, MATRIX *m1);
extern int VectorNormal(VECTOR *v0, VECTOR *v1);
extern int VectorNormalSS(SVECTOR *v0, SVECTOR *v1);
extern int ratan2(int y, int x);
extern int rcos(int a);
extern int rsin(int a);

#endif /* PSYQ_LIBGTE_H */
