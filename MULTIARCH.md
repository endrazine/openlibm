# openlibm multi-arch support (endrazine fork)

This fork adds build support for the glibc architectures that upstream openlibm
does not ship, so that `wsh` (Witchcraft Compiler Collection) builds across the
GCC Compile Farm. The additions are **stub** ports: enough for openlibm to
compile and link, not a faithful libm for each ISA. They are sufficient for
wsh/Lua, which uses `double` and never exercises openlibm's `long double` or
FP-exception paths.

Base: upstream commit `3cfad148058a1dda6346821c9ca6b4c10d726543` + the commit(s) below.

## How openlibm picks the arch (important)

openlibm sets `ARCH` from the **compiler target triple**, not `uname -m`:

```make
ARCH ?= $(shell $(CC) -dumpmachine | sed "s/\([^-]*\).*$$/\1/")
```

and `Make.inc` already normalizes the common synonyms via `override ARCH := …`:
`x86_64→amd64`, `i686…→i387`, `arm*→arm`, `ppc*/powerpc→powerpc`,
`s390x→s390`, `*mips*→mips`, `riscv64→riscv64`, `loongarch64→loongarch64`,
`arm64→aarch64`. So no extra Makefile normalization is needed — and must not be
added, or it will shadow an existing port (see the loongarch note below).

A stub only needs to exist when the triple's arch name has **no** upstream
directory. The build dir name must equal the normalized `ARCH` value.

## Arches already supported upstream (do NOT stub)

`amd64 i387 arm aarch64 powerpc mips riscv64 s390 loongarch64 wasm32`
(so x86/x86-64, ARM/AArch64, ppc/ppc64/ppc64le, MIPS, RISC-V, s390x, and
LoongArch64 all build with the real upstream code). Adding a stub for any of
these would override the real port with the no-op shim.

## Stubs this fork adds

Only these five glibc arches have no upstream openlibm directory:

| arch    | triple arch | build dir | C guard                                  | long double (real) | shipped as | fenv  |
|---------|-------------|-----------|------------------------------------------|--------------------|------------|-------|
| alpha   | `alpha`     | `alpha`   | `__alpha__`                              | 64-bit == double   | **exact**  | no-op |
| sh4     | `sh4`       | `sh4`     | `__sh__` / `__SH4__`                      | 64-bit == double   | **exact**  | no-op |
| m68k    | `m68k`      | `m68k`    | `__m68k__` / `__mc68000__`                | 80-bit extended    | as double  | no-op |
| sparc64 | `sparc64`   | `sparc64` | `__sparc64__` / `__sparc__`+`__arch64__`  | IEEE binary128     | as double  | no-op |
| hppa    | `hppa`      | `hppa`    | `__hppa__`                                | IEEE binary128     | as double  | no-op |

For each arch `X`:

- `X/Make.files`              — `$(CUR_SRCS) = fenv.c`
- `X/fenv.c`                  — default FP env, C99-inline externs (aarch64 pattern)
- `src/X_fpmath.h`            — `union IEEEl2bits` + `LDBL_*` macros
- `include/openlibm_fenv_X.h` — no-op `fe*()` inlines (return 0, round-to-nearest)
- one `#elif defined(__X__)` arm in `src/fpmath.h` and `include/openlibm_fenv.h`

All five build-dir names already equal what the compiler triple yields, so no
`ARCH` normalization is required for any of them.

## Known limitations

- **No real FP-exception support.** `feraiseexcept`, `fetestexcept`, etc. are
  no-ops. Code depending on IEEE sticky flags or non-default rounding will not
  behave correctly. wsh does not.
- **long double is treated as 64-bit double** on m68k/sparc64/hppa. `powl`,
  `sinl`, `logl`, etc. lose precision there. Exact on alpha/sh4 (LD == double
  on Linux). `LONG_DOUBLE_NOT_DOUBLE` stays unset for all five, so openlibm
  builds the double-precision paths only — which is what the shim assumes.
- These stubs are for *build/link coverage*, not numerical conformance. A
  faithful port would supply a real `fenv.c` (reading/writing the arch FP
  status/control register) and a correct `IEEEl2bits` for the arch's actual
  long-double format (binary128 for sparc64/hppa; 80-bit for m68k).

## Provenance

- `openlibm-multiarch.sh` materializes all five ports idempotently; it is the
  generator, not shipped in the tree. Run once, commit the result, remove it.
- Splitting into one commit per arch is optional; a single "multi-arch stubs"
  commit is fine. Keep the diff limited to the five dirs + their headers + the
  two `#elif` hooks, so the delta against upstream is trivially reviewable.
