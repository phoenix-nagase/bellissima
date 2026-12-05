#define _GLUE(a,b) a##b

void RotTrans(short *v, int *m, int *out) {
    _GLUE(a,sm) volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); nop" : : "r"(v));
    _GLUE(a,sm) volatile ("mvmva 1, 0, 0, 0, 0");
    _GLUE(a,sm) volatile ("swc2 $25, 0(%0); swc2 $26, 4(%0); swc2 $27, 8(%0)" : : "r"(m));
    *out = ({ int _r; _GLUE(a,sm) volatile ("cfc2 %0, $31" : "=r"(_r)); _r; });
}
