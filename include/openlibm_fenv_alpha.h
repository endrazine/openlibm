#ifndef _OPENLIBM_FENV_ALPHA_H_
#define _OPENLIBM_FENV_ALPHA_H_

typedef unsigned long fenv_t;
typedef unsigned long fexcept_t;

/* Alpha IEEE exception flags */
#define FE_INEXACT    0x040000
#define FE_UNDERFLOW  0x080000
#define FE_OVERFLOW   0x100000
#define FE_DIVBYZERO  0x200000
#define FE_INVALID    0x400000
#define FE_ALL_EXCEPT (FE_DIVBYZERO | FE_INEXACT | FE_INVALID | FE_OVERFLOW | FE_UNDERFLOW)

/* Alpha rounding modes */
#define FE_TONEAREST  0x000000
#define FE_DOWNWARD   0x800000
#define FE_UPWARD     0x400000
#define FE_TOWARDZERO 0xC00000

extern const fenv_t __fe_dfl_env;
#define FE_DFL_ENV (&__fe_dfl_env)

static inline int feclearexcept(int excepts) { return 0; }
static inline int fegetexceptflag(fexcept_t *flagp, int excepts) { *flagp = 0; return 0; }
static inline int fesetexceptflag(const fexcept_t *flagp, int excepts) { return 0; }
static inline int feraiseexcept(int excepts) { return 0; }
static inline int fetestexcept(int excepts) { return 0; }
static inline int fegetround(void) { return FE_TONEAREST; }
static inline int fesetround(int round) { return 0; }
static inline int fegetenv(fenv_t *envp) { *envp = 0; return 0; }
static inline int feholdexcept(fenv_t *envp) { *envp = 0; return 0; }
static inline int fesetenv(const fenv_t *envp) { return 0; }
static inline int feupdateenv(const fenv_t *envp) { return 0; }

#endif
